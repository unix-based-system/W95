#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int calls;
    int live;
    int fail;
} s_arrangement_heap;

/*========================================================================*/

static void *arrangement_allocate(void *user, size_t size){
    s_arrangement_heap *heap = user;

    if(++heap->calls == heap->fail){
        return NULL;
    }

    void *ptr = malloc(size);
    heap->live += ptr != NULL;

    return ptr;
}

/*========================================================================*/

static void arrangement_free(void *user, void *ptr){
    s_arrangement_heap *heap = user;
    --heap->live;
    free(ptr);
}

/*========================================================================*/

static void arrangement_measure(void){
    const s_w95_split_pane specs[] = {{.pixels = 80, .minimum = 32, .maximum = 120}, {.weight = 1}, {.weight = 3}};
    s_w95_split_position positions[3] = {0};
    s_w95_rect out[3];
    assert(w95_split_measure((s_w95_rect){5, 6, 370, 111}, true, 5, specs, NULL, 3, out));
    assert(out[0].w == 80 && out[1].w == 70 && out[2].w == 210 && out[2].x == 165);
    assert(w95_split_measure(out[2], false, 5, specs + 1, NULL, 2, out));
    assert(out[0].h == 26 && out[1].h == 80 && out[1].y == 37);
    positions[1] = (s_w95_split_position){.set = true, .pixels = 42};
    assert(w95_split_measure((s_w95_rect){0, 0, 320, 100}, true, 5, specs, positions, 3, out));
    assert(out[1].w == 42 && out[2].w == 188);
    assert(!w95_split_measure((s_w95_rect){0}, true, 5, specs, positions, 0, out));
    assert(!w95_split_measure((s_w95_rect){0}, true, 0, specs, positions, 3, out));
    positions[0].collapsed = true;
    assert(!w95_split_measure((s_w95_rect){0}, true, 4, specs, positions, 3, out));

    const s_w95_split_pane limited[] = {{.pixels = INT_MAX, .minimum = INT_MAX}, {.pixels = INT_MAX, .minimum = INT_MAX}, {.pixels = 0, .maximum = 2}};
    assert(w95_split_measure((s_w95_rect){0, 0, 9, 10}, true, 1, limited, NULL, 3, out));
    assert(out[0].w == 3 && out[1].w == 4 && out[2].w == 0);
    assert(w95_split_measure((s_w95_rect){0, 0, 1, 0}, true, 20, limited, NULL, 3, out));
    assert(out[0].w + out[1].w + out[2].w == 1);
    assert(w95_split_measure((s_w95_rect){0, 0, INT_MAX, 8}, true, 2, limited, NULL, 3, out));
    assert(out[2].x == INT_MAX);

    const s_w95_split_pane capped[] = {{.maximum = 10}, {.maximum = 20}};
    assert(w95_split_measure((s_w95_rect){0, 0, 80, 20}, true, 4, capped, NULL, 2, out));
    assert(out[0].w == 10 && out[1].w == 20);
}

/*========================================================================*/

static bool arrangement_split_frame(s_w95 *ctx, s_w95_split_position *positions, bool deferred, s_w95_input input, s_w95_rect *bounds){
    const s_w95_split_pane specs[] = {{.pixels = 60, .minimum = 20, .maximum = 120, .collapsible = true}, {.weight = 1, .minimum = 30}};
    w95_begin_frame(ctx, 360, 240, &input);
    test_layout_fixture(ctx, (s_w95_rect){10, 20, 200, 80});
    s_w95_split_region regions[2];
    bool changed = w95_splitter_regions(ctx, "nested split", true, 6, deferred, specs, positions, 2, regions);
    bounds[0] = w95_split_region_bounds(ctx, regions[0]);
    bounds[1] = w95_split_region_bounds(ctx, regions[1]);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return changed;
}

/*========================================================================*/

