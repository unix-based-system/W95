#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>

typedef struct{
    int live;
    size_t calls;
    bool reject;
} s_memory;

typedef struct{
    s_w95_scene3 scene;
    s_w95_object3 object;
    s_w95_view3 view;
    s_w95_input input;
    const char *plot;
    s_w95_id id;
    int width;
    int height;
    int visibility;
    int uploads;
    s_w95_color center;
} s_case;

/*========================================================================*/

static void *tracked_alloc(void *user, size_t bytes){
    s_memory *memory = user;
    ++memory->calls;

    if(memory->reject && bytes > 100000u){
        return NULL;
    }

    void *result = malloc(bytes);

    if(result){
        ++memory->live;
    }

    return result;
}

/*========================================================================*/

static void tracked_free(void *user, void *ptr){
    s_memory *memory = user;
    assert(ptr && memory->live > 0);
    --memory->live;
    free(ptr);
}

/*========================================================================*/

static s_w95_texture upload(void *user, const s_w95_raster3 *r){
    s_case *test = user;
    const uint8_t *p = r->rgba + 4 * ((size_t)(r->height / 2) * r->width + r->width / 2);
    test->center = W95_RGBA(p[0], p[1], p[2], p[3]);
    ++test->uploads;

    return 2u;
}

/*========================================================================*/

static void prepare(s_case *test, const s_w95_point3 *data, size_t count){
    *test = (s_case){.width = 320, .height = 240, .plot = "View", .view = w95_view3_default()};
    w95_view3_preset(&test->view, W95_VIEW3_TOP);
    test->scene = (s_w95_scene3){.view = &test->view, .upload = upload, .user = test, .revision = 1};
    test->object = (s_w95_object3){.series = {.label = "Cloud"}, .data = {.kind = W95_3D_SCATTER, .points = data, .count = count}};
}

/*========================================================================*/

static bool frame(s_w95 *ctx, s_case *test, bool expected_hit){
    int before = test->uploads;
    w95_begin_frame(ctx, test->width, test->height, &test->input);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
    assert(w95_plot_begin(ctx, test->plot, 0));
    test->id = w95_plot_id(ctx);
    assert(test->id && !w95_scene3_drop_cache(ctx, test->id));
    assert(w95_plot_scene3(ctx, &test->scene, &test->object, 1));

    if(test->visibility){
        assert(w95_plot_set_visible(ctx, "Cloud", test->visibility > 0));
        test->visibility = 0;
    }

    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(test->scene.cache_hit == expected_hit);

    if(w95_error(ctx)){
        return false;
    }

    assert(test->uploads == before + 1);

    if(expected_hit){
        assert(!w95_plot_metrics(ctx).processed);
    }

    return true;
}

/*========================================================================*/

static double identity(double v, void *user){
    (void)user;

    return v;
}

/*========================================================================*/

