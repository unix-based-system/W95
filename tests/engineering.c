#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <time.h>

static const s_w95_rect area = {10, 10, 400, 280};

/*========================================================================*/

static void coordinates(void){
    s_w95_view2 view = {.center = {1e12, -1e12}, .scale = {-20, 10}};
    s_w95_point p = {1e12 + 3.125, -1e12 - 2.25};
    s_w95_point screen = w95_view2_screen(view, area, p);
    s_w95_point local = w95_view2_local(area, screen);
    assert(local.x == 137.5 && local.y == 117.5);
    assert(w95_view2_zoom(&view, area, screen, 2, .5, 40));
    s_w95_point q = w95_view2_world(view, area, screen);
    assert(q.x == p.x && q.y == p.y && view.scale.x == -40);
    assert(!w95_view2_zoom(&view, area, screen, INFINITY, .5, 40));
    assert(!w95_view2_zoom(&view, (s_w95_rect){0}, screen, 2, .5, 40));
    assert(w95_view2_fit(&view, area, (s_w95_box2){{10, 20}, {30, 30}}, 10, false));
    assert(view.center.x == 20 && view.center.y == 25 && view.scale.x == -19 && view.scale.y == 19);
    assert(w95_view2_fit(&view, area, (s_w95_box2){{10, 20}, {30, 30}}, 10, true));
    assert(view.scale.y == 26);
    assert(!w95_view2_fit(&view, area, (s_w95_box2){.high.y = NAN}, 10, false));
    s_w95_canvas c = w95_canvas_default();
    c.units_per_world = 1000;
    c.unit_origin = (s_w95_point){100, 50};
    q = w95_canvas_units(&c, (s_w95_point){101, 48});
    assert(q.x == 1000 && q.y == -2000);
    q = w95_canvas_world(&c, q);
    assert(q.x == 101 && q.y == 48);

    const s_w95_point polygon[] = {{0, 0}, {3, 0}, {3, 4}, {1, 2}, {0, 4}};
    assert(isnan(w95_path_measure(polygon, SIZE_MAX, false)));
    assert(!w95_path_hit(polygon, SIZE_MAX, true, true, polygon[0], 0));
    assert(w95_path_measure(polygon, 3, false) == 7);
    assert(w95_path_measure(polygon, 5, true) == 9);
    assert(fabs(w95_angle2(polygon[0], polygon[1], polygon[2]) - 1.5707963267948966) < 1e-14);
    assert(isnan(w95_angle2(polygon[0], polygon[0], polygon[2])));
    assert(w95_path_hit(polygon, 5, true, true, (s_w95_point){1, 1}, 0));
    assert(!w95_path_hit(polygon, 5, true, true, (s_w95_point){1, 3}, 0));
    assert(!w95_path_hit(polygon, 5, true, false, (s_w95_point){1, 1}, .1));
    assert(w95_path_hit(polygon, 5, true, false, (s_w95_point){-.2, 1}, .3));
}

/*========================================================================*/

static void draw(s_w95 *ctx, s_w95_canvas *c, s_w95_input input, s_w95_canvas_layer layer){
    static const s_w95_shape plate = {.id = 17, .kind = W95_SHAPE_RECT, .a = {-60, -50}, .b = {60, 50}, .fill = 0xff99aaffu, .radius = 10};
    const s_w95_shape bore = {.offset = c->drag_delta, .id = 31, .kind = W95_SHAPE_ELLIPSE, .a = {-15, -15}, .b = {15, 15}, .fill = 0xdd7788ffu, .draggable = true};
    w95_begin_frame(ctx, 420, 300, &input);
    test_layout_fixture(ctx, area);
    assert(w95_canvas_begin(ctx, "Plate", c));
    assert(w95_canvas_draw(ctx, c, NULL, &plate, 1));
    assert(w95_canvas_draw(ctx, c, &layer, &bore, 1));
    w95_canvas_end(ctx, c);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    s_w95_draw_data data = w95_draw_data(ctx);
    assert(data.vertex_count >= 6);

    for(size_t i = 0; i < data.vertex_count; ++i){
        assert(isfinite(data.vertices[i].x) && isfinite(data.vertices[i].y));
    }
}