static void arrangement_splits(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_rect bounds[2];
    s_w95_split_position positions[2] = {0};
    assert(ctx);
    arrangement_split_frame(ctx, positions, true, (s_w95_input){.mx = 72, .my = 38}, bounds);
    assert(bounds[0].w == 60 && w95_cursor(ctx) == W95_CURSOR_SIZE_X);
    arrangement_split_frame(ctx, positions, true, (s_w95_input){.time = 1, .mx = 72, .my = 38, .pressed = {true}, .down = {true}}, bounds);
    arrangement_split_frame(ctx, positions, true, (s_w95_input){.time = 1.1, .mx = 108, .my = 150, .down = {true}}, bounds);
    assert(!positions[0].set && bounds[0].w == 60);
    assert(arrangement_split_frame(ctx, positions, true, (s_w95_input){.time = 1.2, .mx = 108, .my = 150, .released = {true}}, bounds));
    assert(positions[0].pixels == 96 && bounds[0].w == 96);
    s_w95_split_position saved[2];
    memcpy(saved, positions, sizeof(saved));
    assert(arrangement_split_frame(ctx, positions, false, (s_w95_input){.time = 2, .key = {[W95_KEY_HOME] = true}}, bounds));
    assert(positions[0].collapsed && bounds[0].w == 0 && bounds[1].w == 194);
    memcpy(positions, saved, sizeof(saved));
    arrangement_split_frame(ctx, positions, false, (s_w95_input){.time = 3, .mx = 108, .my = 42, .pressed = {true}, .down = {true}}, bounds);
    arrangement_split_frame(ctx, positions, false, (s_w95_input){.time = 3.1, .mx = 108, .my = 42, .released = {true}}, bounds);
    assert(arrangement_split_frame(ctx, positions, false, (s_w95_input){.time = 3.2, .mx = 108, .my = 42, .pressed = {true}, .down = {true}}, bounds));
    assert(!positions[0].set && !positions[1].set && bounds[0].w == 60);
    arrangement_split_frame(ctx, positions, false, (s_w95_input){.time = 3.25, .mx = 108, .my = 42, .released = {true}}, bounds);
    assert(bounds[0].w == 60);
    w95_destroy(ctx);
}

typedef struct{
    s_w95_dock_layout layout;
    s_w95_dock_panel panels[3];
    s_w95_rect shown[3];
    int calls[3];
    bool disabled;
    bool modal;
    double time;
} s_arrangement_test;

/*========================================================================*/

static void arrangement_draw(s_w95 *ctx, int panel, void *user){
    s_arrangement_test *test = user;
    test->shown[panel] = w95_client_rect(ctx);
    ++test->calls[panel];
    w95_button(ctx, "content button");
}

/*========================================================================*/

static void arrangement_dock_frame(s_w95 *ctx, s_arrangement_test *test, s_w95_input input){
    test->time += 0.5;
    input.time = test->time;
    w95_begin_frame(ctx, 640, 400, &input);
    w95_set_disabled(ctx, test->disabled);
    test_layout_fixture(ctx, (s_w95_rect){20, 35, 380, 240});
    w95_dockspace(ctx, "dock", test->panels, 3, &test->layout, arrangement_draw, test);
    w95_dock_floats(ctx, "dock", test->panels, 3, &test->layout, arrangement_draw, test);
    w95_message_box(ctx, "question", "Confirm?", &test->modal);
    w95_end_frame(ctx);
}

/*========================================================================*/

