#ifndef W95_DIAGNOSTICS
#define W95_DIAGNOSTICS
#endif
#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <float.h>

#ifndef W95_NO_SCENE3
enum{
    SIDE = 127,
    MID = SIDE / 2,
    PIXELS = SIDE * SIDE
};

static uint8_t rgba[4 * PIXELS];
static double depth[PIXELS];
static uint32_t ids[PIXELS];
static s_w95_raster3 raster = {SIDE, SIDE, rgba, depth, ids};
static const s_w95_point3 plane[] = {{-1, -1, 0}, {1, -1, 0}, {0, 1, 0}};

/*========================================================================*/

//<----- compare the bounded scan against every pixel center, including thin
//<----- triangles, horizontal edges, reversed winding and a nearer occluder.
static void edge_scanlines(void){
    const s_w95_point3 triangles[][3] = {
        {{-40, 6.5, 1}, {140, 6.5, 1}, {72.5, 99.5, -1}},
        {{18.5, -40, 2}, {18.5, 210, 0}, {103.5, 80.5, 1}},
        {{-90, -90, 1}, {200, 200, 1}, {18, 18.001, 1}},
        {{-1e8, -1e8, 1}, {1e8, 1e8, 0}, {1e8, 1e8 + 120, 0}},
        {{-400, -220, -1}, {690, -42, -1}, {42, 760, -1}},
        {{-140, 91.5, 0}, {168, 91.5, 0}, {88, -24, 0}}
    };

    for(size_t i = 0; i < sizeof(triangles) / sizeof(triangles[0]); ++i){
        for(int flip = 0; flip < 2; ++flip){
            s_w95_point3 a = triangles[i][0], b = triangles[i][1 + flip], c = triangles[i][2 - flip];
            double ux = b.x - a.x, uy = b.y - a.y, vx = c.x - a.x, vy = c.y - a.y;
            double area = ux * vy - uy * vx;
            assert(w95_raster3_clear(&raster, 0));

            for(int j = 0; j < PIXELS; ++j){
                depth[j] = 0;
            }

            w95_raster3_triangle(&raster, a, b, c, W95_COLOR_RED, 7);

            for(int j = 0; j < PIXELS; ++j){
                double dx = j % SIDE + 0.5 - a.x, dy = j / SIDE + 0.5 - a.y;
                double u = (dx * vy - dy * vx) / area, v = (dy * ux - dx * uy) / area;
                double w = 1 - u - v, z = w * a.z + u * b.z + v * c.z;
                bool hit = u >= -1e-12 && v >= -1e-12 && w >= -1e-12 && z >= 0;
                assert(ids[j] == (hit ? 7u : 0u));
                assert(depth[j] == (hit ? z : 0));
            }
        }
    }

    s_w95_point3 a = {-DBL_MAX, -DBL_MAX, 1};
    s_w95_point3 b = {DBL_MAX, -DBL_MAX, 1};
    s_w95_point3 c = {0, DBL_MAX, 1};
    assert(w95_raster3_clear(&raster, 0));
    w95_raster3_triangle(&raster, a, b, c, W95_COLOR_GREEN, 8u);

    for(int j = 0; j < PIXELS; ++j){
        assert(ids[j] == 8u);
    }

    a.z = 2;
    b.y = DBL_MAX;
    b.z = 2;
    w95_raster3_line(&raster, a, b, W95_COLOR_RED, 9u);

    for(int j = 0; j < PIXELS; ++j){
        assert(ids[j] == (j % SIDE == j / SIDE ? 9u : 8u));
    }

    assert(w95_raster3_clear(&raster, 0));
    c.x = DBL_MAX;
    c.y = -DBL_MAX;
    w95_raster3_triangle(&raster, a, b, c, W95_COLOR_GREEN, 10u);

    for(int j = 0; j < PIXELS; ++j){
        assert(ids[j] == (j % SIDE >= j / SIDE ? 10u : 0u));
    }
}

/*========================================================================*/

