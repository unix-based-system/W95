#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <time.h>

#ifndef W95_NO_SCENE3

/*========================================================================*/

static void test_scene_fit(void){
    const s_w95_point3 points[] = {{-1, 0, 1}, {1, 2, 0}, {0, 0, -2}, {100, 100, -90}};
    const s_w95_point3 vectors[] = {{7, -4, 8}};
    const uint32_t indices[] = {0, 1, 2, 3, 0, 9};
    const s_w95_object3 objects[] = {
        {.series = {.label = "Mesh"}, .data = {.kind = W95_3D_SURFACE, .points = points, .count = 4, .indices = indices, .triangles = 2}},
        {.series = {.label = "Arrows"}, .data = {.kind = W95_3D_ARROWS, .points = points, .vectors = vectors, .count = 1}},
        {.series = {.label = "Box"}, .data = {.kind = W95_3D_VOXELS, .points = points, .count = 1, .size = {4, 10, 4}}},
        {.series = {.label = "Bars"}, .data = {.kind = W95_3D_BARS, .points = points, .count = 1, .size = {2, 1, 0}, .baseline = -7}},
        {.series = {.label = "Stems"}, .data = {.kind = W95_3D_STEMS, .points = points, .count = 1, .baseline = -12}},
        {.series = {.label = "Hidden", .flags = W95_SERIES_HIDDEN}, .data = {.kind = W95_3D_SCATTER, .points = points + 3, .count = 1}},
        {.series = {.label = "Fixed", .flags = W95_SERIES_NO_FIT}, .data = {.kind = W95_3D_SCATTER, .points = points + 3, .count = 1}}
    };
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    size_t count = sizeof(objects) / sizeof(objects[0]);

    assert(!w95_scene3_fit(NULL, objects, count));
    assert(!w95_scene3_fit(&scene, objects + 5, 2));
    assert(w95_scene3_fit(&scene, objects, 1));
    assert(view.axes[0].range.max > 1 && view.axes[0].range.max < 2);
    assert(w95_scene3_fit(&scene, objects, 4));
    assert(view.axes[2].range.min < -7 && view.axes[2].range.min > -8);
    assert(w95_scene3_fit(&scene, objects, count));
    assert(view.axes[0].range.min < -3 && view.axes[0].range.max > 6 && view.axes[0].range.max < 7);
    assert(view.axes[1].range.min < -5 && view.axes[1].range.max > 5 && view.axes[1].range.max < 6);
    assert(view.axes[2].range.min < -12 && view.axes[2].range.max > 9 && view.axes[2].range.max < 10);

    view.perspective = true;
    view.fov = 0.1;
    view.pan.x = 2;
    view.use_target = true;
    assert(w95_scene3_fit(&scene, objects, count));
    assert(view.zoom > 0 && view.zoom < 0.2 && !view.use_target && view.pan.x == 0);

    s_w95 *ctx = w95_create(NULL);
    scene.fit = true;

    for(int i = 0; i < 2; ++i){
        w95_begin_frame(ctx, 600, 400, NULL);
        assert(w95_plot_begin(ctx, "Scope", 0));
        assert(w95_plot_scene3(ctx, &scene, objects, count));
        assert(w95_plot_set_visible(ctx, "Stems", false));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && !scene.fit);
        assert(view.axes[2].range.min < -7 && view.axes[2].range.min > -8);

        if(i){
            assert(view.pan.x == 0.25);
        }

        view.pan.x = 0.25;
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static s_w95_view3_frame test_axis_frame(s_w95 *ctx, const s_w95_view3 *view, int width, int height){
    s_w95_view3_frame frame = {0};
    s_w95_rect area = {10, 10, width, height};
    s_w95_projection3 p;
    assert(w95_view3_prepare(&p, view, area));
    w95_begin_frame(ctx, width + 20, height + 20, NULL);
    assert(w95_push_clip(ctx, area));
    w95_view3_background(ctx, &p, &frame);
    w95_view3_foreground(ctx, &p, &frame);
    w95_pop_clip(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx) && frame.ticks);

    for(size_t j = 0; j < frame.count; ++j){
        s_w95_rect box = frame.used[j];
        assert(box.x >= area.x && box.y >= area.y && box.x + box.w <= area.x + width && box.y + box.h <= area.y + height);

        for(size_t k = 0; k < j; ++k){
            assert(!w95_overlaps(box, frame.used[k]));
        }
    }

    for(int i = 0; i < 3; ++i){
        s_w95_view3_edge edge = frame.edges[i];

        if((view->hidden_axes & (1u << i)) || edge.start < 0){
            continue;
        }

        for(int j = 0; j < 8; ++j){
            s_w95_point c = frame.corners[j];

            if(frame.valid & (1u << j)){
                assert((c.x - edge.a.x) * edge.normal.x + (c.y - edge.a.y) * edge.normal.y <= 0.751);
            }
        }

        if(frame.ticks[i].valid){
            for(size_t j = 0; j < frame.ticks[i].count; ++j){
                double value = frame.ticks[i].values[j];
                s_w95_point3 pixel;
                assert(w95_view3_project(&p, w95_view3_corner(view, edge.start, i, value), &pixel));
                assert(fabs((pixel.x - edge.a.x) * edge.normal.x + (pixel.y - edge.a.y) * edge.normal.y) < 1e-6);
            }
        }
    }

    return frame;
}