static void arrangement_drag(s_w95 *ctx, s_arrangement_test *test, int x, int y, int end_x, int end_y){
    arrangement_dock_frame(ctx, test, (s_w95_input){.mx = x, .my = y, .pressed = {true}, .down = {true}});
    arrangement_dock_frame(ctx, test, (s_w95_input){.mx = end_x, .my = end_y, .down = {true}});
    arrangement_dock_frame(ctx, test, (s_w95_input){.mx = end_x, .my = end_y, .released = {true}});
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void arrangement_setup(s_arrangement_test *test){
    *test = (s_arrangement_test){.panels = {
        {.title = "Files", .initial = W95_DOCK_LEFT, .min_w = 48},
        {.title = "Editor", .initial = W95_DOCK_CENTER},
        {.title = "Output", .initial = W95_DOCK_CENTER}
    }};
    assert(w95_dock_init(&test->layout, test->panels, 3));
}

/*========================================================================*/

static void arrangement_docks(void){
    s_arrangement_test test;
    arrangement_setup(&test);
    s_w95_dock_layout saved = test.layout;
    s_w95_dock_layout broken = saved;
    broken.order[1] = broken.order[0];
    assert(!w95_dock_restore(&test.layout, &broken, 3));
    assert(!memcmp(&test.layout, &saved, sizeof(saved)));
    assert(!w95_dock_move(&test.layout, INT_MAX, W95_DOCK_FLOAT, -1));
    assert(!w95_dock_move(&test.layout, 1, W95_DOCK_TOP, 2));
    assert(w95_dock_move(&test.layout, 2, W95_DOCK_LEFT, 0));
    assert(test.layout.order[0] == 2 && test.layout.selected[W95_DOCK_LEFT] == 2);
    assert(w95_dock_restore(&test.layout, &saved, 3));

    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    arrangement_dock_frame(ctx, &test, (s_w95_input){0});
    assert(test.calls[0] == 1 && test.calls[1] == 1 && !test.calls[2]);
    int first = 125;
    int second = first + w95_text_width(ctx, "Editor") + 2 * w95_style(ctx)->padding + 4 + w95_style(ctx)->check_size;
    arrangement_drag(ctx, &test, second, 43, first, 43);
    assert(test.layout.order[1] == 2 && test.layout.order[2] == 1 && test.layout.selected[W95_DOCK_CENTER] == 2);
    arrangement_drag(ctx, &test, first, 43, 45, 136);
    assert(test.layout.region[2] == W95_DOCK_LEFT && test.layout.selected[W95_DOCK_LEFT] == 2);
    arrangement_drag(ctx, &test, first, 43, 510, 290);
    assert(test.layout.region[1] == W95_DOCK_FLOAT);
    arrangement_dock_frame(ctx, &test, (s_w95_input){0});
    arrangement_dock_frame(ctx, &test, (s_w95_input){0});
    int title_y = test.shown[1].y - w95_style(ctx)->padding - w95_style(ctx)->title_h / 2;
    arrangement_drag(ctx, &test, test.shown[1].x + 40, title_y, 220, 265);
    assert(test.layout.region[1] == W95_DOCK_BOTTOM && test.layout.selected[W95_DOCK_BOTTOM] == 1);
    assert(w95_dock_restore(&test.layout, &saved, 3));
    test.panels[0].flags = W95_DOCK_NO_FLOAT;
    arrangement_drag(ctx, &test, 25, 45, 550, 310);
    assert(test.layout.region[0] == W95_DOCK_LEFT);
    test.panels[0].allowed_regions = 1u << W95_DOCK_TOP;
    arrangement_drag(ctx, &test, 25, 45, 395, 100);
    assert(test.layout.region[0] == W95_DOCK_LEFT);
    arrangement_drag(ctx, &test, 25, 45, 300, 39);
    assert(test.layout.region[0] == W95_DOCK_TOP);
    assert(w95_dock_restore(&test.layout, &saved, 3));
    test.panels[0].flags = W95_DOCK_NO_MOVE | W95_DOCK_NO_CLOSE;
    arrangement_drag(ctx, &test, 25, 45, 300, 39);
    assert(test.layout.region[0] == W95_DOCK_LEFT);
    test.panels[0].flags = 0;
    test.disabled = true;
    arrangement_drag(ctx, &test, 25, 45, 300, 39);
    assert(test.layout.region[0] == W95_DOCK_LEFT);
    test.disabled = false;
    test.modal = true;
    arrangement_dock_frame(ctx, &test, (s_w95_input){0});
    arrangement_drag(ctx, &test, 25, 45, 300, 39);
    assert(test.layout.region[0] == W95_DOCK_LEFT);
    w95_destroy(ctx);
}

/*========================================================================*/

void test_arrangement(void){
    arrangement_measure();
    arrangement_splits();
    arrangement_docks();

    for(int fail = 1; fail < 32; ++fail){
        s_arrangement_heap heap = {.fail = fail};
        s_w95_allocator allocator = {&heap, arrangement_allocate, arrangement_free};
        s_w95 *ctx = w95_create(&allocator);

        if(ctx){
            s_arrangement_test test;
            arrangement_setup(&test);
            w95_dock_move(&test.layout, 1, W95_DOCK_FLOAT, -1);
            arrangement_dock_frame(ctx, &test, (s_w95_input){0});
            arrangement_dock_frame(ctx, &test, (s_w95_input){0});
            w95_destroy(ctx);
        }

        assert(heap.live == 0);
    }
}
