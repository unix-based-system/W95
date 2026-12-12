//<----- exercise overlapping surfaces through a second public-header translation unit.
#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>

typedef struct{
    bool left;
    bool right;
    bool modal;
    bool show_tasks;
    int left_clicks;
    int right_clicks;
    int root_clicks;
    int command;
    int selected;
    int client_submissions;
    int task_clicks;
    s_w95_rect left_client;
    s_w95_rect right_client;
    s_w95_rect right_viewport;
    s_w95_rect combo;
    double time;
} s_test_desktop;

static const s_w95_menu nested[] = {
    {.label = "&Exit", .command = 3}
};

static const s_w95_menu files[] = {
    {.label = "&New", .command = 1},
    {.flags = W95_MENU_SEPARATOR},
    {.label = "&More", .children = nested, .count = 1}
};

static const s_w95_menu menu[] = {
    {.label = "&File", .children = files, .count = 3}
};

/*========================================================================*/

static void test_frame(s_w95 *ctx, s_test_desktop *desk, s_w95_input input){
    static const char *const names[] = {"zero", "one", "two"};
    desk->time += 0.5;
    input.time = desk->time;
    w95_begin_frame(ctx, 500, 350, &input);
    w95_workspace(ctx, (s_w95_rect){0, 38, 500, 312});
    test_layout_fixture(ctx, (s_w95_rect){0, 0, 500, 20});
    desk->command = w95_menu_bar(ctx, menu, 1);
    test_layout_fixture(ctx, (s_w95_rect){0, 20, 70, 18});
    desk->root_clicks += w95_button(ctx, "root");

    if(w95_begin_window(ctx, "Left", (s_w95_rect){20, 70, 240, 190}, &desk->left, W95_WINDOW_DEFAULT)){
        desk->left_client = w95_client_rect(ctx);
        test_layout_fixture(ctx, (s_w95_rect){20, 15, 160, 28});
        desk->left_clicks += w95_button(ctx, "left");
        test_layout_fixture(ctx, (s_w95_rect){0, 47, desk->left_client.w, 23});
        w95_combo(ctx, "choice", names, 3, &desk->selected);
        desk->combo = w95_last_rect(ctx);
        w95_end_window(ctx);
    }

    if(w95_begin_window(ctx, "Right", (s_w95_rect){95, 70, 240, 190}, &desk->right, W95_WINDOW_DEFAULT)){
        ++desk->client_submissions;
        desk->right_client = w95_client_rect(ctx);
        desk->right_viewport = w95_window_client(ctx);
        test_layout_fixture(ctx, (s_w95_rect){0, 15, 100, 28});
        desk->right_clicks += w95_button(ctx, "right");
        w95_window_content_size(ctx, 0, 600);
        w95_end_window(ctx);
    }

    w95_message_box(ctx, "Modal", "The message", &desk->modal);

    if(desk->show_tasks){
        test_layout_fixture(ctx, (s_w95_rect){75, 20, 425, 18});
        desk->task_clicks += w95_task_strip(ctx, "Tasks");
    }

    s_w95_rect outside = w95_window_client(ctx);
    assert(!outside.x && !outside.y && !outside.w && !outside.h);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    s_w95_draw_data draw = w95_draw_data(ctx);

    for(size_t i = 1; i < draw.command_count; ++i){
        const s_w95_command *prev = &draw.commands[i - 1];
        const s_w95_command *cmd = &draw.commands[i];
        assert(prev->layer < cmd->layer || (prev->layer == cmd->layer && prev->first + prev->count <= cmd->first));
    }
}

/*========================================================================*/