/*========================================================================*/

static void test_label_layout(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_view3 view = w95_view3_default();

    for(int i = 0; i < 3; ++i){
        view.axes[i].range = (s_w95_range){0, 100};
    }

    s_w95_view3_frame first = test_axis_frame(ctx, &view, 810, 263);
    assert(first.count >= 18);

    for(int i = 0; i < 3; ++i){
        assert(first.ticks[i].valid && first.ticks[i].count == 6);
        assert(!strcmp(first.ticks[i].labels[1], "20") && !strcmp(first.ticks[i].labels[5], "100"));
    }

    w95_view3_orbit(&view, 0.785399, 0.61548);
    s_w95_view3_frame second = test_axis_frame(ctx, &view, 810, 263);
    assert(first.ticks == second.ticks);

    for(int i = 0; i < 3; ++i){
        assert(first.edges[i].start == second.edges[i].start);
    }

    test_axis_frame(ctx, &view, 1200, 900);
    assert(first.ticks[0].target > 5);
    view.tick_density[0] = 0.25;
    test_axis_frame(ctx, &view, 1200, 900);
    assert(first.ticks[0].target < 5);

    view.tick_step[0] = 25;
    view.axes[0].precision = 2;
    view.axes[0].flags = W95_AXIS_INVERT | W95_AXIS_DECIMAL;
    test_axis_frame(ctx, &view, 800, 500);
    assert(first.ticks[0].count == 5 && !strcmp(first.ticks[0].labels[1], "25.00"));
    view.axes[0].range.max = 50;
    test_axis_frame(ctx, &view, 800, 500);
    assert(first.ticks[0].count == 3 && !strcmp(first.ticks[0].labels[2], "50.00"));

    view.axes[0].scale = W95_SCALE_LOG;
    view.axes[0].range = (s_w95_range){1, 1000};
    view.tick_step[0] = 1;
    view.equal = false;
    view.indicator = true;
    w95_view3_preset(&view, W95_VIEW3_TOP);
    s_w95_view3_frame top = test_axis_frame(ctx, &view, 740, 410);
    assert(top.ticks[0].count == 4 && !strcmp(top.ticks[0].labels[1], "10.00"));
    assert(top.edges[2].start == -1 && !strcmp(top.ticks[2].key, "Z  0 .. 100"));

    for(int k = 0; k < 120; ++k){
        view.perspective = k % 2;
        view.zoom = 0.5 + 0.025 * (k % 80);
        view.pan = (s_w95_point){0.22 * sin(k), 0.1 * cos(k)};
        w95_view3_orbit(&view, k * 0.23, k * 0.14);
        s_w95_view3_frame frame = test_axis_frame(ctx, &view, 160 + k * 5, 120 + k * 3);
        assert(frame.count >= 4);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

//<----- rolling about the line of sight preserves the silhouette and all tick spacing.
static void test_column_roll(s_w95 *ctx, s_w95_view3 view, double angle, double elevation, double zoom){
    view.zoom = zoom;
    w95_view3_orbit(&view, angle, elevation);
    s_w95_quat3 q = view.rotation;
    s_w95_view3_frame initial = test_axis_frame(ctx, &view, 607, 473);
    int targets[3];

    for(int i = 0; i < 3; ++i){
        targets[i] = initial.ticks[i].target;
    }

    for(int k = 1; k <= 1440; ++k){
        double half = k * 3.141592653589793 / 1440;
        double a = cos(half), b = sin(half);
        view.rotation = (s_w95_quat3){a * q.x - b * q.y, a * q.y + b * q.x, a * q.z + b * q.w, a * q.w - b * q.z};
        s_w95_view3_frame frame = test_axis_frame(ctx, &view, 607, 473);
        size_t expected = 3;

        for(int i = 0; i < 3; ++i){
            assert(frame.edges[i].start == initial.edges[i].start);
            assert(frame.ticks[i].target == targets[i]);
            expected += frame.ticks[i].count;
        }

        assert(frame.count == expected);
    }
}

/*========================================================================*/

static void test_rotating_columns(void){
    const s_w95_point3 points[] = {{-1, -1, 0.8}, {1, 1, -0.5}};
    s_w95_object3 columns = {.data = {.kind = W95_3D_BARS, .points = points, .count = 2, .size = {0.15, 0.15, 0.15}, .baseline = -0.85}};
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    s_w95 *ctx = w95_create(NULL);
    assert(ctx && w95_scene3_fit(&scene, &columns, 1));
    view.axes[0].label = "X (m)";
    view.axes[1].label = "Y (m)";
    view.axes[2].label = "Z (m)";

    //<----- at zero azimuth the projected y and z directions coincide.
    w95_view3_orbit(&view, 0, 0.9);
    view.zoom = 1.13;
    s_w95_view3_frame face = test_axis_frame(ctx, &view, 607, 473);
    assert(face.count == 3 + face.ticks[0].count + face.ticks[1].count + face.ticks[2].count);

    w95_view3_reset(&view);
    s_w95_view3_frame home = test_axis_frame(ctx, &view, 607, 473);
    test_column_roll(ctx, view, 0.28, 1.0, 1.18);
    test_column_roll(ctx, view, -0.61, 0.9, 1.13);

    //<----- cross the face boundary in both directions. the corner can change
    //<----- while the outward normal should stay on the same side of the plot.
    for(int lens = 0; lens < 2; ++lens){
        view.perspective = lens != 0;
        view.zoom = 1;
        s_w95_view3_frame prior = {0};

        for(int k = 0; k <= 720; ++k){
            double angle = (180 - abs(360 - k)) * 3.141592653589793 / 180;
            w95_view3_orbit(&view, angle, 0.5);
            s_w95_view3_frame frame = test_axis_frame(ctx, &view, 607, 473);

            for(int i = 0; i < 3; ++i){
                s_w95_point n = frame.edges[i].normal, last = prior.edges[i].normal;
                assert(frame.edges[i].start >= 0);
                assert(!k || n.x * last.x + n.y * last.y > 0.5);
            }

            prior = frame;
        }
    }

    view.perspective = false;
    w95_view3_reset(&view);
    s_w95_view3_frame reset = test_axis_frame(ctx, &view, 607, 473);
    assert(reset.count == home.count);

    for(int i = 0; i < 3; ++i){
        assert(reset.edges[i].start == home.edges[i].start);
    }

    for(size_t i = 0; i < reset.count; ++i){
        assert(reset.used[i].x == home.used[i].x && reset.used[i].y == home.used[i].y);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static bool test_ink(const s_w95 *ctx, s_w95_color color){
    s_w95_draw_data draw = w95_draw_data(ctx);

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = &draw.vertices[i];

        if(W95_RGBA(v->r, v->g, v->b, v->a) == color){
            return true;
        }
    }

    return false;
}

/*========================================================================*/

static void test_axis_style(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_view3 view = w95_view3_default();
    s_w95_plot_style *style = w95_plot_style(ctx);
    style->antialias = false;
    view.grid_color = 0x116622ffu;
    view.minor_grid_color = 0xff2288ffu;
    view.box_color = 0x087bd6ffu;
    view.minor_ticks[0] = 2;
    view.minor_grid = 1;
    view.highlight_origin = true;
    view.grid_pattern = W95_PATTERN_DASH;
    view.planes = 4;
    test_axis_frame(ctx, &view, 700, 500);
    assert(test_ink(ctx, view.grid_color) && test_ink(ctx, 0xff228880u) && test_ink(ctx, view.box_color));
    assert(test_ink(ctx, w95_style(ctx)->accent));
    assert(w95_theme_apply(ctx, W95_THEME_DARK));
    view.hidden_box_edges = 0xfffu;
    view.hidden_major_ticks = 7;
    view.hidden_minor_ticks = 7;
    view.axes[0].flags = W95_AXIS_NO_GRID;
    test_axis_frame(ctx, &view, 700, 500);
    assert(test_ink(ctx, style->axis) && test_ink(ctx, w95_style(ctx)->accent));
    assert(!test_ink(ctx, 0xff228880u) && !test_ink(ctx, view.box_color));

    view.planes = 0;
    view.hidden_axis_lines = 7;

    for(int i = 0; i < 3; ++i){
        view.axes[i].label = NULL;
        view.axes[i].flags = W95_AXIS_NO_LABELS;
    }

    test_axis_frame(ctx, &view, 700, 500);
    assert(!w95_draw_data(ctx).vertex_count);
    view.hidden_minor_ticks = 0;
    test_axis_frame(ctx, &view, 700, 500);
    assert(w95_draw_data(ctx).vertex_count);
    view.hidden_axes = 7;
    view.hidden_box_edges = 0xffeu;
    test_axis_frame(ctx, &view, 700, 500);
    assert(test_ink(ctx, view.box_color) && !test_ink(ctx, style->axis));
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_axis_sources(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_view3 view = w95_view3_default();
    double positions[] = {0, 1};
    const char *names[] = {"Low", "High"};
    view.hidden_axes = 6;
    view.axes[0] = (s_w95_axis){.range = {0, 1}, .ticks = positions, .tick_labels = names, .tick_count = 2};
    s_w95_view3_frame frame = test_axis_frame(ctx, &view, 700, 500);
    assert(!frame.ticks[0].valid && frame.count == 2 && frame.used[0].w == w95_text_width(ctx, "Low"));
    names[0] = "Changed";
    positions[1] = 2;
    frame = test_axis_frame(ctx, &view, 700, 500);
    assert(frame.count == 1 && frame.used[0].w == w95_text_width(ctx, "Changed"));
    w95_destroy(ctx);
}

/*========================================================================*/

//<----- keep the same text and geometry while forcing a fresh calculation in the first run.
static void benchmark_labels(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_view3 view = w95_view3_default();
    s_w95_projection3 p;
    const int frames = 3000;

    for(int i = 0; i < 3; ++i){
        view.axes[i].flags = W95_AXIS_ENGINEERING;
        view.axes[i].precision = 3;
    }

    assert(w95_view3_prepare(&p, &view, (s_w95_rect){0, 0, 800, 600}));
    s_w95_view3_frame frame = test_axis_frame(ctx, &view, 800, 600);

    for(int reuse = 0; reuse < 2; ++reuse){
        clock_t start = clock();

        for(int j = 0; j < frames; ++j){
            if(!reuse){
                for(int i = 0; i < 3; ++i){
                    frame.ticks[i].valid = false;
                }
            }

            w95_begin_frame(ctx, 800, 600, NULL);
            w95_view3_axes(ctx, &p);
            w95_end_frame(ctx);
            assert(!w95_error(ctx));
        }

        double elapsed = (double)(clock() - start) / CLOCKS_PER_SEC;
        printf("XYZ labels %s, %d frames, %.3f us/frame, %llu bytes of tick storage\n",
            reuse ? "reused" : "regenerated", frames, 1e6 * elapsed / frames, (unsigned long long)(3 * sizeof(*frame.ticks)));
    }

    w95_destroy(ctx);
}
#endif

/*========================================================================*/

int main(int argc, char **argv){
    (void)argc;
    (void)argv;

#ifndef W95_NO_SCENE3
    test_scene_fit();
    test_label_layout();
    test_rotating_columns();
    test_axis_style();
    test_axis_sources();

    if(argc == 2 && !strcmp(argv[1], "--bench")){
        benchmark_labels();
    }
#endif

    return 0;
}
