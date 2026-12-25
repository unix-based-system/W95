#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    size_t calls;
    size_t fail;
    size_t live;
} s_heap;

/*========================================================================*/

static void *test_alloc(void *user, size_t size){
    s_heap *heap = user;

    if(++heap->calls == heap->fail){
        return NULL;
    }

    void *p = malloc(size);

    if(p){
        ++heap->live;
    }

    return p;
}

/*========================================================================*/

static void test_free(void *user, void *p){
    s_heap *heap = user;

    if(p){
        assert(heap->live > 0);
        --heap->live;
        free(p);
    }
}

/*========================================================================*/

static void check_file(const char *path, const char *token){
    FILE *f = fopen(path, "rb");
    assert(f && !fseek(f, 0, SEEK_END));
    long length = ftell(f);
    assert(length > 0 && length < 1000000 && !fseek(f, 0, SEEK_SET));
    char *text = malloc((size_t)length + 1);
    assert(text && fread(text, 1, (size_t)length, f) == (size_t)length);
    text[length] = '\0';
    assert(strstr(text, token));
    free(text);
    assert(!fclose(f));
}

/*========================================================================*/

static s_w95_input press(int x, int y){
    return (s_w95_input){.mx = x, .my = y, .pressed[W95_MOUSE_LEFT] = true, .down[W95_MOUSE_LEFT] = true};
}

/*========================================================================*/

static s_w95_input release(int x, int y){
    return (s_w95_input){.mx = x, .my = y, .released[W95_MOUSE_LEFT] = true};
}

/*========================================================================*/

static bool add_device(s_w95_nodes *editor, s_w95_id id, s_w95_id group){
    s_w95_node node = {.id = id, .title = "Device", .group = group, .body = "48 kHz\nStereo"};
    s_w95_port input = {.id = 2 * id, .node = id, .label = "In", .type = 7, .multiple = true};
    s_w95_port output = {.id = 2 * id + 1, .node = id, .label = "Out", .type = 7, .multiple = true, .output = true};

    return w95_nodes_set_node(editor, node) && w95_nodes_set_port(editor, input) && w95_nodes_set_port(editor, output);
}

/*========================================================================*/

static bool add_cable(s_w95_nodes *editor, s_w95_id id, s_w95_id from, s_w95_id to){
    return w95_nodes_set_link(editor, (s_w95_link){.id = id, .from = 2 * from + 1, .to = 2 * to, .label = "Audio", .arrow = true});
}

/*========================================================================*/

static bool validate(s_w95_id from, s_w95_id to, void *user){
    (void)user;

    return from / 2 != to / 2;
}

/*========================================================================*/

static void test_model(void){
    s_w95_nodes *editor = w95_nodes_create(NULL);
    assert(editor && !w95_nodes_set_node(editor, (s_w95_node){0}));
    assert(!w95_nodes_set_node(editor, (s_w95_node){.id = 1, .x = NAN}));
    assert(!w95_nodes_set_port(editor, (s_w95_port){.id = 1, .node = 4}));
    assert(!add_cable(editor, 1, 1, 2));
    assert(add_device(editor, 1, 0) && add_device(editor, 2, 0));
    assert(w95_nodes_count(editor) == 2 && !w95_nodes_at(editor, 2));
    assert(w95_nodes_port_count(editor) == 4 && w95_nodes_port_at(editor, 0) == 2);
    w95_nodes_callbacks(editor, NULL, validate, NULL);
    assert(!w95_nodes_compatible(editor, 3, 2));
    assert(!w95_nodes_compatible(editor, 4, 3));
    assert(w95_nodes_compatible(editor, 3, 4));

    s_w95_port single = {.id = 4, .node = 2, .label = "Input", .type = 8};
    assert(w95_nodes_set_port(editor, single));
    assert(!w95_nodes_compatible(editor, 3, 4));
    single.type = 7;
    assert(w95_nodes_set_port(editor, single) && add_cable(editor, 1, 1, 2));
    single.output = true;
    assert(!w95_nodes_set_port(editor, single));
    assert(!add_cable(editor, 2, 1, 2) && add_cable(editor, 1, 1, 2));
    assert(w95_nodes_link_count(editor) == 1 && w95_nodes_link_at(editor, 0) == 1);

    char name[] = "Audio interface";
    w95_nodes_state(editor, 1)->selected = true;
    w95_nodes_state(editor, 1)->collapsed = true;
    w95_nodes_state(editor, 1)->x = -128.75;
    assert(w95_nodes_set_node(editor, (s_w95_node){.id = 1, .title = name, .x = 300}));
    name[0] = 'X';
    assert(!strcmp(w95_nodes_node(editor, 1)->title, "Audio interface"));
    assert(w95_nodes_state(editor, 1)->selected && w95_nodes_state(editor, 1)->collapsed);
    assert(w95_nodes_state(editor, 1)->x == -128.75);
    assert(w95_nodes_remove_port(editor, 4));
    assert(!w95_nodes_link_count(editor) && !w95_nodes_port(editor, 4));
    assert(add_cable(editor, 1, 2, 1));
    assert(w95_nodes_remove_node(editor, 1));
    assert(!w95_nodes_node(editor, 1) && !w95_nodes_link_count(editor) && !w95_nodes_port(editor, 3));
    assert(w95_nodes_at(editor, 0) == 2 && w95_nodes_port(editor, 5));
    w95_nodes_destroy(editor);
}