//<----- explicit vertex colors exercise interpolation even when all colors match.
//<----- the second light places the face exactly on a shading rounding boundary.
static void edge_flat_light(s_w95 *ctx){
    const s_w95_color colors[] = {0xdad7a2ffu, 0xdad7a2ffu, 0xdad7a2ffu};
    const s_w95_point3 lights[] = {{0.35, -0.52, 0.9}, {1, sqrt(2), 1}};
    s_w95_view3 view = w95_view3_default();
    s_w95_plane3 cut = {{1, 0, 0}, 0.15};
    s_w95_scene3 scene = {.view = &view, .planes = &cut, .plane_count = 1};
    s_w95_object3 object = {.data = {.kind = W95_3D_TRIANGLES, .points = plane, .count = 3, .color = colors[0]}};
    static uint8_t expected[sizeof(rgba)];
    view.zoom = 3.5;

    for(int lens = 0; lens < 2; ++lens){
        view.perspective = lens != 0;

        for(size_t i = 0; i < sizeof(lights) / sizeof(lights[0]); ++i){
            object.light = lights[i];
            object.series.opacity = i ? 0.55f : 1.0f;
            object.data.colors = colors;
            assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
            assert(w95_raster3_pick(&raster, MID, MID));
            memcpy(expected, rgba, sizeof(expected));
            object.data.colors = NULL;
            assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
            assert(!memcmp(expected, rgba, sizeof(expected)));
        }
    }
}

/*========================================================================*/

static void edge_interpolation(s_w95 *ctx){
    const s_w95_point3 slope[] = {{-1, -1, -1}, {1, -1, 1}, {0, 1, 0}};
    const double values[] = {0, 1, 0.5};
    s_w95_color_scale scale = {.range = {0, 1}, .map = w95_colormap(W95_MAP_GRAYSCALE)};
    s_w95_object3 object = {
        .series = {.scale = &scale}, .scalar = w95_values(values, 3),
        .data = {.kind = W95_3D_TRIANGLES, .points = slope, .count = 3}, .cull = true
    };
    s_w95_plane3 planes[] = {{{0, 1, 0}, 0.6}, {{1, -1, 0}, 0.8}};
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view, .clip_box = true, .planes = planes, .plane_count = 2};
    w95_view3_preset(&view, W95_VIEW3_XY);
    view.near_clip = view.distance - 0.25;
    view.far_clip = view.distance + 0.25;

    for(int mode = 0; mode < 2; ++mode){
        view.perspective = mode != 0;
        assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
        s_w95_projection3 p;
        assert(w95_view3_prepare(&p, &view, (s_w95_rect){0, 0, SIDE, SIDE}));
        size_t samples = 0;
        double low = 1.0, high = -1.0;

        for(int i = 0; i < PIXELS; ++i){
            if(!ids[i]){
                continue;
            }

            s_w95_hit3 hit;
            s_w95_point3 pixel;
            assert(w95_scene3_pick(&scene, &object, 1, &raster, i % SIDE, i / SIDE, &hit));
            assert(w95_view3_project(&p, hit.point, &pixel));
            assert(fabs(pixel.x - (i % SIDE + 0.5)) < 1e-10 && fabs(pixel.y - (i / SIDE + 0.5)) < 1e-10);
            assert(fabs(hit.point.z - hit.point.x) < 1e-10);
            assert(hit.point.y >= -0.6000001 && hit.point.x - hit.point.y >= -0.8000001);
            assert(fabs(hit.scalar - 0.5 * (1.0 + hit.point.x)) < 1e-10);
            assert(fabs(rgba[4 * i] - 255.0 * hit.scalar) <= 1);
            low = fmin(low, hit.point.z);
            high = fmax(high, hit.point.z);
            ++samples;
        }

        assert(samples > 300);
        assert(low > -0.434 && low < -0.37 && high < 0.434 && high > 0.37);
    }
}

/*========================================================================*/

static void edge_texture(s_w95 *ctx){
    const s_w95_point3 square[] = {{-1, -1, -1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, -1}};
    const uint8_t tiles[] = {200, 20, 40, 255, 40, 70, 90, 255, 55, 80, 120, 255, 4, 90, 200, 255};
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    s_w95_object3 object = {
        .data = {.kind = W95_3D_IMAGE, .points = square, .count = 4},
        .width = 2, .height = 2, .rgba = tiles
    };
    w95_view3_preset(&view, W95_VIEW3_TOP);
    view.perspective = true;
    view.far_clip = view.distance + 0.3;
    view.near_clip = view.distance - 0.4;
    assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
    unsigned seen = 0;

    for(int i = 0; i < PIXELS; ++i){
        if(!ids[i]){
            continue;
        }

        s_w95_hit3 hit;
        assert(w95_scene3_pick(&scene, &object, 1, &raster, i % SIDE, i / SIDE, &hit));
        assert(fabs(hit.point.z - hit.point.x) < 1e-10);

        if(fabs(hit.point.x) > 1e-10 && fabs(hit.point.y) > 1e-10){
            int index = (hit.point.x > 0) + 2 * (hit.point.y > 0);
            assert(!memcmp(&tiles[4 * index], &rgba[4 * i], 4));
            seen |= 1u << index;
        }
    }

    assert(seen == 15u);
}

