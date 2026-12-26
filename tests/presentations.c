#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <stdio.h>

typedef struct{
    s_w95_input input;
    int width;
    int height;
    float scale;
    bool focused;
    bool minimized;
    bool close;
    bool lost;
    int draws;
    int presents;
    unsigned requests;
} s_display;

typedef struct{
    s_display displays[2];
    bool fail;
    int created;
    int destroyed;
    int main_raised;
    int events[W95_WINDOW_EXTERNAL_LOST + 1];
    int decisions;
    bool open[2];
    bool modal;
    bool omit;
    int bodies[2];
    int clicks[2];
    s_w95_id editors[2];
    s_w95_rect buttons[2];
    char text[2][64];
} s_host;

static const char *titles[] = {"Inspector##A", "Inspector##B"};

/*========================================================================*/

static bool create_surface(void *user, s_w95_presentation *surface){
    s_host *host = user;
    assert(!strcmp(surface->title, "Inspector"));
    assert(surface->min_w == 110 && surface->max_h == 800);
    assert(surface->placement.bounds.w > 0 && surface->placement.bounds.h > 0);

    if(host->fail){
        return false;
    }

    ++host->created;
    surface->handle = host->displays + (surface->id == w95_window_id(titles[1]));

    return true;
}

/*========================================================================*/

static bool poll_surface(void *user, s_w95_presentation *surface, s_w95_input *input, unsigned requests){
    (void)user;
    s_display *display = surface->handle;
    display->requests = requests;
    surface->width = display->width;
    surface->height = display->height;
    surface->scale = display->scale;
    surface->framebuffer_width = (int)(surface->width * surface->scale);
    surface->framebuffer_height = (int)(surface->height * surface->scale);
    surface->placement.monitor = UINT64_C(0x13572468abcdef01);
    surface->placement.scale = display->scale;
    surface->focused = display->focused;
    surface->minimized = display->minimized;
    surface->close_requested = display->close;
    display->close = false;
    *input = display->input;

    return !display->lost;
}

/*========================================================================*/

static void present_surface(void *user, const s_w95_presentation *surface, s_w95_draw_data draw){
    (void)user;
    s_display *display = surface->handle;
    assert(draw.width == display->width && draw.height == display->height && draw.command_count);
    ++display->presents;
    display->draws += surface->redraw;

    for(size_t i = 0; i < draw.command_count; ++i){
        const s_w95_command *cmd = &draw.commands[i];
        assert(!i || draw.commands[i - 1].layer <= cmd->layer);
        assert(cmd->clip.x >= 0 && cmd->clip.y >= 0);
        assert(cmd->clip.x + cmd->clip.w <= draw.width && cmd->clip.y + cmd->clip.h <= draw.height);
        assert(cmd->first + cmd->count <= draw.index_count);
    }

    for(size_t i = 0; i < draw.index_count; ++i){
        assert(draw.indices[i] < draw.vertex_count);
    }
}

/*========================================================================*/

static void destroy_surface(void *user, s_w95_presentation *surface, bool focus_main){
    s_host *host = user;
    ++host->destroyed;
    host->main_raised += focus_main;
    assert(surface->handle);
}

/*========================================================================*/

static void focus_main(void *user){
    s_host *host = user;
    ++host->main_raised;
}

/*========================================================================*/

static void report(void *user, s_w95_id id, e_w95_presentation_event event){
    s_host *host = user;
    assert(id == w95_window_id(titles[0]) || id == w95_window_id(titles[1]));
    ++host->events[event];
}

/*========================================================================*/

static e_w95_external_close unsaved(void *user, s_w95_id id){
    s_host *host = user;
    assert(id == w95_window_id(titles[1]));

    return ++host->decisions == 1 ? W95_EXTERNAL_CANCEL : W95_EXTERNAL_CLOSE;
}

/*========================================================================*/