/*========================================================================*/

static bool overlaps(s_w95_node_state a, s_w95_node_state b){
    return a.x < b.x + b.w && a.x + a.w > b.x && a.y < b.y + b.h && a.y + a.h > b.y;
}

/*========================================================================*/

static void test_layout_and_trace(void){
    s_w95_nodes *editor = w95_nodes_create(NULL);
    s_w95_node group = {.id = 10, .title = "Group", .flags = W95_NODE_GROUP};
    assert(w95_nodes_set_node(editor, group));
    assert(w95_nodes_set_node(editor, (s_w95_node){.id = 11, .group = 10, .flags = W95_NODE_GROUP}));
    group.group = 11;
    assert(!w95_nodes_set_node(editor, group));

    for(unsigned i = 1; i <= 8; ++i){
        assert(add_device(editor, i, i <= 2 ? 11 : i == 3 ? 10 : 0));
    }

    assert(add_cable(editor, 1, 1, 2));
    assert(add_cable(editor, 2, 2, 3));
    assert(add_cable(editor, 3, 3, 4));
    assert(add_cable(editor, 4, 2, 5));
    assert(add_cable(editor, 5, 6, 7));
    assert(add_cable(editor, 6, 7, 8));
    assert(add_cable(editor, 7, 8, 6));

    for(int vertical = 0; vertical < 2; ++vertical){
        s_w95_node_state first[8];
        assert(w95_nodes_layout(editor, vertical, 52, 33));

        for(unsigned i = 0; i < 8; ++i){
            first[i] = *w95_nodes_state(editor, i + 1);
            assert(first[i].w > 0 && first[i].h > 0);

            for(unsigned j = 0; j < i; ++j){
                assert(!overlaps(first[i], first[j]));
            }
        }

        for(unsigned i = 1; i < 4; ++i){
            assert(vertical ? first[i].y >= first[i - 1].y + first[i - 1].h : first[i].x >= first[i - 1].x + first[i - 1].w);
        }

        assert(overlaps(first[0], *w95_nodes_state(editor, 10)));
        assert(!overlaps(first[3], *w95_nodes_state(editor, 10)));
        assert(w95_nodes_layout(editor, vertical, 52, 33));

        for(unsigned i = 0; i < 8; ++i){
            const s_w95_node_state *state = w95_nodes_state(editor, i + 1);
            assert(state->x == first[i].x && state->y == first[i].y);
        }
    }

    w95_nodes_collapse(editor, true);
    assert(w95_nodes_layout(editor, false, 52, 33));
    w95_nodes_collapse(editor, false);
    assert(w95_nodes_trace(editor, W95_NODES_NONE));

    for(unsigned i = 1; i <= 8; ++i){
        for(unsigned j = 1; j < i; ++j){
            assert(!overlaps(*w95_nodes_state(editor, i), *w95_nodes_state(editor, j)));
        }
    }

    assert(w95_nodes_link_count(editor) == 7 && w95_nodes_link(editor, 7)->from == 17);
    w95_nodes_state(editor, 3)->selected = true;
    assert(w95_nodes_trace(editor, W95_NODES_INPUTS));
    assert(w95_nodes_state(editor, 2)->traced && !w95_nodes_state(editor, 1)->traced);
    assert(w95_nodes_trace(editor, W95_NODES_UPSTREAM));
    assert(w95_nodes_state(editor, 1)->traced && !w95_nodes_state(editor, 4)->traced);
    assert(w95_nodes_trace(editor, W95_NODES_CHAIN));
    assert(w95_nodes_state(editor, 1)->traced && w95_nodes_state(editor, 4)->traced);
    assert(!w95_nodes_state(editor, 5)->traced && !w95_nodes_state(editor, 6)->traced);
    w95_nodes_clear_selection(editor);
    w95_nodes_state(editor, 1)->selected = true;
    assert(w95_nodes_trace(editor, W95_NODES_OUTPUTS));
    assert(w95_nodes_state(editor, 2)->traced && !w95_nodes_state(editor, 3)->traced);
    w95_nodes_state(editor, 6)->selected = true;
    assert(w95_nodes_trace(editor, W95_NODES_DOWNSTREAM));
    assert(w95_nodes_state(editor, 4)->traced && w95_nodes_state(editor, 8)->traced);
    assert(w95_nodes_trace(editor, W95_NODES_NONE) && !w95_nodes_state(editor, 2)->traced);
    assert(w95_nodes_search(editor, "48 KHZ") == 8);
    assert(w95_nodes_next_match(editor, false) && w95_nodes_next_match(editor, true));
    assert(!w95_nodes_search(editor, "Absent device"));
    assert(w95_nodes_remove_node(editor, 11) && w95_nodes_node(editor, 1)->group == 10);
    assert(w95_nodes_link_count(editor) == 7);
    w95_nodes_destroy(editor);
}