/*========================================================================*/

static void interaction(s_w95 *ctx){
    s_w95_canvas c = w95_canvas_default();
    s_w95_view2 shared = c.view;
    s_w95_canvas_layer layer = {.id = 8};
    uint64_t ids[2];
    s_w95_selection selection = {.ids = ids, .capacity = 2};
    c.selection = &selection;
    c.link = &shared;
    draw(ctx, &c, (s_w95_input){.mx = 210, .my = 150, .time = 1}, layer);
    assert(c.hovered == 31 && c.has_bounds && c.bounds.low.x == -60);
    layer.hidden = true;
    draw(ctx, &c, (s_w95_input){.mx = 210, .my = 150, .time = 2}, layer);
    assert(c.hovered == 17);
    layer.hidden = false;
    layer.clip = true;
    layer.bounds = (s_w95_box2){{2, 2}, {30, 30}};
    draw(ctx, &c, (s_w95_input){.mx = 210, .my = 150, .time = 3}, layer);
    assert(c.hovered == 17);
    layer.clip = false;
    draw(ctx, &c, (s_w95_input){.mx = 210, .my = 150, .time = 4, .pressed = {true}, .down = {true}}, layer);
    assert(w95_mouse_capture(ctx) && c.viewport.action.focused);
    draw(ctx, &c, (s_w95_input){.mx = 210, .my = 150, .time = 4.1, .released = {true}}, layer);
    assert(c.changed && selection.count == 1 && ids[0] == 31 && !w95_mouse_capture(ctx));
    draw(ctx, &c, (s_w95_input){.mx = 250, .my = 150, .time = 5, .ctrl = true, .pressed = {true}, .released = {true}}, layer);
    assert(selection.count == 2 && w95_selection_has(&selection, 17) && c.changed);
    assert(!w95_selection_set(&selection, 55, true));
    assert(w95_selection_set(&selection, 0, false));
    draw(ctx, &c, (s_w95_input){.mx = 185, .my = 125, .time = 6, .ctrl = true, .shift = true, .pressed = {true}, .down = {true}}, layer);
    draw(ctx, &c, (s_w95_input){.mx = 235, .my = 175, .time = 6.1, .released = {true}}, layer);
    assert(selection.count == 1 && ids[0] == 31 && c.changed);
    draw(ctx, &c, (s_w95_input){.mx = 210, .my = 150, .time = 7, .pressed = {true}, .down = {true}}, layer);
    draw(ctx, &c, (s_w95_input){.mx = 450, .my = 150, .time = 7.1, .down = {true}}, layer);
    assert(c.dragged == 31 && c.drag_delta.x == 240 && !c.committed);
    draw(ctx, &c, (s_w95_input){.mx = 450, .my = 150, .time = 7.2, .released = {true}}, layer);
    assert(c.committed && !w95_mouse_capture(ctx));
    c.drag_delta = (s_w95_point){0};
    c.flags = W95_CANVAS_READ_ONLY;
    draw(ctx, &c, (s_w95_input){.mx = 210, .my = 150, .time = 8, .pressed = {true}, .down = {true}}, layer);
    draw(ctx, &c, (s_w95_input){.mx = 230, .my = 150, .time = 8.1, .released = {true}}, layer);
    assert(!c.dragged && shared.center.x == -20);
    s_w95_point fixed = w95_view2_world(shared, area, (s_w95_point){260, 100});
    draw(ctx, &c, (s_w95_input){.mx = 260, .my = 100, .time = 9, .wheel_y = 2}, layer);
    s_w95_point after = w95_view2_world(shared, area, (s_w95_point){260, 100});
    assert(shared.scale.x > 1 && fabs(fixed.x - after.x) < 1e-12 && fabs(fixed.y - after.y) < 1e-12);
    assert(!w95_input(ctx)->wheel_y);
    c.flags = W95_CANVAS_LOCK_VIEW;
    double zoom = shared.scale.x;
    draw(ctx, &c, (s_w95_input){.mx = 260, .my = 100, .time = 10, .wheel_y = 2}, layer);
    assert(shared.scale.x == zoom && w95_input(ctx)->wheel_y == 2);
    c.flags = W95_CANVAS_SNAP_GRID;
    c.grid = 10;
    draw(ctx, &c, (s_w95_input){.mx = 213, .my = 151, .time = 11, .key[W95_KEY_HOME] = true}, layer);
    assert(shared.scale.x == 1 && c.snapped.x == 0 && c.snapped.y == 0);
    c.flags = W95_CANVAS_SNAP_EDGE;
    draw(ctx, &c, (s_w95_input){.mx = 272, .my = 151, .time = 12}, layer);
    assert(c.snapped.x == 60 && c.snapped.y == 1);
    draw(ctx, &c, (s_w95_input){.mx = 110, .my = 80, .time = 13, .shift = true, .pressed = {true}, .down = {true}}, layer);
    draw(ctx, &c, (s_w95_input){.mx = 310, .my = 220, .time = 13.1, .released = {true}}, layer);
    assert(shared.scale.x == 2 && shared.scale.y == 2);
    c.fit_selected = true;
    draw(ctx, &c, (s_w95_input){.time = 14}, layer);
    assert(shared.scale.x > 8 && shared.center.x == 0);
    s_w95_canvas copy = w95_canvas_default();
    copy.link = &shared;
    copy.selection = &selection;
    draw(ctx, &copy, (s_w95_input){.time = 15}, layer);
    assert(copy.selected == 31 && copy.view.scale.x == c.view.scale.x);
}