static void frame(s_w95 *ctx, s_host *host, s_w95_input input){
    w95_begin_frame(ctx, 600, 400, &input);
    w95_workspace(ctx, (s_w95_rect){0, 30, 600, 350});
    assert(!w95_set_presentation_backend(ctx, NULL));

    if(host->modal){
        bool shown = w95_begin_window(ctx, "Modal", (s_w95_rect){60, 90, 180, 90}, &host->modal, W95_WINDOW_DEFAULT | W95_WINDOW_MODAL | W95_WINDOW_DETACHABLE);
        assert(shown && !w95_window_is_detachable(ctx, "Modal") && !w95_window_detach(ctx, "Modal"));
        w95_end_window(ctx);
    }

    for(int i = 0; i < 2; ++i){
        if(!i && host->omit){
            continue;
        }

        const char *title = titles[i];
        w95_window_limits(ctx, title, 110, 75, 1200, 800);

        if(w95_begin_window(ctx, title, (s_w95_rect){20 + 290 * i, 50, 260, 200}, &host->open[i], W95_WINDOW_DEFAULT | W95_WINDOW_DETACHABLE)){
            ++host->bodies[i];
            const s_w95_presentation *surface = w95_window_presentation(ctx, title);

            if(surface){
                assert(w95_window_client(ctx).x == 0 && w95_window_client(ctx).w == surface->width);
                assert(w95_pixel_scale(ctx) == surface->scale);
                assert(w95_input(ctx)->unfocused == !w95_window_is_active(ctx, title));
            }

            test_layout_fixture(ctx, (s_w95_rect){4, 4, 164, 24});
            w95_edit(ctx, "Notes", host->text[i], sizeof(host->text[i]), false);
            s_w95_id id = w95_last_widget_id(ctx);
            assert(id && (!host->editors[i] || host->editors[i] == id));
            host->editors[i] = id;
            test_layout_fixture(ctx, (s_w95_rect){4, 40, 100, 24});
            host->clicks[i] += w95_button(ctx, "Apply");
            host->buttons[i] = w95_last_rect(ctx);
            w95_tooltip(ctx, "Apply changes");
            w95_end_window(ctx);
        }

        assert(w95_pixel_scale(ctx) == 1.0f);
    }

    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    assert(w95_draw_data(ctx).width == 600 && w95_draw_data(ctx).height == 400);
    w95_presentations_render(ctx);
}

/*========================================================================*/

static void focus_and_input(s_w95 *ctx, s_host *host){
    s_display *a = &host->displays[0];
    s_display *b = &host->displays[1];
    w95_window_raise(ctx, titles[0]);
    assert(w95_set_widget_focus(ctx, host->editors[0]));
    frame(ctx, host, (s_w95_input){.text = "start"});
    assert(!strcmp(host->text[0], "start"));
    frame(ctx, host, (s_w95_input){.key = {[W95_KEY_LEFT] = true}, .shift = true});
    assert(w95_window_detach(ctx, titles[0]) && w95_window_detach(ctx, titles[1]));
    assert(!w95_window_is_detached(ctx, titles[0]));
    a->focused = true;
    a->input = (s_w95_input){.text = "!"};
    b->input = (s_w95_input){.text = "other"};
    frame(ctx, host, (s_w95_input){.text = "main"});
    assert(w95_focused_widget(ctx) == host->editors[0] && w95_window_is_active(ctx, titles[0]));
    assert(!strcmp(host->text[0], "star!") && !*host->text[1]);
    assert(w95_draw_data(ctx).command_count == 0 && w95_window_draw_data(ctx, titles[1]).width == b->width);
    a->input = (s_w95_input){0};
    b->input = (s_w95_input){0};
    frame(ctx, host, (s_w95_input){0});
    int draws = b->draws;
    frame(ctx, host, (s_w95_input){0});
    assert(b->draws == draws);
    w95_presentations_invalidate(ctx);
    frame(ctx, host, (s_w95_input){0});
    assert(b->draws == draws + 1);

    int x = host->buttons[0].x + 5;
    int y = host->buttons[0].y + 5;
    a->input = (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}};
    frame(ctx, host, a->input);
    assert(w95_mouse_capture(ctx));
    a->focused = false;
    b->focused = true;
    b->input = (s_w95_input){.mx = x, .my = y, .released = {true}};
    frame(ctx, host, b->input);
    assert(!w95_mouse_capture(ctx) && !host->clicks[0] && !host->clicks[1]);
    assert(w95_window_is_active(ctx, titles[1]));
    b->input = a->input;
    frame(ctx, host, b->input);
    b->input = (s_w95_input){.mx = x, .my = y, .released = {true}};
    frame(ctx, host, b->input);
    assert(host->clicks[1] == 1 && !host->clicks[0]);

    b->input = (s_w95_input){.mx = x, .my = y, .time = 0.1};
    frame(ctx, host, (s_w95_input){0});
    size_t vertices = w95_window_draw_data(ctx, titles[1]).vertex_count;
    b->input.time = 4;
    frame(ctx, host, (s_w95_input){0});
    assert(w95_window_draw_data(ctx, titles[1]).vertex_count > vertices);
    assert(!w95_draw_data(ctx).command_count);

    b->input = (s_w95_input){.mx = 10, .my = 8, .pressed = {[W95_MOUSE_RIGHT] = true}};
    frame(ctx, host, (s_w95_input){0});
    s_w95_draw_data menu = w95_window_draw_data(ctx, titles[1]);
    assert(menu.commands[menu.command_count - 1].layer > 2 && !w95_draw_data(ctx).command_count);
    b->input = (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}};
    frame(ctx, host, (s_w95_input){0});
    b->input = (s_w95_input){0};

    host->modal = true;
    frame(ctx, host, (s_w95_input){0});
    b->input = (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}};
    frame(ctx, host, (s_w95_input){0});
    assert(!w95_mouse_capture(ctx) && w95_window_is_active(ctx, "Modal") && host->main_raised);
    b->input = (s_w95_input){0};
    host->modal = false;
    frame(ctx, host, (s_w95_input){0});
    frame(ctx, host, (s_w95_input){0});
    assert(b->requests & W95_PRESENT_RAISE);
    b->input = (s_w95_input){.ctrl = true, .key = {[W95_KEY_F8] = true}};
    frame(ctx, host, (s_w95_input){0});
    b->focused = false;
    b->input = (s_w95_input){0};
    a->input = (s_w95_input){0};
    frame(ctx, host, (s_w95_input){0});
    assert(!w95_window_is_detached(ctx, titles[1]) && w95_window_is_active(ctx, titles[1]));
}