/*========================================================================*/

static void edge_opacity(s_w95 *ctx){
    const s_w95_point3 front[] = {{-1, -1, 0.1}, {1, -1, 0.1}, {0, 1, 0.1}};
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    s_w95_object3 layers[] = {
        {.series = {.opacity = 0.5f}, .data = {.kind = W95_3D_TRIANGLES, .points = front, .count = 3, .color = W95_COLOR_RED}},
        {.data = {.kind = W95_3D_TRIANGLES, .points = plane, .count = 3, .color = W95_COLOR_BLUE}}
    };
    w95_view3_preset(&view, W95_VIEW3_XY);

    for(size_t reverse = 0; reverse < 2; ++reverse){
        assert(w95_scene3_render(ctx, &scene, layers, 2, &raster, 0));
        size_t total = 0, red = 0;

        for(int i = 0; i < PIXELS; ++i){
            if(!ids[i]){
                continue;
            }

            s_w95_hit3 hit;
            assert(w95_scene3_pick(&scene, layers, 2, &raster, i % SIDE, i / SIDE, &hit));
            bool near = hit.object == reverse;
            assert(fabs(hit.point.z - (near ? 0.1 : 0)) < 1e-10);
            assert(near == (rgba[4 * i] > rgba[4 * i + 2]));
            red += near;
            ++total;
        }

        assert(total > 1000 && 100 * red > 45 * total && 100 * red < 55 * total);
        s_w95_object3 swap = layers[0];
        layers[0] = layers[1];
        layers[1] = swap;
    }

    layers[0].series.flags = W95_SERIES_HIDDEN;
    assert(w95_scene3_render(ctx, &scene, layers, 2, &raster, 0));
    assert(w95_raster3_pick(&raster, MID, MID) == 2);
}

/*========================================================================*/

static void edge_boundaries(s_w95 *ctx){
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    s_w95_object3 object = {.data = {.kind = W95_3D_TRIANGLES, .points = plane, .count = 3}};
    w95_view3_preset(&view, W95_VIEW3_XY);

    //<----- every covered sample on an inclusive clipping plane must be pickable.
    for(int mode = 0; mode < 4; ++mode){
        view.perspective = (mode & 2) != 0;
        view.near_clip = (mode & 1) ? 0.1 : view.distance;
        view.far_clip = (mode & 1) ? view.distance : 10.0;
        assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
        assert(w95_raster3_pick(&raster, MID, MID));

        for(int i = 0; i < PIXELS; ++i){
            if(ids[i]){
                s_w95_hit3 hit;
                assert(w95_scene3_pick(&scene, &object, 1, &raster, i % SIDE, i / SIDE, &hit));
                assert(fabs(hit.point.z) < 1e-10);
            }
        }
    }
}

/*========================================================================*/

static void edge_implicit_scalar(s_w95 *ctx){
    const s_w95_point3 nonlinear[] = {{-1, -1, 1}, {1, -1, 100}, {0, 1, 10}};
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    s_w95_color_scale scale = {.range = {0, 100}, .map = w95_colormap(W95_MAP_GRAYSCALE)};
    s_w95_object3 object = {.series = {.scale = &scale}, .data = {.kind = W95_3D_TRIANGLES, .points = nonlinear, .count = 3}};
    s_w95_hit3 hit;
    w95_view3_preset(&view, W95_VIEW3_XY);
    view.axes[2].scale = W95_SCALE_LOG;
    view.axes[2].range = (s_w95_range){1, 100};
    assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
    assert(w95_scene3_pick(&scene, &object, 1, &raster, MID, MID, &hit));

    //<----- the projected coordinate is logarithmic. the mapped attribute interpolates raw z.
    assert(fabs(hit.point.z - 10.0) < 1e-10);
    assert(fabs(hit.scalar - 30.25) < 1e-10);
    assert(fabs(rgba[4 * (PIXELS / 2)] - hit.scalar * 2.55) < 1);
}

/*========================================================================*/