/*========================================================================*/

static void shapes(s_w95 *ctx){
    const s_w95_point points[] = {{-10, 10}, {12, 16}, {10, -8}, {-12, -12}};
    s_w95_canvas c = w95_canvas_default();
    c.flags = W95_CANVAS_GRID | W95_CANVAS_MINOR | W95_CANVAS_RULERS | W95_CANVAS_AXES | W95_CANVAS_ORIGIN | W95_CANVAS_READOUT;
    c.units = "µm";
    c.units_per_world = 1000;
    w95_begin_frame(ctx, 420, 300, &(s_w95_input){.mx = 210, .my = 150});
    test_layout_fixture(ctx, area);
    assert(w95_canvas_begin(ctx, "Primitives", &c));

    for(int i = W95_SHAPE_LINE; i <= W95_SHAPE_ANGLE; ++i){
        s_w95_shape shape = {
            .kind = (e_w95_shape)i, .a = {-35, -15}, .b = {35, 15}, .points = points, .count = i == W95_SHAPE_ANGLE ? 3 : 4,
            .fill = W95_COLOR_GREEN, .stroke = W95_COLOR_ORANGE, .rotation = .3, .sweep = 2, .pattern = W95_PATTERN_DOT,
            .image = {.texture = 3, .u1 = 1, .v1 = 1}, .text = i == W95_SHAPE_TEXT ? "Label" : NULL
        };
        assert(w95_canvas_draw(ctx, &c, NULL, &shape, 1));
    }

    assert(!w95_canvas_draw(ctx, &c, NULL, &(s_w95_shape){.a.x = NAN}, 1));
    assert(!w95_canvas_draw(ctx, &c, NULL, &(s_w95_shape){.kind = W95_SHAPE_AREA, .points = points, .count = 4, .dimension_offset = NAN}, 1));
    assert(!w95_canvas_draw(ctx, &c, NULL, &(s_w95_shape){.kind = W95_SHAPE_POLYGON, .count = SIZE_MAX}, 1));
    w95_canvas_end(ctx, &c);
    w95_end_frame(ctx);
    assert(w95_draw_data(ctx).vertex_count > 500 && !w95_error(ctx));
}

/*========================================================================*/

static void edit_layer(void *user, const s_w95_layer *layer){
    *(uint64_t *)user = layer->id;
}

/*========================================================================*/