/*========================================================================*/

static void test_empty_labels(void){
    s_heap heap = {0};
    s_w95_allocator allocator = {&heap, test_alloc, test_free};
    s_w95_nodes *editor = w95_nodes_create(&allocator);
    assert(editor && add_device(editor, 1, 0) && add_device(editor, 2, 0) && add_cable(editor, 1, 1, 2));

    size_t live = heap.live;
    heap.fail = heap.calls + 1u;
    s_w95_link link = *w95_nodes_link(editor, 1);
    link.label = "";
    assert(w95_nodes_set_link(editor, link));
    assert(heap.live == live - 1u && !*w95_nodes_link(editor, 1)->label);
    assert(!add_cable(editor, 1, 1, 2) && !*w95_nodes_link(editor, 1)->label);
    assert(add_cable(editor, 1, 1, 2));
    assert(heap.live == live && !strcmp(w95_nodes_link(editor, 1)->label, "Audio"));

    s_w95_port port = *w95_nodes_port(editor, 3);
    port.label = NULL;
    port.tooltip = "Output";
    assert(w95_nodes_set_port(editor, port));
    assert(!*w95_nodes_port(editor, 3)->label && !strcmp(w95_nodes_port(editor, 3)->tooltip, "Output"));
    assert(w95_nodes_set_port(editor, *w95_nodes_port(editor, 3)));
    assert(!strcmp(w95_nodes_port(editor, 3)->tooltip, "Output"));
    assert(w95_nodes_set_node(editor, (s_w95_node){.id = 1}));
    assert(!*w95_nodes_node(editor, 1)->title && !*w95_nodes_node(editor, 1)->body);
    w95_nodes_destroy(editor);
    assert(!heap.live);
}

/*========================================================================*/

//<----- fail each allocation in turn, including initial index growth and traversal work arrays.
static void test_allocations(void){
    for(size_t fail = 1; ; ++fail){
        s_heap heap = {.fail = fail};
        s_w95_allocator allocator = {&heap, test_alloc, test_free};
        s_w95_nodes *editor = w95_nodes_create(&allocator);

        if(editor && add_device(editor, 1, 0) && add_device(editor, 2, 0) && add_cable(editor, 1, 1, 2)){
            w95_nodes_state(editor, 1)->selected = true;
            w95_nodes_layout(editor, false, 50, 30);
            w95_nodes_trace(editor, W95_NODES_CHAIN);
            heap.fail = 0;
            assert(w95_nodes_layout(editor, false, 50, 30));
            assert(w95_nodes_trace(editor, W95_NODES_CHAIN));
        }

        w95_nodes_destroy(editor);
        assert(!heap.live);

        if(heap.calls < fail){
            break;
        }
    }
}

typedef struct{
    s_w95 *ctx;
    s_w95_nodes *editor;
    s_w95_rect area;
    s_w95_rect button;
    double time;
    int edits;
    int actions;
    bool editable;
    bool disabled;
    s_w95_nodes_event event;
} s_fixture;

/*========================================================================*/

static void record_action(s_w95_nodes *editor, s_w95_nodes_event event, void *user){
    s_fixture *f = user;
    ++f->actions;
    f->event = event;

    if(event.command == W95_NODES_CONNECT){
        assert(w95_nodes_set_link(editor, (s_w95_link){.id = 90, .from = event.from, .to = event.to, .color = 0xfe215bffu, .thickness = 3.0f}));
    }else if(event.command == W95_NODES_DELETE && w95_nodes_link_selected(editor, 90)){
        assert(w95_nodes_remove_link(editor, 90));
    }
}

/*========================================================================*/

static void test_content(s_w95 *ctx, s_w95_id id, bool editable, void *user){
    s_fixture *f = user;
    assert(id == 1);
    f->editable = editable;

    if(w95_button(ctx, "Enabled")){
        ++f->edits;
    }

    f->button = w95_last_rect(ctx);
}

/*========================================================================*/

static s_w95_draw_data frame(s_fixture *f, s_w95_input input){
    input.time = f->time += 0.1;
    w95_begin_frame(f->ctx, 820, 520, &input);
    test_layout_fixture(f->ctx, f->area);
    s_w95_rect clip = w95_inset(f->area, 6);
    assert(w95_push_clip(f->ctx, clip));
    w95_set_disabled(f->ctx, f->disabled);
    w95_node_editor(f->ctx, "Assembly", f->editor);
    w95_pop_clip(f->ctx);
    w95_end_frame(f->ctx);
    assert(!w95_error(f->ctx));
    s_w95_draw_data draw = w95_draw_data(f->ctx);
    assert(draw.vertex_count && draw.command_count);

    for(size_t i = 0; i < draw.command_count; ++i){
        s_w95_rect r = draw.commands[i].clip;
        assert(r.x >= clip.x && r.y >= clip.y);
        assert(r.x + r.w <= clip.x + clip.w && r.y + r.h <= clip.y + clip.h);
    }

    return draw;
}