//<----- an enclosing plane forces general clipping without changing the triangles.
//<----- compare the entire raster, including the depth ties on a shared edge.
static void edge_zoom(s_w95 *ctx){
    const s_w95_point3 points[] = {{-1, -1, -1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, -1}, {3, 0, 0}, {4, 0, 0}, {3, 1, 0}};
    const uint32_t indices[] = {0, 1, 2, 0, 2, 3, 4, 5, 6};
    s_w95_color_scale scale = {.range = {-0.75, 0.75}, .map = w95_colormap(W95_MAP_TURBO), .reversed = true};
    s_w95_object3 object = {
        .series = {.scale = &scale, .thickness = 5, .pattern = W95_PATTERN_DASH, .opacity = 0.55f},
        .data = {.kind = W95_3D_SURFACE, .points = points, .count = 7, .indices = indices, .triangles = 3},
        .edges = W95_COLOR_RED, .light = {0.35, -0.52, 0.9}
    };
    s_w95_plane3 bound = {{1, 0, 0}, 2};
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view, .planes = &bound};
    static uint8_t expected[sizeof(rgba)];
    static uint32_t expected_ids[PIXELS];
    static double expected_depth[PIXELS];
    w95_view3_preset(&view, W95_VIEW3_TOP);

    for(int mode = 0; mode < 8; ++mode){
        view.zoom = mode & 1 ? 100000 : 3;
        view.perspective = (mode & 2) != 0;
        view.near_clip = mode & 4 ? view.distance - 0.1 : 0.01;
        view.far_clip = mode & 4 ? view.distance + 0.1 : 10;
        scene.plane_count = 1;
        assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
        memcpy(expected, rgba, sizeof(expected));
        memcpy(expected_ids, ids, sizeof(expected_ids));
        memcpy(expected_depth, depth, sizeof(expected_depth));
        scene.plane_count = 0;
        w95_begin_frame(ctx, 640, 480, NULL);
        assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
        w95_end_frame(ctx);
        assert(!memcmp(expected, rgba, sizeof(expected)));
        assert(!memcmp(expected_ids, ids, sizeof(expected_ids)));
        assert(!memcmp(expected_depth, depth, sizeof(expected_depth)));
        s_w95_frame_stats stats = w95_frame_stats(ctx);
        assert(stats.scene_faces == 3 && stats.scene_rejected == 1 && stats.scene_triangles >= 2);
    }

    //<----- the centerline is outside the viewport but the wide stroke reaches the first column.
    s_w95_projection3 p;
    view = w95_view3_default();
    w95_view3_preset(&view, W95_VIEW3_TOP);
    assert(w95_view3_prepare(&p, &view, (s_w95_rect){0, 0, SIDE, SIDE}));
    s_w95_point3 origin;
    assert(w95_view3_project(&p, (s_w95_point3){0}, &origin));
    view.pan.x = -(origin.x + 1) / SIDE;
    const s_w95_point3 edge[] = {{0, -1, 0}, {0, 1, 0}, {-1, 0, 0}};
    object.data = (s_w95_spatial_layer){.kind = W95_3D_TRIANGLES, .points = edge, .count = 3};
    object.series = (s_w95_series){.thickness = 5};
    object.wire = true;
    assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
    assert(w95_raster3_pick(&raster, 0, MID) == 1u);

    //<----- a wide line can span more pixels than double precision can address.
    const s_w95_point3 diagonal[] = {{-1e160, 1e160, 0}, {1e160, -1e160, 0}};
    view.pan.x = 0;
    object.data = (s_w95_spatial_layer){.kind = W95_3D_LINE, .points = diagonal, .count = 2, .color = W95_COLOR_RED};
    object.wire = false;
    assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));

    for(int i = 0; i < SIDE; ++i){
        assert(w95_raster3_pick(&raster, i, i) == 1u);
    }

    object.series.pattern = W95_PATTERN_DASH;
    assert(w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
    int hits = 0;

    for(int i = 0; i < SIDE; ++i){
        hits += w95_raster3_pick(&raster, i, i) == 1u;
    }

    assert(hits > SIDE / 2 && hits < SIDE);
}

/*========================================================================*/

static void edge_diagnostics(s_w95 *ctx){
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view, .revision = 1u};
    s_w95_object3 object = {.series = {.label = "Face"}, .data = {.kind = W95_3D_TRIANGLES, .points = plane, .count = 3}};

    for(int frame = 0; frame < 2; ++frame){
        w95_begin_frame(ctx, 640, 480, NULL);
        assert(w95_plot_begin(ctx, "Reused scene", W95_PLOT_NO_INPUT));
        assert(w95_plot_scene3(ctx, &scene, &object, 1));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        s_w95_frame_stats stats = w95_frame_stats(ctx);
        assert(stats.scene_hits == (size_t)frame && stats.scene_faces == (size_t)(1 - frame));
    }

    bool open = true;

    for(int i = 0; i < 128; ++i){
        w95_begin_frame(ctx, 640, 480, NULL);
        w95_diagnostics_window(ctx, &open, (s_w95_rect){0, 0, 400, 360}, 10 + i % 3, 3, 1);
        w95_end_frame(ctx);
        s_w95_frame_stats stats = w95_frame_stats(ctx);
        s_w95_draw_data draw = w95_draw_data(ctx);
        assert(!w95_error(ctx) && stats.commands && stats.commands == draw.command_count);
        assert(!stats.scene_faces && stats.triangles == draw.index_count / 3);
        assert(stats.interactions >= stats.visible_interactions && stats.visible_interactions);
        assert(stats.bytes == w95_memory_used(ctx));

        if(i > 120){
            assert(!stats.allocations);
        }
    }

    open = false;
    w95_begin_frame(ctx, 640, 480, NULL);
    w95_diagnostics_window(ctx, &open, (s_w95_rect){0}, 0, 0, 0);
    w95_end_frame(ctx);
    assert(!w95_frame_stats(ctx).commands);
}