/*========================================================================*/

static void lifecycle(s_w95 *ctx, s_host *host){
    s_display *a = &host->displays[0];
    s_display *b = &host->displays[1];
    int count = host->bodies[0];
    int presents = a->presents;
    a->minimized = true;
    frame(ctx, host, (s_w95_input){0});
    assert(count == host->bodies[0] && presents == a->presents);
    a->minimized = false;
    a->width = 550;
    a->scale = 1.5f;
    w95_window_recover(ctx, titles[0]);
    frame(ctx, host, (s_w95_input){0});
    assert(a->requests & W95_PRESENT_RECOVER);
    assert(w95_window_presentation(ctx, titles[0])->framebuffer_width == 825);
    assert(w95_window_set_external_position(ctx, titles[0], -1200, 90));
    assert(w95_window_set_external_size(ctx, titles[0], 825, 420));
    frame(ctx, host, (s_w95_input){0});
    assert(a->requests & W95_PRESENT_PLACE);
    s_w95_window_workspace saved;
    assert(w95_window_save(ctx, titles[0], &saved));
    assert(saved.detached && saved.external.bounds.x == -1200 && saved.mdi.bounds.x == 20);
    assert(!w95_window_restore(ctx, titles[1], &saved));
    uint8_t record[W95_WINDOW_RECORD_SIZE];
    assert(w95_window_export(ctx, titles[0], record, sizeof(record)));
    assert(!w95_window_import(ctx, titles[0], record, sizeof(record) - 1));
    assert(!w95_window_import(ctx, titles[1], record, sizeof(record)));
    record[3] = 2;
    assert(!w95_window_import(ctx, titles[0], record, sizeof(record)));
    record[3] = 1;
    a->close = true;
    frame(ctx, host, (s_w95_input){0});
    assert(host->open[0] && !w95_window_is_detached(ctx, titles[0]));
    s_w95_window_placement mdi;
    assert(w95_window_get_placement(ctx, titles[0], &mdi) && mdi.bounds.x == 20 && mdi.bounds.w == 260);
    host->fail = true;
    assert(w95_window_restore(ctx, titles[0], &saved));
    frame(ctx, host, (s_w95_input){0});
    assert(!w95_window_is_detached(ctx, titles[0]) && host->events[W95_WINDOW_DETACH_FAILED] == 1);
    host->fail = false;
    assert(w95_window_import(ctx, titles[0], record, sizeof(record)));
    s_w95_window_workspace restored;
    assert(w95_window_save(ctx, titles[0], &restored));
    assert(restored.external.monitor == saved.external.monitor && restored.external.pixel_scale == 1.5f);
    assert(w95_window_detach(ctx, titles[1]));
    frame(ctx, host, (s_w95_input){0});
    assert(w95_window_presentation(ctx, titles[0])->placement.bounds.x == -1200);
    assert(w95_window_set_external_close(ctx, titles[1], W95_EXTERNAL_REATTACH, unsaved, host));
    b->close = true;
    frame(ctx, host, (s_w95_input){0});
    assert(w95_window_is_detached(ctx, titles[1]) && host->decisions == 1);
    b->close = true;
    a->lost = true;
    frame(ctx, host, (s_w95_input){0});
    assert(!host->open[1] && host->decisions == 2 && !w95_window_is_detached(ctx, titles[1]));
    assert(!w95_window_is_detached(ctx, titles[0]) && host->events[W95_WINDOW_EXTERNAL_LOST] == 1);
    a->lost = false;

    for(int i = 0; i < 32; ++i){
        assert(w95_theme_apply(ctx, i % 2 ? W95_THEME_CLASSIC : W95_THEME_MODERN_DARK));
        assert(w95_window_detach(ctx, titles[0]));
        frame(ctx, host, (s_w95_input){0});
        assert(w95_window_is_detached(ctx, titles[0]));
        w95_window_attach_all(ctx);
        frame(ctx, host, (s_w95_input){0});
        assert(!w95_window_is_detached(ctx, titles[0]));
    }

    assert(w95_window_detach(ctx, titles[0]));
    frame(ctx, host, (s_w95_input){0});
    host->omit = true;
    frame(ctx, host, (s_w95_input){0});
    assert(host->created == host->destroyed);
    host->omit = false;
    frame(ctx, host, (s_w95_input){0});
    assert(w95_window_detach(ctx, titles[0]));
    frame(ctx, host, (s_w95_input){0});
}