/*========================================================================*/

static void drag(s_fixture *f, int x0, int y0, int x1, int y1, bool shift){
    s_w95_input start = press(x0, y0);
    s_w95_input stop = release(x1, y1);
    start.shift = stop.shift = shift;
    frame(f, start);
    frame(f, (s_w95_input){.mx = x1, .my = y1, .down[W95_MOUSE_LEFT] = true, .shift = shift});
    frame(f, stop);
}

/*========================================================================*/

static void test_interaction(e_w95_nodes_mode mode){
    s_fixture f = {.ctx = w95_create(NULL), .editor = w95_nodes_create(NULL), .area = {40, 30, 580, 280}};
    s_w95_nodes *editor = f.editor;
    assert(f.ctx && editor);

    if(mode != W95_NODES_READ_ONLY){
        w95_nodes_mode(editor, mode);
    }

    w95_nodes_callbacks(editor, record_action, validate, &f);
    assert(add_device(editor, 1, 0) && add_device(editor, 2, 0));
    s_w95_node a = {.id = 1, .title = "Device A", .content = test_content, .content_height = 30, .user = &f};
    assert(w95_nodes_set_node(editor, a));
    s_w95_node_state *left = w95_nodes_state(editor, 1);
    s_w95_node_state *right = w95_nodes_state(editor, 2);
    left->x = 40;
    right->x = 355;
    left->y = right->y = 40;
    frame(&f, (s_w95_input){0});
    frame(&f, (s_w95_input){0});
    assert(w95_nodes_view(editor)->zoom == 1.0);
    assert(f.editable == (mode == W95_NODES_EDIT));
    assert(f.button.w > 10 && f.button.h > 10);

    int bx = f.button.x + 5;
    int by = f.button.y + 5;
    drag(&f, bx, by, bx + 3, by + 3, false);
    assert(f.edits == (mode == W95_NODES_EDIT));
    assert(left->x == 40 && left->y == 40 && w95_nodes_view(editor)->pan_x == 0);

    if(mode == W95_NODES_EDIT){
        //<----- right clicks on embedded controls and the minimap must not open
        //<----- canvas commands that act on a stale selection.
        right->selected = true;
        w95_nodes_view(editor)->minimap = true;
        frame(&f, (s_w95_input){.mx = bx, .my = by, .pressed[W95_MOUSE_RIGHT] = true});
        frame(&f, (s_w95_input){.key[W95_KEY_END] = true});
        frame(&f, (s_w95_input){.key[W95_KEY_ENTER] = true});
        frame(&f, (s_w95_input){.mx = 580, .my = 278, .pressed[W95_MOUSE_RIGHT] = true});
        frame(&f, (s_w95_input){.key[W95_KEY_END] = true});
        frame(&f, (s_w95_input){.key[W95_KEY_ENTER] = true});
        assert(right->selected && !f.actions);
        w95_nodes_view(editor)->minimap = false;
        w95_nodes_clear_selection(editor);
    }

    s_w95_point p = w95_nodes_screen(editor, (s_w95_point){left->x + 48, left->y + 10});
    drag(&f, (int)p.x, (int)p.y, (int)p.x + 22, (int)p.y + 27, false);
    assert(left->selected && !right->selected);
    assert(left->x == (mode == W95_NODES_READ_ONLY ? 40 : 62));
    assert(left->y == (mode == W95_NODES_READ_ONLY ? 40 : 67));
    frame(&f, (s_w95_input){.key[W95_KEY_DELETE] = true});
    assert(f.actions == (mode == W95_NODES_EDIT));

    left->x = left->y = 40;
    s_w95_point source = w95_nodes_screen(editor, (s_w95_point){left->x + left->w, left->y + left->h - 13});
    s_w95_point target = w95_nodes_screen(editor, (s_w95_point){right->x, right->y + right->h - 13});
    drag(&f, (int)source.x, (int)source.y, (int)target.x, (int)target.y, false);

    if(mode == W95_NODES_EDIT){
        assert(f.event.command == W95_NODES_CONNECT && f.event.from == 3 && f.event.to == 4);
        assert(w95_nodes_link_count(editor) == 1);
        s_w95_draw_data draw = frame(&f, (s_w95_input){0});
        bool painted = false;

        for(size_t i = 0; i < draw.vertex_count; ++i){
            s_w95_vertex v = draw.vertices[i];
            painted |= v.r == 0xfe && v.g == 0x21 && v.b == 0x5b;
        }

        assert(painted);
        int x = (int)((source.x + target.x) / 2);
        int y = (int)((source.y + target.y) / 2);
        drag(&f, x, y, x, y, false);
        assert(w95_nodes_link_selected(editor, 90));
        frame(&f, (s_w95_input){.key[W95_KEY_DELETE] = true});
        assert(!w95_nodes_link_count(editor));
    }else{
        assert(!f.actions && !w95_nodes_link_count(editor));
    }

    w95_nodes_clear_selection(editor);
    drag(&f, 60, 50, 580, 230, true);
    assert(left->selected && right->selected);
    drag(&f, 102, 260, 121, 251, false);
    assert(w95_nodes_view(editor)->pan_x == 19 && w95_nodes_view(editor)->pan_y == -9);
    s_w95_point anchor = {253, 183};
    s_w95_point before = w95_nodes_graph(editor, anchor);
    frame(&f, (s_w95_input){.mx = 253, .my = 183, .wheel_y = 2});
    s_w95_point after = w95_nodes_screen(editor, before);
    assert(w95_nodes_view(editor)->zoom > 1.0);
    assert(fabs(after.x - 253) < 0.01 && fabs(after.y - 183) < 0.01);
    assert(left->x == 40 && right->x == 355);
    w95_nodes_reset(editor);
    w95_nodes_clear_selection(editor);
    w95_nodes_zoom(editor, 0.05);
    p = w95_nodes_screen(editor, (s_w95_point){left->x + 80, left->y + 20});
    drag(&f, (int)p.x, (int)p.y, (int)p.x, (int)p.y, false);
    assert(left->selected && !left->collapsed);
    w95_nodes_reset(editor);
    w95_nodes_view(editor)->min_zoom = 0.5;
    w95_nodes_view(editor)->max_zoom = 1.5;
    w95_nodes_zoom(editor, 8);
    assert(w95_nodes_view(editor)->zoom == 1.5);
    w95_nodes_zoom(editor, 0.1);
    assert(w95_nodes_view(editor)->zoom == 0.5);
    frame(&f, (s_w95_input){0});
    w95_nodes_reset(editor);
    f.area = (s_w95_rect){65, 50, 685, 385};
    f.disabled = true;
    frame(&f, (s_w95_input){0});
    drag(&f, 163, 99, 183, 120, false);
    assert(left->x == 40 && left->y == 40);
    assert(!f.editable && w95_nodes_view(editor)->zoom == 1.0);
    w95_nodes_destroy(editor);
    w95_destroy(f.ctx);
}