static void layers(s_w95 *ctx){
    s_w95_layer data[] = {
        {.id = 7, .color = W95_COLOR_RED, .thickness = 1, .has_limits = true, .lower = .5, .upper = 1},
        {.id = 9, .color = W95_COLOR_BLUE, .thickness = 3, .has_limits = true, .lower = 2, .upper = 2.5}
    };
    s_w95_layer_stack stack = {.layers = data, .count = 2};
    s_w95_layer_view v = w95_layer_defaults();
    double total;
    assert(w95_stack_thickness(&stack, &total) && total == 4);
    assert(!w95_layer_status(data) && w95_layer_status(data + 1) == 1);
    v.coloring = W95_LAYER_STATUS;
    assert(w95_layer_color(&v, data + 1) == v.above);
    w95_layer_isolate(&stack, 7);
    assert(data[1].hidden && !data[0].hidden);
    w95_layer_isolate(&stack, 0);
    assert(!data[1].hidden);

    for(int i = 0; i < 4; ++i){
        v.schematic = i & 1;
        v.vertical = i >= 2;
        s_w95_input input = {.mx = v.vertical ? 210 : 160, .my = v.vertical ? 120 : 150, .pressed = {true}, .released = {true}, .time = 100 + i};
        w95_begin_frame(ctx, 420, 300, &input);
        test_layout_fixture(ctx, area);
        assert(w95_layer_view(ctx, "Sample", &v, &stack, 1));
        w95_end_frame(ctx);
        assert(v.distorted == v.schematic);
        assert(v.canvas.selected == (v.schematic ? 7u : 9u));
        assert(!w95_error(ctx));
    }

    uint64_t edited = 0;
    v.edit = edit_layer;
    v.user = &edited;
    v.schematic = false;
    v.vertical = false;
    v.canvas.view.center.x = -105;

    for(int i = 0; i < 2; ++i){
        s_w95_input input = {.mx = 210, .my = 150, .pressed = {true}, .released = {true}, .time = 110 + .1 * i};
        w95_begin_frame(ctx, 420, 300, &input);
        test_layout_fixture(ctx, area);
        assert(w95_layer_view(ctx, "Sample", &v, &stack, 1));
        w95_end_frame(ctx);
    }

    assert(edited == 7 && v.canvas.view.center.x == -105);

    for(int i = 0; i < 2; ++i){
        s_w95_input input = {.mx = 20, .my = 17, .pressed = {true}, .released = {true}, .time = 120 + i};
        w95_begin_frame(ctx, 420, 300, &input);
        test_layout_fixture(ctx, area);
        assert(w95_layer_legend(ctx, "Legend", &v, &stack));
        w95_end_frame(ctx);
        assert(data[0].hidden == !i && !data[1].hidden);
    }

    stack.repeat = 1000;
    v.spacing = 1;
    w95_begin_frame(ctx, 420, 300, NULL);
    test_layout_fixture(ctx, area);
    assert(w95_layer_view(ctx, "Sample", &v, &stack, 1));
    w95_end_frame(ctx);
    assert(v.distorted && v.canvas.has_bounds && !w95_error(ctx));

    stack.repeat = 3;
    data[1].gap = .25;
    assert(w95_stack_thickness(&stack, &total) && total == 12.75);
    data[1].missing = true;
    assert(w95_stack_thickness(&stack, &total) && total == 3.75);
    data[1].thickness = INFINITY;
    assert(!w95_stack_thickness(&stack, &total));
}

/*========================================================================*/