static void check_cache(void){
    s_memory memory = {0};
    s_w95_allocator allocator = {&memory, tracked_alloc, tracked_free};
    s_w95 *ctx = w95_create(&allocator);
    s_w95_point3 *source = calloc(1, sizeof(*source));
    s_case test;
    assert(ctx && source);
    prepare(&test, source, 1);
    assert(frame(ctx, &test, false));
    assert(test.center == w95_plot_palette(ctx, 0) && w95_plot_metrics(ctx).processed == 1);
    free(source);

    //<----- identical observations can move between frames. picking must read this frame's source.
    s_w95_point3 p = {0};
    test.object.data.points = &p;
    s_w95_rect area = test.scene.area;
    test.input.mx = area.x + area.w / 2;
    test.input.my = area.y + area.h / 2;
    assert(frame(ctx, &test, true));
    assert(test.scene.hovered.valid && w95_plot_metrics(ctx).visible == 1);
    size_t calls = memory.calls;
    assert(frame(ctx, &test, true));
    assert(memory.calls == calls);

    //<----- annotations are regenerated over the retained scene texture.
    size_t labeled = w95_draw_data(ctx).vertex_count;
    test.view.axes[0].flags |= W95_AXIS_NO_LABELS;
    assert(frame(ctx, &test, true));
    assert(w95_draw_data(ctx).vertex_count < labeled);
    test.view.axes[0].flags &= ~W95_AXIS_NO_LABELS;
    test.view.axes[0].precision = 2;
    test.view.axes[0].flags |= W95_AXIS_DECIMAL;
    test.view.minor_ticks[0] = 2;
    test.view.minor_grid = 1u;
    assert(frame(ctx, &test, true));
    s_w95_draw_data draw = w95_draw_data(ctx);
    bool foreground = false;

    for(size_t i = 1; i + 1 < draw.command_count; ++i){
        if(draw.commands[i].texture == 2u){
            assert(draw.commands[i - 1].texture == W95_FONT_TEXTURE);
            assert(draw.commands[i + 1].texture == W95_FONT_TEXTURE);
            foreground = true;
        }
    }

    assert(foreground && draw.vertex_count > labeled);
    test.view.axes[0].flags &= ~W95_AXIS_DECIMAL;
    test.view.axes[0].precision = 0;
    test.view.minor_grid = 0;
    test.view.minor_ticks[0] = 0;
    p.x = .55;
    ++test.scene.revision;
    assert(frame(ctx, &test, false));
    assert(!test.center && !test.scene.hovered.valid);
    p.x = 0;
    ++test.scene.revision;
    assert(frame(ctx, &test, false));
    assert(test.center && test.scene.hovered.valid);
    test.input.mx = area.x + area.w - 10;
    test.input.my = area.y + 10;
    assert(frame(ctx, &test, false));
    assert(w95_plot_legend_hovered(ctx, "Cloud"));
    assert(frame(ctx, &test, true));
    test.input = (s_w95_input){0};
    assert(frame(ctx, &test, false));
    test.visibility = -1;
    assert(frame(ctx, &test, false));
    assert(!test.center);
    assert(frame(ctx, &test, true));
    test.visibility = 1;
    assert(frame(ctx, &test, false));
    assert(test.center);

    test.view.perspective = true;
    assert(frame(ctx, &test, false));
    test.view.pan.x = .1;
    assert(frame(ctx, &test, false));
    test.view.pan.x = 0;
    test.view.axes[1].flags |= W95_AXIS_INVERT;
    assert(frame(ctx, &test, false));
    test.view.zoom *= 1.5;
    assert(frame(ctx, &test, false));
    w95_view3_preset(&test.view, W95_VIEW3_RIGHT);
    assert(frame(ctx, &test, false));
    test.view.near_clip = test.view.distance + .1;
    assert(frame(ctx, &test, false) && !test.center);
    test.view.near_clip = .01;
    assert(frame(ctx, &test, false) && test.center);
    s_w95_plane3 cut = {{1, 0, 0}, -.25};
    test.scene.planes = &cut;
    test.scene.plane_count = 1;
    assert(frame(ctx, &test, false) && !test.center);
    cut.offset = .25;
    assert(frame(ctx, &test, false) && test.center);
    test.scene.clip_box = true;
    assert(frame(ctx, &test, false));
    test.object.series.marker_size = 7;
    assert(frame(ctx, &test, false));
    assert(w95_theme_apply(ctx, W95_THEME_DARK));
    assert(frame(ctx, &test, false) && test.center == w95_plot_palette(ctx, 0));
    s_w95_color colors[] = {W95_COLOR_GREEN, W95_COLOR_RED};
    s_w95_color_scale scale = {.range = {0, 1}, .map = {colors, 2, false}};
    test.object.series.scale = &scale;
    assert(frame(ctx, &test, false) && test.center == colors[0]);
    assert(frame(ctx, &test, true));
    colors[0] = W95_COLOR_ORANGE;
    assert(frame(ctx, &test, false) && test.center == colors[0]);
    scale.reversed = true;
    assert(frame(ctx, &test, false) && test.center == colors[1]);
    scale.range.min = -1;
    assert(frame(ctx, &test, false) && test.center == w95_color_value(&scale, 0));
    test.scene.hide_axes = true;
    assert(frame(ctx, &test, true));

    const s_w95_id first = test.id;
    test.plot = "Other";
    assert(frame(ctx, &test, false));
    const s_w95_id second = test.id;
    const size_t both = w95_memory_used(ctx);

    assert(!w95_plot_id(NULL) && !w95_plot_id(ctx));
    assert(first != second && !w95_scene3_drop_cache(NULL, first));
    assert(!w95_scene3_drop_cache(ctx, 0));
    assert(w95_scene3_drop_cache(ctx, second));
    assert(w95_memory_used(ctx) < both && !w95_scene3_drop_cache(ctx, second));
    test.plot = "View";
    assert(frame(ctx, &test, true) && test.id == first);
    test.plot = "Other";
    assert(frame(ctx, &test, false) && test.id == second);
    test.plot = "View";
    assert(frame(ctx, &test, true));
    test.width += 30;
    assert(frame(ctx, &test, false));
    test.width -= 30;
    assert(frame(ctx, &test, false));
    assert(frame(ctx, &test, true));

    memory.reject = true;
    test.width *= 4;
    assert(!frame(ctx, &test, false));
    memory.reject = false;
    assert(frame(ctx, &test, false));
    assert(frame(ctx, &test, true));
    test.scene.revision = 0;
    assert(frame(ctx, &test, false));
    assert(frame(ctx, &test, false));
    test.scene.revision = 1;
    assert(frame(ctx, &test, false));
    assert(frame(ctx, &test, true));
    size_t retained = w95_memory_used(ctx);
    test.view.axes[0].scale = W95_SCALE_CUSTOM;
    test.view.axes[0].forward = identity;
    test.view.axes[0].inverse = identity;
    assert(frame(ctx, &test, false));
    assert(w95_memory_used(ctx) < retained);
    assert(frame(ctx, &test, false));
    w95_destroy(ctx);
    assert(!memory.live);
}