/*========================================================================*/

static void cover_content(s_w95 *ctx, s_w95_id id, bool editable, void *user){
    int *clicks = user;
    assert(id == 2);

    if(w95_button(ctx, "Enabled")){
        assert(editable);
        ++*clicks;
    }
}

/*========================================================================*/

static void test_canvas_focus(void){
    s_fixture f = {.ctx = w95_create(NULL), .editor = w95_nodes_create(NULL), .area = {40, 30, 580, 280}};
    s_w95_node node = {.id = 1, .x = 30, .y = 30, .width = 210, .content = test_content, .content_height = 30, .user = &f};
    assert(f.ctx && f.editor && w95_nodes_set_node(f.editor, node));
    w95_nodes_mode(f.editor, W95_NODES_EDIT);
    w95_nodes_callbacks(f.editor, record_action, validate, &f);
    frame(&f, (s_w95_input){0});
    int x = f.button.x + 5;
    int y = f.button.y + 5;
    frame(&f, press(x, y));
    frame(&f, release(x, y));
    s_w95_id child = w95_focused_widget(f.ctx);
    assert(child && f.edits == 1);
    frame(&f, (s_w95_input){.mx = x, .my = y, .key[W95_KEY_DELETE] = true});
    assert(!f.actions);

    //<----- pointing at an embedded control must not remove the canvas from tab order.
    frame(&f, (s_w95_input){.mx = x, .my = y, .shift = true, .key[W95_KEY_TAB] = true});
    s_w95_id canvas = w95_focused_widget(f.ctx);
    assert(canvas && canvas != child);
    frame(&f, (s_w95_input){.key[W95_KEY_RIGHT] = true});
    assert(w95_nodes_view(f.editor)->pan_x < 0);
    frame(&f, (s_w95_input){.key[W95_KEY_PAGE_UP] = true});
    assert(w95_nodes_view(f.editor)->zoom > 1);
    w95_nodes_reset(f.editor);
    frame(&f, press(380, 160));
    assert(w95_mouse_capture(f.ctx) == canvas);
    frame(&f, (s_w95_input){.mx = 400, .my = 180, .down = {true}, .unfocused = true});
    assert(!w95_mouse_capture(f.ctx) && !w95_wants_keyboard(f.ctx));
    frame(&f, release(440, 190));
    assert(!w95_nodes_view(f.editor)->pan_x && !w95_nodes_view(f.editor)->pan_y);

    //<----- the upper node covers the control in the lower node.
    int clicks = 0;
    s_w95_node cover = {.id = 2, .x = 30, .y = 30, .width = 210, .content = cover_content, .content_height = 30, .user = &clicks};
    assert(w95_nodes_set_node(f.editor, cover));
    drag(&f, x, y, x, y, false);
    assert(f.edits == 1 && clicks == 1);
    cover.flags = W95_NODE_DISABLED;
    assert(w95_nodes_set_node(f.editor, cover));
    w95_nodes_clear_selection(f.editor);
    assert(w95_set_widget_focus(f.ctx, canvas));
    frame(&f, (s_w95_input){.ctrl = true, .key[W95_KEY_A] = true});
    assert(w95_nodes_state(f.editor, 1)->selected && !w95_nodes_state(f.editor, 2)->selected);
    frame(&f, (s_w95_input){.mx = x, .my = y, .key[W95_KEY_ENTER] = true});
    assert(f.actions == 1 && f.event.command == W95_NODES_OPEN && f.event.node == 1);
    frame(&f, (s_w95_input){.key[W95_KEY_SPACE] = true});
    assert(w95_nodes_state(f.editor, 1)->collapsed && !w95_nodes_state(f.editor, 2)->collapsed);
    frame(&f, (s_w95_input){.key[W95_KEY_ESCAPE] = true});
    assert(!w95_nodes_state(f.editor, 1)->selected && !w95_input(f.ctx)->key[W95_KEY_ESCAPE]);
    frame(&f, (s_w95_input){.key[W95_KEY_ESCAPE] = true});
    assert(w95_input(f.ctx)->key[W95_KEY_ESCAPE]);
    f.disabled = true;
    frame(&f, (s_w95_input){.key[W95_KEY_DELETE] = true});
    assert(!w95_focused_widget(f.ctx) && f.actions == 1);
    w95_nodes_destroy(f.editor);
    w95_destroy(f.ctx);
}