static void hatched_layers(s_w95 *ctx){
    s_w95_point contour[256];

    for(int i = 0; i < 256; ++i){
        double angle = acos(-1.0) * i / 128;
        contour[i] = (s_w95_point){.5 + .5 * cos(angle), .5 + .5 * sin(angle)};
    }

    s_w95_layer layer = {.id = 1, .color = W95_COLOR_RED, .thickness = 1, .contour = contour, .vertices = 256};
    s_w95_layer_stack stack = {.layers = &layer, .count = 1};
    s_w95_layer_view view = w95_layer_defaults();
    size_t vertices[4];
    view.canvas.view.scale = (s_w95_point){100, 100};
    view.canvas.selected = layer.id;
    view.dimensions = false;

    for(int i = 0; i < 4; ++i){
        view.canvas.view.center.x = i < 2 ? 0 : 200;
        layer.hatch = i & 1;
        w95_begin_frame(ctx, 420, 300, NULL);
        test_layout_fixture(ctx, area);
        assert(w95_layer_view(ctx, "Coating", &view, &stack, 1));
        w95_end_frame(ctx);
        assert(view.canvas.has_bounds && view.canvas.has_selected && !w95_error(ctx));
        vertices[i] = w95_draw_data(ctx).vertex_count;
    }

    assert(vertices[1] > vertices[0] && vertices[2] == vertices[3]);
}

typedef struct{
    int live;
    int calls;
    bool fail;
} s_upload;

/*========================================================================*/

static bool renderer(void *user, s_w95_texture *texture, int w, int h, const uint8_t *rgba, s_w95_rect dirty){
    s_upload *u = user;

    if(!rgba){
        --u->live;
        *texture = 0;

        return true;
    }

    ++u->calls;

    if(u->fail){
        return false;
    }

    if(!*texture){
        assert(dirty.w == w && dirty.h == h);
        ++u->live;
        *texture = u->calls + 1;
    }

    return true;
}

/*========================================================================*/

static void ownership(void){
    s_upload log = {0};
    uint8_t rgba[8 * 8 * 4] = {0};

    for(int n = 0; n < 2; ++n){
        s_w95 *ctx = w95_create(NULL);
        w95_surface_renderer(ctx, renderer, &log);
        int start = log.calls;

        for(int i = 0; i < 64; ++i){
            s_w95_rect r = {20, 20, 1 + i % 8, 8};
            w95_begin_frame(ctx, 100, 100, NULL);
            assert(w95_surface_present(ctx, 77, r, rgba, true));
            r.x += 20;
            assert(w95_surface_present(ctx, 78, r, rgba, true));
            w95_end_frame(ctx);
            assert(!w95_error(ctx) && log.live == 2);
        }

        assert(log.calls == start + 128);
        assert(w95_surface_drop(ctx, 77));
        assert(!w95_surface_drop(ctx, 77));
        log.fail = true;
        w95_begin_frame(ctx, 100, 100, NULL);
        assert(!w95_surface_present(ctx, 78, (s_w95_rect){0, 0, 8, 8}, rgba, false));
        w95_end_frame(ctx);
        log.fail = false;
        w95_begin_frame(ctx, 100, 100, NULL);
        assert(w95_surface_present(ctx, 78, (s_w95_rect){0, 0, 8, 8}, rgba, true));
        w95_end_frame(ctx);
        assert(log.calls == start + 130);
        w95_destroy(ctx);
        assert(!log.live);
    }
}

/*========================================================================*/

static void overlapping(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_canvas c[2] = {w95_canvas_default(), w95_canvas_default()};
    bool open[] = {true, true};
    const s_w95_shape target = {.id = 5, .kind = W95_SHAPE_RECT, .a = {-500, -500}, .b = {500, 500}, .fill = W95_COLOR_BLUE};
    const char *names[] = {"Background", "Inspector"};

    for(int frame = 0; frame < 6; ++frame){
        s_w95_input input = {.mx = 205, .my = 128, .time = 10 + frame};
        input.pressed[0] = frame == 3;
        input.released[0] = frame == 4;
        input.down[0] = frame == 3;
        input.wheel_y = frame == 5;
        w95_begin_frame(ctx, 600, 450, &input);
        w95_workspace(ctx, (s_w95_rect){0, 0, 600, 450});

        for(int i = 0; i < 2; ++i){
            if(w95_begin_window(ctx, names[i], (s_w95_rect){10 + i * 60, 10 + i * 20, 350, 260}, &open[i], W95_WINDOW_DEFAULT)){
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});

                if(w95_canvas_begin(ctx, "Plate", &c[i])){
                    assert(w95_canvas_draw(ctx, &c[i], NULL, &target, 1));
                    w95_canvas_end(ctx, &c[i]);
                }

                w95_end_window(ctx);
            }
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(!c[0].selected && c[1].selected == 5);
    assert(c[0].view.scale.x == 1 && c[1].view.scale.x > 1);
    w95_destroy(ctx);
}