/*========================================================================*/

static void edge_invalid(s_w95 *ctx){
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    s_w95_object3 object = {.data = {.kind = W95_3D_TRIANGLES, .points = plane, .count = 3}};
    s_w95_raster3 broken = raster;
    broken.depth = NULL;
    assert(!w95_scene3_render(ctx, &scene, &object, 1, &broken, 0));
    assert(!w95_scene3_render(ctx, &scene, &object, SIZE_MAX, &raster, 0));
    scene.plane_count = 7;
    scene.planes = (s_w95_plane3[]){{{0, 0, 0}, 0}};
    assert(!w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
    scene.plane_count = 1;
    assert(!w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
    scene.plane_count = 0;
    object.data = (s_w95_spatial_layer){.kind = W95_3D_SURFACE, .points = plane, .count = 3, .rows = SIZE_MAX, .cols = 2};
    assert(!w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
    object.data = (s_w95_spatial_layer){.kind = W95_3D_SCATTER, .count = 3};
    const double xyz[] = {0, 0.5, 1};
    object.x = object.y = object.z = w95_values(xyz, 3);
    object.x.capacity = 1;
    assert(!w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
    object.x = object.y;
    object.scalar = w95_values(NULL, 3);
    assert(!w95_scene3_render(ctx, &scene, &object, 1, &raster, 0));
}

typedef struct{
    int calls;
    int fail;
    int live;
} s_edge_heap;

/*========================================================================*/

static void *edge_alloc(void *user, size_t bytes){
    s_edge_heap *heap = user;

    if(++heap->calls == heap->fail){
        return NULL;
    }

    void *block = malloc(bytes);
    heap->live += block != NULL;

    return block;
}

/*========================================================================*/

static void edge_free(void *user, void *block){
    s_edge_heap *heap = user;
    assert(block && heap->live > 0);
    --heap->live;
    free(block);
}

/*========================================================================*/

static void edge_allocations(void){
    for(int fault = 1; fault <= 72; ++fault){
        s_edge_heap heap = {.fail = fault};
        s_w95_allocator allocator = {&heap, edge_alloc, edge_free};
        s_w95 *ctx = w95_create(&allocator);

        if(ctx){
            s_w95_view3 view = w95_view3_default();
            s_w95_scene3 scene = {.view = &view};
            s_w95_object3 object = {.series = {.label = "Triangle"}, .data = {.kind = W95_3D_TRIANGLES, .points = plane, .count = 3}};

            for(int frame = 0; frame < 4; ++frame){
                int before = heap.calls;
                w95_begin_frame(ctx, 200, 140, NULL);
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});

                if(w95_plot_begin(ctx, "Fault recovery", 0)){
                    bool submitted = w95_plot_scene3(ctx, &scene, &object, 1);
                    assert(submitted || !frame);
                    w95_plot_end(ctx);
                }else{
                    assert(!frame);
                }

                w95_end_frame(ctx);
                assert(!frame || !w95_error(ctx));
                heap.fail = 0;

                if(frame == 3){
                    assert(before == heap.calls);
                }
            }

            w95_destroy(ctx);
        }

        assert(heap.live == 0);
    }
}
#endif

/*========================================================================*/

int main(void){
#ifndef W95_NO_SCENE3
    edge_allocations();
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    edge_scanlines();
    edge_flat_light(ctx);
    edge_interpolation(ctx);
    edge_texture(ctx);
    edge_opacity(ctx);
    edge_boundaries(ctx);
    edge_implicit_scalar(ctx);
    edge_zoom(ctx);
    edge_diagnostics(ctx);
    edge_invalid(ctx);
    w95_destroy(ctx);
#endif

    return 0;
}