/*========================================================================*/

static void test_pin_picking(void){
    s_fixture f = {.ctx = w95_create(NULL), .editor = w95_nodes_create(NULL), .area = {40, 30, 580, 280}};
    s_w95_nodes *editor = f.editor;
    assert(f.ctx && editor);
    w95_nodes_mode(editor, W95_NODES_EDIT);
    w95_nodes_callbacks(editor, record_action, validate, &f);
    assert(add_device(editor, 1, 0) && add_device(editor, 2, 0));
    assert(w95_nodes_set_port(editor, (s_w95_port){.id = 15, .node = 1, .type = 7, .output = true}));
    assert(w95_nodes_set_port(editor, (s_w95_port){.id = 24, .node = 2, .type = 7}));
    s_w95_node_state *left = w95_nodes_state(editor, 1);
    s_w95_node_state *right = w95_nodes_state(editor, 2);
    left->x = 40;
    right->x = 355;
    left->y = right->y = 40;
    const double zoom[] = {0.25, 0.4, 1};

    for(size_t i = 0; i < sizeof(zoom) / sizeof(*zoom); ++i){
        w95_nodes_view(editor)->zoom = zoom[i];
        frame(&f, (s_w95_input){0});
        s_w95_point source = w95_nodes_screen(editor, (s_w95_point){left->x + left->w, left->y + left->h - 13});
        s_w95_point target = w95_nodes_screen(editor, (s_w95_point){right->x, right->y + right->h - 13});
        drag(&f, (int)round(source.x), (int)round(source.y), (int)round(target.x), (int)round(target.y), false);
        assert(f.actions == 1 && f.event.from == 15 && f.event.to == 24);
        assert(w95_nodes_remove_link(editor, 90));
        f.actions = 0;
    }

    w95_nodes_destroy(editor);
    w95_destroy(f.ctx);
}

typedef struct{
    float level;
    int choice;
    char name[16];
    int item;
    s_w95_calendar calendar;
    bool changed;
} s_parameters;

/*========================================================================*/

static void test_parameter_fields(s_w95 *ctx, s_w95_id id, bool editable, void *user){
    const char *choices[] = {"Line", "Mic"};
    s_w95_tree_node items[] = {{.label = "Audio"}, {.label = "Input", .depth = 1}};
    s_parameters *p = user;
    assert(id == 1);
    assert(w95_layout_grid(ctx, 2));
    bool changed = w95_slider(ctx, "Level", &p->level, 0, 1);
    changed |= w95_edit_combo(ctx, "Input", p->name, sizeof(p->name), choices, 2, &p->choice, false);
    changed |= w95_tree(ctx, "Channel", items, 2, &p->item);
    changed |= w95_calendar(ctx, "Date", &p->calendar, NULL) != 0;
    assert(!changed || editable);
    p->changed |= changed;
}

/*========================================================================*/