/*========================================================================*/

static void stress(s_w95 *ctx, bool bench){
    const size_t count = 100000;
    s_w95_shape *points = calloc(count, sizeof(*points));
    assert(points);

    for(size_t i = 0; i < count; ++i){
        points[i] = (s_w95_shape){.kind = W95_SHAPE_POINT, .a = {i % 500, i / 500}, .id = i + 1, .size = 1, .marker = W95_MARKER_SQUARE};
    }

    s_w95_layer layer = {.id = 1, .thickness = .002, .color = W95_COLOR_ORANGE};
    s_w95_layer_stack stack = {.layers = &layer, .count = 1, .repeat = 5000};
    s_w95_layer_view view = w95_layer_defaults();
    s_w95_canvas c = w95_canvas_default();
    c.view.center = (s_w95_point){250, 100};
    c.view.scale = (s_w95_point){3, 3};
    int frames = bench ? 20 : 2;
    clock_t start = clock();
    size_t bytes = 0;

    for(int i = 0; i <= frames; ++i){
        w95_begin_frame(ctx, 800, 600, NULL);
        w95_layout_grid(ctx, 2);
        assert(w95_canvas_begin(ctx, "Probes", &c));
        assert(w95_canvas_draw(ctx, &c, NULL, points, count));
        w95_canvas_end(ctx, &c);
        bool drawn = w95_layer_view(ctx, "Stack", &view, &stack, 1);
        assert(drawn || (!i && w95_layout_pending(ctx)));
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(i == 1){
            bytes = w95_memory_used(ctx);
            start = clock();
        }
    }

    if(bench){
        printf("100000 markers + 5000 layers, 800x600, %.3f ms/frame, %llu context bytes (%llu after warmup)\n",
               1000.0 * (clock() - start) / CLOCKS_PER_SEC / (frames - 1), (unsigned long long)w95_memory_used(ctx), (unsigned long long)bytes);
    }

    free(points);
}

/*========================================================================*/

static void bench_layers(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_layer layer = {.id = 1, .thickness = .002, .color = W95_COLOR_ORANGE, .hatch = true};
    s_w95_layer_stack stack = {.layers = &layer, .count = 1, .repeat = 5000};
    s_w95_layer_view view = w95_layer_defaults();
    const int frames = 20;
    clock_t start = 0;
    assert(ctx);
    view.canvas.view.scale = (s_w95_point){100, 100};

    for(int i = 0; i <= frames; ++i){
        view.canvas.view.center.x = i * .125;
        w95_begin_frame(ctx, 800, 600, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 800, 600});
        assert(w95_layer_view(ctx, "Stack", &view, &stack, 1));
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(!i){
            start = clock();
        }
    }

    double ms = 1000.0 * (clock() - start) / CLOCKS_PER_SEC / frames;
    printf("5000 hatched layers at 100x, 800x600, %.3f ms/frame, %llu vertices\n", ms, (unsigned long long)w95_draw_data(ctx).vertex_count);
    w95_destroy(ctx);
}

/*========================================================================*/

int main(int argc, char **argv){
    coordinates();
    ownership();
    overlapping();
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    interaction(ctx);
    shapes(ctx);
    assert(w95_theme_apply(ctx, W95_THEME_DARK));
    assert(w95_set_pixel_scale(ctx, 2));
    layers(ctx);
    stress(ctx, argc == 2 && !strcmp(argv[1], "--bench"));
    hatched_layers(ctx);
    w95_destroy(ctx);

    if(argc == 2 && !strcmp(argv[1], "--bench")){
        bench_layers();
    }

    puts("Canvas, layer inspection, linked selection and surface ownership passed.");

    return 0;
}