/*========================================================================*/

static void check_zoomed_boxes(void){
    const s_w95_point3 points[] = {{0, 0, 0.3}, {0, 0, -0.3}};
    s_w95 *ctx = w95_create(NULL);
    s_case test;
    assert(ctx);
    prepare(&test, points, 2);
    test.object.data.size = (s_w95_point3){0.4, 0.4, 0.4};
    test.object.data.baseline = -0.7;
    test.object.light = (s_w95_point3){0.35, -0.52, 0.9};

    for(int bars = 0; bars < 2; ++bars){
        test.object.data.kind = bars ? W95_3D_BARS : W95_3D_VOXELS;
        test.object.cull = true;
        test.view.zoom = 1;
        assert(frame(ctx, &test, false));
        s_w95_rect area = test.scene.area;
        test.input.mx = area.x + area.w / 2;
        test.input.my = area.y + area.h / 2;
        assert(frame(ctx, &test, true));
        s_w95_color front = test.center;
        assert(front && test.scene.hovered.valid && test.scene.hovered.element == 0);

        test.input.wheel_y = 10;
        assert(frame(ctx, &test, false));
        assert(test.view.zoom > 3 && test.center == front);
        test.input.wheel_y = 0;
        assert(frame(ctx, &test, true));
        assert(test.center == front && test.scene.hovered.valid && test.scene.hovered.element == 0);

        test.object.cull = false;
        assert(frame(ctx, &test, false));
        assert(test.center == front);
        test.object.light.z = -0.9;
        assert(frame(ctx, &test, false));
        assert(test.center && test.center != front);
        assert(frame(ctx, &test, true));
        test.object.light.z = 0.9;
    }

    w95_destroy(ctx);
}

/*========================================================================*/