static void test_locked_fields(void){
    s_fixture f = {.ctx = w95_create(NULL), .editor = w95_nodes_create(NULL), .area = {40, 30, 580, 420}};
    s_parameters params = {.level = 2, .choice = 7, .name = "Pending", .item = 1, .calendar.first = {2025, 1, 7}};
    s_w95_node node = {.id = 1, .x = 20, .y = 20, .width = 514, .content = test_parameter_fields, .content_height = 310, .user = &params};
    assert(f.ctx && f.editor && w95_nodes_set_node(f.editor, node));

    for(int mode = W95_NODES_READ_ONLY; mode <= W95_NODES_EDIT; ++mode){
        w95_nodes_mode(f.editor, mode);
        f.disabled = mode == W95_NODES_EDIT;
        frame(&f, (s_w95_input){0});
        assert(!params.changed && params.level == 2 && params.choice == 7 && !strcmp(params.name, "Pending"));
        assert(params.item == 1 && !params.calendar.cursor.year && !params.calendar.last.year);
    }

    f.disabled = false;
    node.flags = W95_NODE_DISABLED;
    assert(w95_nodes_set_node(f.editor, node));
    frame(&f, (s_w95_input){0});
    assert(!params.changed && params.level == 2 && params.choice == 7 && !strcmp(params.name, "Pending"));
    node.flags = 0;
    assert(w95_nodes_set_node(f.editor, node));
    frame(&f, (s_w95_input){0});
    assert(params.changed && params.level == 1 && params.choice == -1 && !params.name[0]);
    assert(params.item == 0 && params.calendar.cursor.year == 2025 && params.calendar.last.year == 2025);
    w95_nodes_destroy(f.editor);
    w95_destroy(f.ctx);
}

/*========================================================================*/