/*========================================================================*/

static bool desktop_point(void *user, int x, int y, s_w95_pair *point){
    (void)user;
    *point = (s_w95_pair){x - 1200, y + 100};

    return true;
}

/*========================================================================*/

static void drag_out(s_w95 *ctx, s_host *host){
    assert(w95_detach_on_drop(ctx, true));
    frame(ctx, host, (s_w95_input){.mx = 66, .my = 62, .pressed = {true}, .down = {true}});
    frame(ctx, host, (s_w95_input){.mx = 652, .my = 70, .down = {true}});
    assert(!w95_window_is_detached(ctx, titles[0]));
    frame(ctx, host, (s_w95_input){.mx = 652, .my = 70, .released = {true}});
    frame(ctx, host, (s_w95_input){0});
    const s_w95_presentation *surface = w95_window_presentation(ctx, titles[0]);
    assert(surface && surface->placement.positioned && surface->placement.bounds.x == -594);
    assert(w95_window_attach(ctx, titles[0]));
    frame(ctx, host, (s_w95_input){0});
    s_w95_window_placement placement;
    assert(w95_window_get_placement(ctx, titles[0], &placement) && placement.bounds.x == 20 && placement.bounds.y == 50);
    assert(w95_detach_on_drop(ctx, false));
}

/*========================================================================*/

static void panel_content(s_w95 *ctx, int panel, void *user){
    s_w95_id *record = user;
    w95_button(ctx, "Pinned");
    s_w95_id id = w95_last_widget_id(ctx);
    assert(!panel && id && (!*record || *record == id));
    *record = id;
}

/*========================================================================*/

static void docking(s_w95 *ctx, s_host *host){
    const s_w95_dock_panel panel = {.title = titles[0], .initial = W95_DOCK_FLOAT, .min_w = 110, .max_h = 800};
    s_w95_dock_layout dock;
    assert(w95_dock_init(&dock, &panel, 1));
    s_w95_id id = 0;
    assert(w95_window_set_detachable(ctx, titles[0], true));
    w95_window_attach_all(ctx);

    for(int i = 0; i < 6; ++i){
        if(i == 1){
            assert(w95_window_detach(ctx, panel.title));
        }else if(i == 3){
            assert(w95_window_attach(ctx, panel.title));
        }else if(i == 4){
            assert(w95_dock_move(&dock, 0, W95_DOCK_CENTER, -1));
        }

        w95_begin_frame(ctx, 600, 400, NULL);
        w95_dockspace(ctx, "Project", &panel, 1, &dock, panel_content, &id);
        w95_dock_floats(ctx, "Project", &panel, 1, &dock, panel_content, &id);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && id && !dock.hidden[0]);
        assert(w95_window_is_detached(ctx, panel.title) == (i == 1 || i == 2));
        assert(dock.region[0] == (i >= 4 ? W95_DOCK_CENTER : W95_DOCK_FLOAT));
        w95_presentations_render(ctx);
    }

    assert(host->created == host->destroyed);
}