//<----- match the gallery shell. force a redraw on every timed iteration to
//<----- isolate the cost of zoom from texture upload and stationary cache hits.
static void benchmark_voxels(void){
    enum{
        WIDTH = 800,
        HEIGHT = 480,
        PIXELS = WIDTH * HEIGHT,
        FRAMES = 6
    };

    s_w95_point3 points[9 * 9 * 9];
    size_t count = 0;

    for(int z = -4; z <= 4; ++z){
        for(int y = -4; y <= 4; ++y){
            for(int x = -4; x <= 4; ++x){
                int radius = x * x + y * y + z * z;

                if(radius >= 10 && radius <= 17 && (x <= 0 || y >= 0)){
                    points[count++] = (s_w95_point3){0.2 * x, 0.2 * y, 0.2 * z};
                }
            }
        }
    }

    s_w95 *ctx = w95_create(NULL);
    assert(ctx && count == 150);
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    s_w95_color_scale scale = {.range = {-0.8, 0.8}, .map = w95_plot_style(ctx)->colormap};
    s_w95_object3 object = {
        .series = {.scale = &scale}, .light = {0.35, -0.52, 0.9},
        .data = {.kind = W95_3D_VOXELS, .points = points, .count = count, .size = {0.19, 0.19, 0.19}}
    };
    s_w95_raster3 raster = {WIDTH, HEIGHT, malloc(4 * PIXELS), malloc(sizeof(double) * PIXELS), malloc(sizeof(uint32_t) * PIXELS)};
    assert(raster.rgba && raster.depth && raster.ids && w95_scene3_fit(&scene, &object, 1));
    double fit = view.zoom;

    for(int cull = 0; cull <= 1; ++cull){
        object.cull = cull != 0;

        for(int zoom = 1; zoom <= 8; zoom *= 2){
            view.zoom = fit * zoom;
            assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
            clock_t start = clock();

            for(int i = 0; i < FRAMES; ++i){
                assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
            }

            double ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC / FRAMES;
            printf("voxels, %dx zoom, cull %d, %.3f ms/frame, %dx%d raster\n", zoom, cull, ms, WIDTH, HEIGHT);
        }
    }

    free(raster.ids);
    free(raster.depth);
    free(raster.rgba);
    w95_destroy(ctx);
}

/*========================================================================*/

static void benchmark(void){
    const size_t count = 100000;
    s_w95_point3 *points = malloc(count * sizeof(*points));
    assert(points);

    for(size_t i = 0; i < count; ++i){
        double t = (double)i / count;
        points[i] = (s_w95_point3){sin(1000 * t), cos(700 * t), t - .5};
    }

    for(int cached = 0; cached < 2; ++cached){
        s_memory memory = {0};
        s_w95_allocator allocator = {&memory, tracked_alloc, tracked_free};
        s_w95 *ctx = w95_create(&allocator);
        s_case test;
        prepare(&test, points, count);
        test.width = 800;
        test.height = 600;
        test.object.series.marker_size = 2;
        test.scene.revision = cached;
        assert(frame(ctx, &test, false));
        assert(frame(ctx, &test, cached));

        const int frames = cached ? 1000 : 10;
        size_t calls = memory.calls;
        clock_t start = clock();

        for(int i = 0; i < frames; ++i){
            assert(frame(ctx, &test, cached));
        }

        double ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC / frames;
        printf("cache %d, %.5f ms/frame, %llu ctx bytes, %llu allocations, %dx%d raster\n",
               cached, ms, (unsigned long long)w95_memory_used(ctx), (unsigned long long)(memory.calls - calls), test.scene.area.w, test.scene.area.h);
        w95_destroy(ctx);
        assert(!memory.live);
    }

    free(points);
}

/*========================================================================*/

int main(int argc, char **argv){
    check_cache();
    check_zoomed_boxes();

    if(argc == 2 && !strcmp(argv[1], "--bench")){
        benchmark();
        benchmark_voxels();
    }

    puts("Scene raster caching, invalidation, picking and allocation recovery passed.");

    return 0;
}