static void test_independent_canvases(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_nodes *left = w95_nodes_create(NULL);
    s_w95_nodes *right = w95_nodes_create(NULL);
    assert(ctx && left && right && add_device(left, 1, 0) && add_device(right, 1, 0));
    w95_nodes_state(left, 1)->selected = true;
    w95_nodes_state(left, 1)->x = 40;
    w95_nodes_state(left, 1)->y = 30;
    w95_nodes_collapse(right, true);
    assert(w95_nodes_search(right, "Device") == 1);

    for(int i = 0; i < 6; ++i){
        s_w95_input input = {.mx = 120, .my = 50, .wheel_y = i == 3};
        w95_begin_frame(ctx, i < 4 ? 650 : 780, 340, &input);
        assert(w95_layout_grid(ctx, 2));
        w95_node_editor(ctx, "One", left);
        w95_node_editor(ctx, "Two", right);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(w95_nodes_view(left)->zoom > 1 && w95_nodes_view(right)->zoom == 1);
    assert(!w95_nodes_state(left, 1)->collapsed && w95_nodes_state(right, 1)->collapsed);
    assert(w95_nodes_state(left, 1)->selected && !w95_nodes_state(right, 1)->selected);
    assert(!w95_nodes_state(left, 1)->matched && w95_nodes_state(right, 1)->matched);
    assert(w95_nodes_screen(right, (s_w95_point){0}).x > 350);
    w95_nodes_destroy(left);
    w95_nodes_destroy(right);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_export(const char *path){
    s_fixture f = {.ctx = w95_create(NULL), .editor = w95_nodes_create(NULL), .area = {40, 30, 580, 280}};
    s_w95_nodes *editor = f.editor;
    assert(f.ctx && editor);
    assert(add_device(editor, 1, 0) && add_device(editor, 2, 0) && add_cable(editor, 1, 1, 2));
    assert(w95_nodes_set_node(editor, (s_w95_node){.id = 1, .title = "Input <A> & \"B\""}));
    w95_nodes_state(editor, 1)->x = 40;
    w95_nodes_state(editor, 2)->x = 980;
    w95_nodes_state(editor, 1)->selected = true;
    frame(&f, (s_w95_input){0});
    assert(w95_nodes_export(editor, path, W95_NODES_JSON, W95_NODES_ALL, "Report"));
    check_file(path, "\\\"B\\\"");
    check_file(path, "\"links\":[");
    assert(w95_nodes_export(editor, path, W95_NODES_DOT, W95_NODES_ALL, NULL));
    check_file(path, "digraph");
    check_file(path, "->");
    assert(w95_nodes_export(editor, path, W95_NODES_SVG, W95_NODES_SELECTED, NULL));
    check_file(path, "&lt;A&gt; &amp;");
    s_w95_bitmap image = {0};

    for(int scope = W95_NODES_ALL; scope <= W95_NODES_SELECTED; ++scope){
        assert(w95_nodes_export(editor, path, W95_NODES_PNG, (e_w95_nodes_scope)scope, NULL));
        assert(w95_image_load(path, &image, NULL, NULL));
        assert(image.width > 0 && image.height > 0);
        assert(scope == W95_NODES_ALL ? image.width > 980 : image.width <= f.area.w);
        w95_bitmap_free(&image);
    }

    w95_nodes_destroy(editor);
    w95_destroy(f.ctx);
}

/*========================================================================*/

static void test_folded_export(const char *path){
    s_w95_nodes *editor = w95_nodes_create(NULL);
    assert(editor && w95_nodes_set_node(editor, (s_w95_node){.id = 10, .title = "Rack", .flags = W95_NODE_GROUP}));
    assert(w95_nodes_set_node(editor, (s_w95_node){.id = 11, .group = 10, .title = "Inner", .flags = W95_NODE_GROUP}));
    assert(add_device(editor, 1, 11) && add_device(editor, 2, 0));
    assert(add_cable(editor, 1, 1, 2));
    assert(w95_nodes_layout(editor, false, 80, 40));
    w95_nodes_state(editor, 1)->selected = true;
    w95_nodes_state(editor, 10)->collapsed = true;
    w95_nodes_state(editor, 11)->collapsed = true;
    assert(w95_nodes_export(editor, path, W95_NODES_SVG, W95_NODES_SELECTED, NULL));
    check_file(path, ">Rack</text>");
    assert(w95_nodes_export(editor, path, W95_NODES_PNG, W95_NODES_SELECTED, NULL));
    s_w95_bitmap image = {0};
    assert(w95_image_load(path, &image, NULL, NULL));
    assert(image.height == 24 + 40);
    w95_bitmap_free(&image);
    w95_nodes_state(editor, 2)->selected = true;
    assert(w95_nodes_export(editor, path, W95_NODES_SVG, W95_NODES_SELECTED, NULL));
    check_file(path, ">Rack</text>");
    check_file(path, ">Device</text>");
    check_file(path, "<line ");
    assert(w95_nodes_export(editor, path, W95_NODES_JSON, W95_NODES_SELECTED, NULL));
    check_file(path, "\"id\":\"1\",\"group\":\"11\"");
    assert(!w95_nodes_state(editor, 10)->selected && w95_nodes_state(editor, 10)->collapsed);
    w95_nodes_state(editor, 1)->hidden = true;
    w95_nodes_state(editor, 2)->selected = false;
    assert(!w95_nodes_export(editor, path, W95_NODES_SVG, W95_NODES_SELECTED, NULL));
    w95_nodes_destroy(editor);
}

/*========================================================================*/

static void test_crossing_link(void){
    s_fixture f = {.ctx = w95_create(NULL), .editor = w95_nodes_create(NULL), .area = {10, 10, 680, 420}};
    assert(f.ctx && f.editor && add_device(f.editor, 1, 0) && add_device(f.editor, 2, 0));
    assert(w95_nodes_set_link(f.editor, (s_w95_link){.id = 1, .from = 3, .to = 4, .kind = W95_LINK_STRAIGHT}));
    s_w95_node_state *from = w95_nodes_state(f.editor, 1);
    s_w95_node_state *to = w95_nodes_state(f.editor, 2);
    from->y = to->y = 120;

    //<----- both nodes are outside the nested clip, but their link still crosses the pointer.
    for(int direction = -1; direction <= 1; direction += 2){
        from->x = direction * 2000;
        to->x = -from->x;
        w95_nodes_clear_selection(f.editor);
        frame(&f, (s_w95_input){0});
        int y = f.area.y + (int)(from->y + from->h) - 13;
        frame(&f, press(240, y));
        frame(&f, release(240, y));
        assert(w95_nodes_link_selected(f.editor, 1));
    }

    w95_nodes_destroy(f.editor);
    w95_destroy(f.ctx);
}

/*========================================================================*/

static void test_large_graph(void){
    enum{
        COUNT = 10000
    };

    s_heap heap = {0};
    s_w95_allocator allocator = {&heap, test_alloc, test_free};
    s_fixture f = {.ctx = w95_create(NULL), .editor = w95_nodes_create(&allocator), .area = {10, 10, 680, 420}};
    s_w95_nodes *editor = f.editor;
    assert(f.ctx && editor);

    for(unsigned i = 1; i <= COUNT; ++i){
        assert(add_device(editor, i, 0));

        if(i > 1){
            assert(add_cable(editor, i - 1, i - 1, i));
        }
    }

    assert(w95_nodes_layout(editor, false, 40, 40));
    w95_nodes_state(editor, 1)->selected = true;
    assert(w95_nodes_trace(editor, W95_NODES_CHAIN));
    assert(w95_nodes_state(editor, COUNT)->traced);
    frame(&f, (s_w95_input){0});
    size_t calls = heap.calls;

    for(int i = 0; i < 10; ++i){
        s_w95_draw_data draw = frame(&f, (s_w95_input){0});
        assert(draw.vertex_count < 50000 && heap.calls == calls);
    }

    w95_nodes_destroy(editor);
    w95_destroy(f.ctx);
    assert(!heap.live);
}

/*========================================================================*/

int main(int argc, char **argv){
    assert(argc == 2);
    test_model();
    test_layout_and_trace();
    test_allocations();
    test_empty_labels();
    test_interaction(W95_NODES_READ_ONLY);
    test_interaction(W95_NODES_LAYOUT_ONLY);
    test_interaction(W95_NODES_EDIT);
    test_canvas_focus();
    test_pin_picking();
    test_locked_fields();
    test_independent_canvases();
    test_export(argv[1]);
    test_folded_export(argv[1]);
    test_crossing_link();
    test_large_graph();
    puts("Node editor tests passed.");

    return 0;
}