/*========================================================================*/

static void dock_host(s_w95 *ctx, s_host *host){
    const s_w95_dock_panel panel = {.title = "Document", .initial = W95_DOCK_CENTER};
    s_w95_dock_layout dock;
    assert(w95_dock_init(&dock, &panel, 1));
    s_display *display = host->displays;
    display->focused = true;
    s_w95_id id = 0;
    s_w95_rect area = {0};
    assert(w95_window_detach(ctx, titles[0]));

    for(int i = 0; i < 6; ++i){
        display->input = (s_w95_input){.time = i + 10};

        if(i == 2){
            display->input.mx = area.x + 10;
            display->input.my = area.y + 8;
            display->input.pressed[0] = display->input.down[0] = true;
        }else if(i == 3 || i == 4){
            display->input.mx = area.x + 5;
            display->input.my = area.y + 70;
            display->input.down[0] = i == 3;
            display->input.released[0] = i == 4;
        }

        w95_begin_frame(ctx, 600, 400, NULL);
        assert(w95_begin_window(ctx, titles[0], (s_w95_rect){0}, &host->open[0], W95_WINDOW_DEFAULT));
        area = w95_client_rect(ctx);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 320, 145});
        w95_dockspace(ctx, "Nested", &panel, 1, &dock, panel_content, &id);
        w95_end_window(ctx);
        w95_dock_floats(ctx, "Nested", &panel, 1, &dock, panel_content, &id);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && !w95_draw_data(ctx).command_count);
        w95_presentations_render(ctx);
    }

    assert(dock.region[0] == W95_DOCK_LEFT);
    assert(w95_set_window_focus(ctx, NULL));
    display->focused = false;
    frame(ctx, host, (s_w95_input){0});
    assert(!w95_focused_window(ctx));
}

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    s_host host = {.open = {true, true}, .displays = {{.width = 320, .height = 220, .scale = 1.0f}, {.width = 360, .height = 230, .scale = 2.0f}}};
    s_w95_presentation_backend backend = {
        .user = &host, .capabilities = W95_BACKEND_EXTERNAL_WINDOWS | W95_BACKEND_POSITION | W95_BACKEND_DPI,
        .create = create_surface, .poll = poll_surface, .present = present_surface, .destroy = destroy_surface, .focus_main = focus_main, .desktop_point = desktop_point
    };
    assert(ctx && !w95_backend_supports_external_windows(ctx));
    frame(ctx, &host, (s_w95_input){0});
    assert(!w95_window_detach(ctx, titles[0]));
    assert(w95_set_presentation_backend(ctx, &backend));
    assert(!w95_window_is_detachable(ctx, titles[0]));
    w95_enable_detaching(ctx, true);
    assert(w95_window_is_detachable(ctx, titles[0]));
    assert(w95_window_set_detachable(ctx, titles[0], false) && !w95_window_detach(ctx, titles[0]));
    assert(w95_window_set_detachable(ctx, titles[0], true));
    w95_presentation_callback(ctx, report, &host);
    w95_detach_shortcut(ctx, (s_w95_shortcut){.assigned = true, .ctrl = true, .key = W95_KEY_F8});
    frame(ctx, &host, (s_w95_input){0});
    drag_out(ctx, &host);
    focus_and_input(ctx, &host);
    lifecycle(ctx, &host);
    docking(ctx, &host);
    frame(ctx, &host, (s_w95_input){0});
    dock_host(ctx, &host);
    w95_destroy(ctx);
    assert(host.created == host.destroyed);
    puts("Presentation surfaces, input isolation, focus, clipping, editor selection, close policy and workspace restore passed.");

    return 0;
}