static void test_click(s_w95 *ctx, s_test_desktop *desk, int x, int y){
    test_frame(ctx, desk, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    test_frame(ctx, desk, (s_w95_input){.mx = x, .my = y, .released = {true}});
}

/*========================================================================*/

static void test_drag(s_w95 *ctx, s_test_desktop *desk, int x, int y, int dx, int dy){
    test_frame(ctx, desk, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    test_frame(ctx, desk, (s_w95_input){.mx = x + dx, .my = y + dy, .down = {true}});
    test_frame(ctx, desk, (s_w95_input){.mx = x + dx, .my = y + dy, .released = {true}});
}

/*========================================================================*/

static void test_window_geometry(s_w95 *ctx, s_test_desktop *desk){
    w95_window_raise(ctx, "Right");
    test_frame(ctx, desk, (s_w95_input){0});
    s_w95_rect base = desk->right_client;
    int viewport_height = desk->right_viewport.h;
    int x = 95, y = 70, w = 240, h = 190;
    int title_h = w95_style(ctx)->title_h;
    test_drag(ctx, desk, x + 28, y + title_h / 2, 24, 12);
    assert(desk->right_client.x == base.x + 24 && desk->right_client.y == base.y + 12);
    x += 24;
    y += 12;
    test_drag(ctx, desk, x + w - 1, y + h - 1, 26, 18);
    assert(desk->right_client.w == base.w + 26 && desk->right_viewport.h == viewport_height + 18 && desk->right_client.h == base.h);
    w += 26;
    int control_w = title_h - 2;
    int close_x = x + w - 5 - control_w / 2;
    int max_x = close_x - control_w - 1;
    int min_x = max_x - control_w;
    int button_y = y + 3 + title_h / 2;

    test_click(ctx, desk, max_x, button_y);
    test_frame(ctx, desk, (s_w95_input){0});
    assert(desk->right_client.x < base.x && desk->right_client.w > base.w + 26);
    int full_max_x = 500 - 5 - control_w / 2 - control_w - 1;
    test_click(ctx, desk, full_max_x, 38 + 3 + title_h / 2);
    test_frame(ctx, desk, (s_w95_input){0});
    assert(desk->right_client.w == base.w + 26 && desk->right_client.x == base.x + 24);

    test_click(ctx, desk, min_x, button_y);
    int submissions = desk->client_submissions;
    test_frame(ctx, desk, (s_w95_input){0});
    assert(desk->client_submissions == submissions);
    w95_window_raise(ctx, "Right");
    test_frame(ctx, desk, (s_w95_input){0});
    assert(desk->client_submissions == submissions + 1);

    int old_y = desk->right_client.y;
    s_w95_rect viewport = desk->right_viewport;
    int padding = w95_style(ctx)->padding;
    assert(viewport.y + padding == old_y && desk->right_client.h == 600 - 2 * padding && viewport.h < desk->right_client.h);
    test_frame(ctx, desk, (s_w95_input){.mx = x + 20, .my = y + 35, .wheel_y = -1});
    test_frame(ctx, desk, (s_w95_input){0});
    assert(desk->right_client.y < old_y);
    assert(desk->right_viewport.x == viewport.x && desk->right_viewport.y == viewport.y);
    assert(desk->right_viewport.w == viewport.w && desk->right_viewport.h == viewport.h);
    test_click(ctx, desk, close_x, button_y);
    assert(!desk->right);
}

/*========================================================================*/

static void test_window_overflow(void){
    s_w95 *ctx = w95_create(NULL);
    s_test_desktop desk = {.left = true};
    s_w95_window_placement placement;
    assert(ctx && !w95_style(ctx)->window_overflow);
    test_frame(ctx, &desk, (s_w95_input){0});
    int title_y = 70 + 3 + w95_style(ctx)->title_h / 2;
    test_drag(ctx, &desk, 55, title_y, -70, -120);
    assert(w95_window_get_placement(ctx, "Left", &placement));
    assert(placement.bounds.x == 0 && placement.bounds.y == 38);

    w95_style(ctx)->window_overflow = true;
    placement.bounds.x = 20;
    placement.bounds.y = 70;
    assert(w95_window_set_placement(ctx, "Left", placement));
    test_frame(ctx, &desk, (s_w95_input){0});
    test_drag(ctx, &desk, 55, title_y, -50, -88);
    assert(w95_window_get_placement(ctx, "Left", &placement));
    assert(placement.bounds.x == -30 && placement.bounds.y == -18);

    //<----- the same window button straddles the desktop toolbar and workspace boundary.
    test_click(ctx, &desk, 15, 30);
    assert(desk.root_clicks == 1 && !desk.left_clicks);
    test_click(ctx, &desk, 15, 42);
    assert(desk.root_clicks == 1 && desk.left_clicks == 1);

    placement.bounds = (s_w95_rect){350, 275, 140, 70};
    assert(w95_window_set_placement(ctx, "Left", placement));
    test_frame(ctx, &desk, (s_w95_input){0});
    test_drag(ctx, &desk, 489, 344, 66, 31);
    assert(w95_window_get_placement(ctx, "Left", &placement));
    assert(placement.bounds.w == 206 && placement.bounds.h == 101);

    //<----- keep the same capture while the entire window leaves the workspace and comes back.
    title_y = 278 + w95_style(ctx)->title_h / 2;
    test_frame(ctx, &desk, (s_w95_input){.mx = 385, .my = title_y, .pressed = {true}, .down = {true}});
    test_frame(ctx, &desk, (s_w95_input){.mx = 555, .my = title_y, .down = {true}});
    assert(w95_window_get_placement(ctx, "Left", &placement) && placement.bounds.x == 520);
    test_frame(ctx, &desk, (s_w95_input){.mx = 385, .my = title_y, .down = {true}});
    assert(w95_window_get_placement(ctx, "Left", &placement) && placement.bounds.x == 350);
    test_frame(ctx, &desk, (s_w95_input){.mx = 555, .my = title_y, .released = {true}});
    assert(w95_window_get_placement(ctx, "Left", &placement));
    assert(placement.bounds.x == 520 && placement.bounds.y == 275);
    w95_window_raise(ctx, "Left");
    test_frame(ctx, &desk, (s_w95_input){0});
    assert(w95_window_get_placement(ctx, "Left", &placement));
    assert(placement.bounds.x < 500 && placement.bounds.x + placement.bounds.w > 0);
    test_click(ctx, &desk, desk.left_client.x + 25, desk.left_client.y + 20);
    assert(desk.left_clicks == 2);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_task_strip(void){
    s_w95 *ctx = w95_create(NULL);
    s_test_desktop desk = {.left = true, .right = true, .show_tasks = true};
    s_w95_window_placement placement = {.bounds = {540, 75, 160, 105}, .minimized = true};
    assert(ctx);
    w95_style(ctx)->window_overflow = true;
    test_frame(ctx, &desk, (s_w95_input){0});
    assert(w95_window_is_active(ctx, "Right"));
    assert(w95_window_set_placement(ctx, "Left", placement));
    int first = 83;
    int second = first + w95_text_width(ctx, "Left") + 2 * w95_style(ctx)->padding + 6;

    test_click(ctx, &desk, first, 28);
    assert(desk.task_clicks == 1 && w95_window_is_active(ctx, "Left"));
    assert(w95_window_get_placement(ctx, "Left", &placement));
    assert(!placement.minimized && placement.bounds.x < 500);
    test_click(ctx, &desk, second, 28);
    assert(desk.task_clicks == 2 && w95_window_is_active(ctx, "Right"));

    desk.modal = true;
    test_frame(ctx, &desk, (s_w95_input){0});
    test_click(ctx, &desk, first, 28);
    assert(desk.task_clicks == 2 && w95_window_is_active(ctx, "Modal"));
    desk.modal = desk.left = false;
    test_frame(ctx, &desk, (s_w95_input){0});
    test_click(ctx, &desk, first, 28);
    assert(desk.task_clicks == 3 && w95_window_is_active(ctx, "Right"));
    desk.right = false;
    test_click(ctx, &desk, first, 28);
    assert(desk.task_clicks == 3);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_late_raise(s_w95 *ctx){
    const s_w95_color fills[] = {W95_RGBA(42, 74, 101, 255), W95_RGBA(70, 111, 54, 255)};
    const char *titles[] = {"Paint A", "Paint B"};
    w95_begin_frame(ctx, 320, 200, NULL);

    for(int i = 0; i < 2; ++i){
        if(w95_begin_window(ctx, titles[i], (s_w95_rect){10 + i * 20, 10, 170, 120}, NULL, W95_WINDOW_TITLE | W95_WINDOW_BORDER)){
            w95_fill(ctx, w95_client_rect(ctx), fills[i]);
            w95_end_window(ctx);
        }
    }

    w95_window_raise(ctx, titles[0]);
    w95_end_frame(ctx);
    s_w95_draw_data data = w95_draw_data(ctx);
    int layer[2] = {0};

    for(size_t i = 0; i < data.command_count; ++i){
        const s_w95_command *command = &data.commands[i];

        for(size_t j = command->first; j < command->first + command->count; ++j){
            const s_w95_vertex *v = &data.vertices[data.indices[j]];

            for(int k = 0; k < 2; ++k){
                if(W95_RGBA(v->r, v->g, v->b, v->a) == fills[k]){
                    layer[k] = command->layer;
                }
            }
        }
    }

    assert(layer[1] > 0 && layer[0] > layer[1]);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_custom_popup(s_w95 *ctx){
    w95_begin_frame(ctx, 160, 96, NULL);
    s_w95_id id = w95_id(ctx, "custom popup");
    s_w95_rect anchor = {125, 68, 32, 20};
    s_w95_rect actual;
    w95_popup_open(ctx, id);
    assert(w95_popup_is_open(ctx, id));
    assert(w95_popup_begin(ctx, id, anchor, 100, 40, &actual));
    assert(actual.x == 60 && actual.y == 28 && actual.w == 100 && actual.h == 40);

    if(w95_popup_client_begin(ctx, "items", 2)){
        w95_button(ctx, "A command");
        w95_end_container(ctx);
    }

    w95_popup_close(ctx);
    w95_popup_end(ctx);
    assert(!w95_popup_is_open(ctx, id));
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_window_placement(void){
    s_w95 *ctx = w95_create(NULL);
    s_test_desktop desk = {.left = true, .right = true};
    s_w95_window_placement left, right;
    const s_w95_window_placement saved = {{35, 55, 170, 150}, false, false};

    assert(ctx && !w95_window_get_placement(ctx, "Left", &left));
    assert(w95_window_set_placement(ctx, "Left", saved));
    test_frame(ctx, &desk, (s_w95_input){0});
    assert(w95_window_get_placement(ctx, "Left", &left));
    assert(left.bounds.x == saved.bounds.x && left.bounds.h == saved.bounds.h);
    w95_window_arrange(ctx, W95_TILE_HORIZONTAL);
    assert(w95_window_get_placement(ctx, "Right", &right));
    assert(w95_window_get_placement(ctx, "Left", &left));
    assert(left.bounds.y == 38 && left.bounds.h == 156 && right.bounds.y == 194);
    w95_window_arrange(ctx, W95_TILE_VERTICAL);
    assert(w95_window_get_placement(ctx, "Right", &right));
    assert(right.bounds.x == 250 && right.bounds.w == 250);
    assert(w95_window_is_active(ctx, "Right"));
    w95_window_arrange(ctx, W95_MAXIMIZE_ACTIVE);
    assert(w95_window_get_placement(ctx, "Right", &right) && right.maximized);
    right.minimized = true;
    assert(w95_window_set_placement(ctx, "Right", right));
    w95_window_arrange(ctx, W95_CASCADE);
    assert(w95_window_get_placement(ctx, "Right", &right) && right.minimized && right.maximized);
    w95_window_arrange(ctx, W95_RESTORE_ALL);
    assert(w95_window_get_placement(ctx, "Right", &right) && !right.minimized && !right.maximized);
    w95_destroy(ctx);
}

/*========================================================================*/

void test_windows(void){
    s_w95 *ctx = w95_create(NULL);
    s_test_desktop desk = {.left = true, .right = true};
    assert(ctx);
    test_frame(ctx, &desk, (s_w95_input){0});
    int button_y = desk.left_client.y + 19;

    test_click(ctx, &desk, 110, button_y);
    assert(desk.right_clicks == 1 && !desk.left_clicks);
    test_click(ctx, &desk, 55, button_y);
    test_click(ctx, &desk, 110, button_y);
    assert(desk.left_clicks == 2 && desk.right_clicks == 1);

    test_click(ctx, &desk, 15, 25);
    test_frame(ctx, &desk, (s_w95_input){.key = {[W95_KEY_SPACE] = true}});
    assert(desk.root_clicks == 2);
    test_frame(ctx, &desk, (s_w95_input){.alt = true, .key = {[W95_KEY_F] = true}});
    test_frame(ctx, &desk, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    test_frame(ctx, &desk, (s_w95_input){.key = {[W95_KEY_RIGHT] = true}});
    test_frame(ctx, &desk, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(desk.command == 3);
    test_click(ctx, &desk, 13, 8);
    test_click(ctx, &desk, 55, button_y);
    assert(desk.left_clicks == 2);
    test_click(ctx, &desk, 13, 8);
    test_click(ctx, &desk, 25, 29);
    assert(desk.command == 1 && desk.root_clicks == 2);

    test_click(ctx, &desk, desk.combo.x + 10, desk.combo.y + 4);
    test_frame(ctx, &desk, (s_w95_input){.key = {[W95_KEY_DOWN] = true}});
    test_frame(ctx, &desk, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
    assert(desk.selected == 1);
    test_click(ctx, &desk, desk.combo.x + 10, desk.combo.y + 4);
    test_click(ctx, &desk, 55, button_y);
    assert(desk.left_clicks == 2);

    desk.modal = true;
    test_frame(ctx, &desk, (s_w95_input){0});
    test_click(ctx, &desk, 55, button_y);
    assert(desk.left_clicks == 2 && desk.modal);
    test_frame(ctx, &desk, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}});
    assert(!desk.modal);
    test_click(ctx, &desk, 55, button_y);
    assert(desk.left_clicks == 3);

    test_window_geometry(ctx, &desk);
    test_late_raise(ctx);
    test_custom_popup(ctx);
    w95_destroy(ctx);
    test_window_placement();
    test_window_overflow();
    test_task_strip();
}
