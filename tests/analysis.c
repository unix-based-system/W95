#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

/*========================================================================*/

static void test_control_limits(void){
    double raw[] = {7, 9, 2, 4, 3, 5, 6, 8};
    double x[8], r[8];
    s_w95_values samples = {.data = raw, .count = 8, .offset = 2};
    s_w95_spc chart;
    s_w95_spc_config config = {.kind = W95_SPC_XBAR_R, .subgroup = 2, .baseline = 3};

    assert(w95_spc(samples, config, x, r, 4, &chart));
    assert(chart.count == 4 && chart.baseline.count == 6);
    assert(chart.spread.center == 2 && chart.spread.limits.min == 0);
    assert(fabs(chart.location.center - 14.0 / 3) < 1e-12 && x[3] == 8);
    assert(fabs(chart.within - 2 / 1.128) < 1e-12);
    assert(!w95_spc(samples, config, x, r, 3, &chart));
    config.kind = W95_SPC_XBAR_S;
    config.baseline = 0;
    assert(w95_spc(samples, config, x, r, 4, &chart));
    assert(fabs(chart.within - sqrt(acos(-1))) < 1e-10);
    assert(fabs(chart.spread.center - sqrt(2)) < 1e-12);
    config.subgroup = 3;
    assert(!w95_spc(samples, config, x, r, 4, &chart));
    assert(w95_spc(samples, (s_w95_spc_config){0}, x, r, 8, &chart));
    assert(isnan(r[0]) && r[1] == 2 && r[2] == 1);
    assert(fabs(chart.spread.center - 11.0 / 7) < 1e-10);

    double counts[] = {1, 0, 3, 4};
    samples = w95_values(counts, 4);
    config = (s_w95_spc_config){.kind = W95_SPC_P, .subgroup = 10};

    assert(w95_spc(samples, config, x, NULL, 4, &chart));
    assert(chart.location.center == .2 && x[3] == .4);
    assert(fabs(chart.location.limits.max - (.2 + 3 * sqrt(.016))) < 1e-12);
    config.kind = W95_SPC_NP;
    assert(w95_spc(samples, config, x, NULL, 4, &chart));
    assert(chart.location.center == 2 && x[3] == 4);
    assert(fabs(chart.location.limits.max - (2 + 3 * sqrt(1.6))) < 1e-12);
    config.kind = W95_SPC_U;
    assert(w95_spc(samples, config, x, NULL, 4, &chart));
    assert(fabs(chart.location.limits.max - (.2 + 3 * sqrt(.02))) < 1e-12);
    config = (s_w95_spc_config){.kind = W95_SPC_C};
    assert(w95_spc(samples, config, x, NULL, 4, &chart));
    assert(fabs(chart.location.limits.max - (2 + 3 * sqrt(2))) < 1e-12);
    counts[0] = 2.5;
    assert(!w95_spc(samples, config, x, NULL, 4, &chart));
    counts[0] = NAN;
    assert(!w95_spc(samples, config, x, NULL, 4, &chart));
    counts[0] = 5;
    config = (s_w95_spc_config){.kind = W95_SPC_P, .subgroup = 4};
    assert(!w95_spc(samples, config, x, NULL, 4, &chart));

    uint8_t signals[8];
    double values[] = {0, 1, 2, 4, NAN, 2, 2, -1};
    s_w95_control_limits manual = {0, {-3, 3}};

    assert(w95_spc_signals(w95_values(values, 8), manual, 3, 3, signals, 8));
    assert(signals[2] == W95_SPC_TREND && signals[3] == (W95_SPC_TREND | W95_SPC_RUN | W95_SPC_OUTSIDE));
    assert(!signals[4] && !signals[6] && !signals[7]);

    double series[50], means[25], ranges[25];
    s_w95_range spec = {-3, 3};
    s_w95_capability cap;

    for(int i = 0; i < 50; ++i){
        series[i] = i % 2 ? 1 : -1;
    }

    assert(!w95_spc_capability(&chart, spec, true, &cap));
    config = (s_w95_spc_config){.kind = W95_SPC_XBAR_R, .subgroup = 2};
    assert(w95_spc(w95_values(series, 50), config, means, ranges, 25, &chart));
    assert(!w95_spc_capability(&chart, spec, false, &cap));
    assert(w95_spc_capability(&chart, spec, true, &cap));
    assert(fabs(cap.cp - .564) < 1e-12 && cap.cp == cap.cpk && cap.pp == cap.ppk);
    assert(fabs(cap.pp - sqrt(.98)) < 1e-12);
}

/*========================================================================*/

static void test_statistics(void){
    double a[] = {1, 2, 3, 4, 5};
    double b[] = {11, 9, 7, 5, 3};
    double x[5], y[5];
    s_w95_regression fit;
    s_w95_range ci;

    assert(w95_regression(w95_xy(a, b, 5), &fit));
    assert(fit.slope == -2 && fit.intercept == 13 && fabs(fit.correlation + 1) < 1e-12);
    assert(w95_mean_interval(w95_summarize(w95_values(a, 5)), 2, &ci));
    assert(fabs(ci.max - 3 - sqrt(2)) < 1e-12 && fabs(ci.min - 3 + sqrt(2)) < 1e-12);
    assert(w95_quantile(a, 4, .5) == 2.5 && isnan(w95_quantile(a, 5, 1.1)));
    assert(w95_qq(a, 5, NULL, 0, x, y, 5));
    assert(fabs(x[0] + 1.28155156554) < 1e-9 && fabs(x[2]) < 1e-12 && y[4] == 5);
    assert(w95_qq(a, 5, a, 5, x, y, 5));
    assert(x[0] == y[0] && x[4] == y[4]);
    assert(!w95_qq(b, 5, a, 5, x, y, 5));
}

/*========================================================================*/

static void test_history(void){
    double data[8], row[2];
    s_w95_history_buffer h = {.data = data, .rows = 4, .channels = 2};
    s_w95 *ctx = w95_create(NULL);

    assert(ctx);

    for(int i = 0; i < 7; ++i){
        row[0] = i;
        row[1] = -i;
        assert(w95_history_append(&h, row, 2));
    }

    h.paused = true;
    assert(!w95_history_append(&h, row, 2));
    assert(h.count == 4 && h.first == 3);
    assert(w95_value_at(w95_history_view(&h, 0), 0) == 3);
    assert(w95_value_at(w95_history_view(&h, 1), 3) == -6);
    w95_begin_frame(ctx, 600, 400, NULL);
    assert(w95_plot_begin(ctx, "Stream", W95_PLOT_NO_LEGEND));
    assert(w95_plot_waterfall(ctx, (s_w95_series){.label = "Waterfall"}, &h, (s_w95_point){0, 0}, (s_w95_point){1, 1}, (s_w95_range){-6, 6}));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(w95_plot_metrics(ctx).visible == 8 && !w95_error(ctx));
    w95_destroy(ctx);
}

/*========================================================================*/

static void bench_history(void){
    static double storage[2048 * 256];
    double row[256] = {0};
    s_w95_history_buffer h = {.data = storage, .channels = 256, .rows = 2048};
    clock_t start = clock();

    for(int i = 0; i < 200000; ++i){
        row[0] = i;
        assert(w95_history_append(&h, row, 256));
    }

    double elapsed = (double)(clock() - start) / CLOCKS_PER_SEC;
    printf("200000 history appends (256 channels, 2048 rows) %.3f ms CPU, oldest %.0f\n", elapsed * 1000, w95_value_at(w95_history_view(&h, 0), 0));
    assert(w95_value_at(w95_history_view(&h, 0), 0) == 197952);
}

/*========================================================================*/

static bool write_mesh(void *user, const char *text, size_t bytes){
    size_t *written = user;

    assert(text && bytes);
    *written += bytes;

    return true;
}

/*========================================================================*/

static void test_volume(void){
    uint16_t data[] = {0, 0, 0, 0, 65535, 65535, 65535, 65535};
    s_w95_volume v = {.samples = {.data = data, .count = 8, .type = W95_U16}, .nx = 2, .ny = 2, .nz = 2, .spacing = {2, 2, 2}, .origin = {-1, -1, -1}, .revision = 1};
    s_w95_isosurface iso = {0};

    assert(w95_volume_sample(&v, (s_w95_point3){0}, false) == 32767.5);
    assert(w95_volume_sample(&v, (s_w95_point3){0, .8, .1}, true) == 65535);
    assert(isnan(w95_volume_sample(&v, (s_w95_point3){-1.1, 0, 0}, true)));
    assert(w95_isosurface(&iso, &v, 32767.5) && !iso.reused && iso.data.count == 24);
    assert(w95_isosurface(&iso, &v, 32767.5) && iso.reused);

    for(size_t i = 0; i < iso.data.count; ++i){
        assert(fabs(iso.data.points[i].z) < 1e-12 && fabs(iso.normals[i].z + 1) < 1e-12);
    }

    size_t bytes = 0;
    s_w95_object3 object = {.data = iso.data, .normals = iso.normals};

    assert(w95_geometry_export(&object, W95_GEOMETRY_OBJ, write_mesh, &bytes) && bytes);
    assert(w95_isosurface(&iso, &v, 49151.25) && !iso.reused);
    assert(fabs(iso.data.points[0].z - .5) < 1e-12);
    v.spacing.z = 4;
    assert(w95_isosurface(&iso, &v, 49151.25) && !iso.reused);
    assert(fabs(iso.data.points[0].z - 2) < 1e-12);
    v.spacing.z = 2;
    v.revision = 0;
    assert(w95_isosurface(&iso, &v, 49151.25) && !iso.reused);
    assert(w95_isosurface(&iso, &v, 49151.25) && !iso.reused);
    assert(w95_isosurface(&iso, &v, 65536) && !iso.data.count);
    w95_isosurface_free(&iso);
    w95_isosurface_free(&iso);

    s_w95_view3 camera = w95_view3_default();
    s_w95_scene3 scene = {.view = &camera, .revision = 1};
    s_w95_color palette[] = {0x000000ff, 0xffffffff};
    s_w95_volume_layer layer = {.volume = v, .scale = {.range = {0, 65535}, .map = {.colors = palette, .count = 2}}};
    uint8_t rgba[4 * 121];
    double depth[121];
    uint32_t ids[121];
    s_w95_raster3 raster = {11, 11, rgba, depth, ids};

    w95_view3_preset(&camera, W95_VIEW3_TOP);
    assert(w95_volume_render(&scene, &layer, &raster));
    assert(ids[60] == 1 && rgba[240] == 255 && !ids[0]);
    layer.mode = W95_VOLUME_SLICE;
    layer.slice.normal.z = 1;
    assert(w95_volume_render(&scene, &layer, &raster));
    assert(rgba[240] >= 127 && rgba[240] <= 128);
    camera.perspective = true;
    layer.slice.normal.x = .5;
    assert(w95_volume_render(&scene, &layer, &raster));
    assert(rgba[240] >= 127 && rgba[240] <= 128);

    s_w95_plane3 plane = {{0, 0, 1}, -.5};
    scene.planes = &plane;
    scene.plane_count = 1;
    assert(w95_volume_render(&scene, &layer, &raster) && !ids[60]);
    scene.plane_count = 0;
    layer.mode = W95_VOLUME_COMPOSITE;
    palette[0] = palette[1] = 0x12345680;
    assert(w95_volume_render(&scene, &layer, &raster));
    assert(ids[60] && rgba[240] == 0x12 && rgba[243] == 128);
    layer.step = .1;
    assert(w95_volume_render(&scene, &layer, &raster) && rgba[243] == 128);
    layer.volume.nx = SIZE_MAX;
    assert(!w95_volume_render(&scene, &layer, &raster));
    layer.volume.nx = 2;
    layer.volume.revision = 1;
    layer.mode = W95_VOLUME_SLICE;
    layer.slice.normal.x = 0;

    s_w95 *ctx = w95_create(NULL);
    s_w95_model3 model = {.scene = scene, .axes = true};
    s_w95_input input = {0};

    assert(ctx);

    for(int i = 0; i < 7; ++i){
        if(i == 2){
            palette[0] = 0x010101ff;
        }else if(i == 3){
            layer.slice.offset = .25;
        }else if(i == 5){
            layer.volume.revision = 0;
        }

        w95_begin_frame(ctx, 200, 200, &input);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 111, .policy = W95_SIZE_FIXED}, .y = {.preferred = 111, .policy = W95_SIZE_FIXED}});
        assert(w95_volume_viewer(ctx, "Volume", &model, &layer));
        assert(model.scene.cache_hit == (i == 1 || i == 4));
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(i == 1){
            assert(model.scene.hovered.valid && fabs(model.scene.hovered.scalar - 32767.5) < 1e-6);
        }

        input.mx = model.scene.area.x + model.scene.area.w / 2;
        input.my = model.scene.area.y + model.scene.area.h / 2;
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void test_registration(void){
    uint16_t a[] = {1000, 1001, 2000, 2001, 3000, 3001};
    uint16_t b[] = {999, 1000, 0, 2001};
    s_w95_scientific_image fixed = {.source = {.data = a, .width = 2, .height = 3, .format = W95_SAMPLE_U16}};
    s_w95_scientific_image moving = {.source = {.data = b, .width = 2, .height = 2, .format = W95_SAMPLE_U16}};
    s_w95_scientific_image out;
    s_w95_image_alignment alignment = {0};
    double pixels[6];
    s_w95_roi_stats stats;

    assert(!w95_image_compatible(&fixed, &moving));
    assert(!w95_image_register(&fixed, &moving, alignment, W95_IMAGE_SINGLE, pixels, 5, &out));
    assert(w95_image_register(&fixed, &moving, alignment, W95_IMAGE_RELATIVE, pixels, 6, &out));
    assert(w95_image_compatible(&out, &fixed));
    assert(fabs(pixels[0] - 1.0 / 999) < 1e-12 && pixels[1] == .001 && isnan(pixels[2]) && pixels[3] == 0 && isnan(pixels[5]));
    assert(w95_roi_statistics(&out, NULL, NULL, &stats) && stats.valid == 3 && stats.pixels == 6);
    alignment.translation.x = .5;
    assert(w95_image_register(&fixed, &moving, alignment, W95_IMAGE_SINGLE, pixels, 6, &out));
    assert(pixels[1] == 999.5);
    alignment.nearest = true;
    assert(w95_image_register(&fixed, &moving, alignment, W95_IMAGE_SINGLE, pixels, 6, &out));
    assert(pixels[1] == 1000);

    s_w95_point source[] = {{0, 0}, {1, 0}, {2, 1}};
    s_w95_point target[] = {{1, 1}, {1, 3}, {-1, 5}};

    assert(w95_image_alignment_fit(target, source, 3, &alignment));
    assert(fabs(alignment.radians - acos(-1) / 2) < 1e-12 && fabs(alignment.scale - 2) < 1e-12);
    assert(fabs(alignment.translation.x - 1) < 1e-12 && fabs(alignment.translation.y - 1) < 1e-12);
    source[1] = source[0];
    assert(!w95_image_alignment_fit(target, source, 2, &alignment));

    s_w95_image_viewer viewer = {.comparison = W95_IMAGE_RELATIVE, .reference = &out};

    assert(w95_image_render(&viewer, &fixed, 60, 60));
    w95_image_viewer_free(&viewer);
}

/*========================================================================*/

static void test_measurement(void){
    s_w95_point polygon[] = {{0, 0}, {3, 0}, {3, 4}};
    s_w95_shape shapes[] = {
        {.kind = W95_SHAPE_AREA, .points = polygon, .count = 3},
        {.kind = W95_SHAPE_PERIMETER, .points = polygon, .count = 3},
        {.kind = W95_SHAPE_DIAMETER, .b = {3, 4}},
        {.kind = W95_SHAPE_RADIUS, .b = {3, 4}}
    };
    s_w95_canvas canvas = w95_canvas_default();
    s_w95_measure3 m = {.kind = W95_MEASURE3_THICKNESS, .a = {1, 2, 3}, .b = {5, 6, 8}, .c = {5, 6, 9}};
    size_t written = 0;

    canvas.units = "mm";
    canvas.units_per_world = 2;
    assert(w95_shape_measure(&shapes[0], 2) == 24);
    assert(w95_shape_measure(&shapes[1], 2) == 24);
    assert(w95_shape_measure(&shapes[2], 2) == 20);
    assert(w95_shape_measure(&shapes[3], 2) == 10);
    assert(w95_canvas_measure_csv(&canvas, shapes, 4, write_mesh, &written) && written);
    assert(w95_measure3_value(&m) == 5);
    assert(w95_measure3_csv(&m, 1, write_mesh, &written));
    m.c = m.b;
    assert(isnan(w95_measure3_value(&m)));
    m.kind = W95_MEASURE3_X;
    assert(w95_measure3_value(&m) == 4);
    m.kind = W95_MEASURE3_DIAMETER;
    assert(fabs(w95_measure3_value(&m) - 2 * sqrt(57)) < 1e-12);
}

/*========================================================================*/

static bool test_velocity(void *user, s_w95_point3 p, double time, s_w95_point3 *v){
    *v = (s_w95_point3){-p.y, p.x, user ? 0 : time};

    return p.z < 1;
}

/*========================================================================*/

static bool test_contour_output(void *user, s_w95_range band, const s_w95_point *points, size_t count){
    int *visits = user;

    if(!visits){
        return false;
    }

    ++*visits;

    if(count == 2){
        assert(band.min == .5 && band.max == .5);
        assert(points[0].x == .5 && points[1].x == .5);
    }else{
        assert(count >= 3 && count <= 6 && band.min == 0 && band.max == 1);
    }

    return true;
}

/*========================================================================*/

static void test_contour_label(double value, char *text, size_t size, void *user){
    int *visits = user;
    ++*visits;
    snprintf(text, size, "%.1f", value);
}

/*========================================================================*/

static void test_flow_and_contours(void){
    s_w95_point3 points[200];
    double speed[200];
    s_w95_flow flow = {.velocity = test_velocity, .step = .01};
    s_w95_point3 seed = {1, 0, 0};
    size_t n = w95_flow_trace(flow, seed, points, speed, 200);

    assert(n > 101 && n < 200);
    assert(fabs(points[100].x - cos(1)) < 1e-8 && fabs(points[100].y - sin(1)) < 1e-8);
    assert(fabs(points[100].z - .5) < 1e-12 && fabs(speed[100] - sqrt(2)) < 1e-8);
    flow.streamline = true;
    flow.step = -.02;
    flow.user = &flow;
    assert(w95_flow_trace(flow, (s_w95_point3){2, 0, 0}, points, speed, 200) == 200);
    assert(fabs(points[100].x - 2 * cos(1)) < 1e-8 && fabs(points[100].y + 2 * sin(1)) < 1e-8);
    assert(fabs(speed[100] - 2) < 1e-8);
    assert(!w95_flow_trace(flow, (s_w95_point3){0}, points, speed, 200));

    double nodes[] = {0, 1, 0, 1};
    double levels[] = {.5, 0, 1};
    double y[] = {0, 0, 1, 1};
    uint32_t triangle[] = {0, 1, 2};
    s_w95_contours c = {.grid = {.rows = 2, .cols = 2}, .nodes = w95_values(nodes, 4), .levels = w95_values(levels, 1)};
    int visits = 0;

    assert(w95_contour_geometry(c, test_contour_output, &visits) && visits == 2);
    assert(!w95_contour_geometry(c, test_contour_output, NULL));
    c.grid = (s_w95_field_grid){0};
    c.mesh = (s_w95_tri_mesh){w95_xy(nodes, y, 4), triangle, 1};
    assert(w95_contour_geometry(c, test_contour_output, &visits) && visits == 3);
    c.filled = true;
    c.levels = w95_values(levels + 1, 2);
    assert(w95_contour_geometry(c, test_contour_output, &visits) && visits == 4);
    nodes[0] = NAN;
    assert(w95_contour_geometry(c, test_contour_output, &visits) && visits == 4);
    nodes[0] = 0;
    c.filled = false;
    c.levels = w95_values(levels, 1);
    visits = 0;

    s_w95 *ctx = w95_create(NULL);
    s_w95_color_scale scale = {.range = {0, 1}, .map = w95_colormap(W95_MAP_INFERNO)};

    assert(ctx);
    w95_begin_frame(ctx, 600, 400, NULL);
    assert(w95_plot_begin(ctx, "Contours", W95_PLOT_NO_LEGEND));
    assert(w95_plot_contour_ex(ctx, (s_w95_series){.label = "Contour"}, c, (s_w95_value_labels){.format = test_contour_label, .user = &visits}));
    assert(w95_plot_quiver_ex(ctx, (s_w95_series){.label = "Flow", .scale = &scale}, c.mesh.vertices, c.nodes, w95_values(y, 4), .05, 2, true));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(visits == 1 && !w95_error(ctx));
    w95_destroy(ctx);
}

typedef struct{
    int updates;
    int releases;
    bool reject;
    s_w95_rect dirty[16];
    uint8_t bytes[32];
} s_test_waterfall;

/*========================================================================*/

static bool test_waterfall_upload(void *user, s_w95_texture *texture, int width, int height, const uint8_t *rgba, s_w95_rect dirty){
    s_test_waterfall *log = user;

    assert(width == 2 && height == 4);

    if(!rgba){
        ++log->releases;
        return true;
    }

    assert(log->updates < 16 && dirty.x == 0 && dirty.w == 2 && dirty.y >= 0 && dirty.y + dirty.h <= 4);
    log->dirty[log->updates++] = dirty;
    *texture = W95_FONT_TEXTURE + 1;

    if(log->reject){
        return false;
    }

    memcpy(log->bytes + 8 * dirty.y, rgba + 8 * dirty.y, 8 * dirty.h);

    return true;
}

/*========================================================================*/

static void test_waterfall_frame(s_w95 *ctx, s_w95_history_buffer *history, const s_w95_color_scale *scale){
    w95_begin_frame(ctx, 600, 400, NULL);
    assert(w95_plot_begin(ctx, "Streamed texture", W95_PLOT_NO_LEGEND));
    assert(w95_plot_waterfall(ctx, (s_w95_series){.label = "Waterfall", .scale = scale}, history, (s_w95_point){0, 0}, (s_w95_point){1, 1}, scale->range));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_waterfall(void){
    double data[8] = {0};
    s_w95_history_buffer h = {.data = data, .rows = 4, .channels = 2, .surface = 777, .revision = 1};
    s_w95_color palette[] = {0x000000ff, 0xffffffff};
    s_w95_color_scale scale = {.range = {0, 1}, .map = {.colors = palette, .count = 2}};
    s_test_waterfall log = {0};
    s_w95 *ctx = w95_create(NULL);

    assert(ctx);
    w95_surface_renderer(ctx, test_waterfall_upload, &log);
    assert(w95_history_append(&h, (double[]){0, 1}, 2));
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 1 && log.dirty[0].h == 4 && log.bytes[4] == 255);
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 1);
    assert(w95_history_append(&h, (double[]){1, 0}, 2));
    assert(w95_history_append(&h, (double[]){1, 1}, 2));
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 2 && log.dirty[1].y == 1 && log.dirty[1].h == 2 && log.bytes[8] == 255);
    assert(w95_history_append(&h, (double[]){1, 0}, 2));
    assert(w95_history_append(&h, (double[]){1, 0}, 2));
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 4 && log.dirty[2].y == 3 && log.dirty[3].y == 0 && log.bytes[0] == 255 && !log.bytes[4]);
    s_w95_draw_data draw = w95_draw_data(ctx);
    size_t pieces = 0;

    for(size_t i = 0; i < draw.command_count; ++i){
        const s_w95_command *cmd = draw.commands + i;

        if(cmd->texture == W95_FONT_TEXTURE + 1){
            assert(!cmd->linear);

            for(size_t j = 0; j < cmd->count; j += 6){
                const s_w95_vertex *vertices = draw.vertices + draw.indices[cmd->first + j];
                assert(fabs(vertices[0].v - (pieces ? 0 : .25)) < .02);
                assert(fabs(vertices[2].v - (pieces ? .25 : 1)) < .02);
                ++pieces;
            }
        }
    }

    assert(pieces == 2);
    palette[1] = 0xff0000ff;
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 5 && log.dirty[4].h == 4 && !log.bytes[1]);
    log.reject = true;
    assert(w95_history_append(&h, (double[]){1, 0}, 2));
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 6 && log.dirty[5].h == 1);
    log.reject = false;
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 7 && log.dirty[6].h == 4);
    h.revision = 0;
    test_waterfall_frame(ctx, &h, &scale);
    data[0] = 0;
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 9 && log.dirty[8].h == 4 && log.bytes[0] == 0);
    assert(w95_surface_drop(ctx, h.surface) && log.releases == 1);
    test_waterfall_frame(ctx, &h, &scale);
    assert(log.updates == 10 && log.dirty[9].h == 4);
    w95_destroy(ctx);
    assert(log.releases == 2);
}

typedef struct{
    size_t bytes;
    size_t allocations;
    size_t outstanding;
    size_t fail;
    uint8_t rgba[256 * 128 * 4];
} s_waterfall_bench;

/*========================================================================*/

static void *bench_allocate(void *user, size_t bytes){
    s_waterfall_bench *bench = user;
    ++bench->allocations;

    if(bench->fail == bench->allocations){
        return NULL;
    }

    void *p = malloc(bytes);

    if(p){
        ++bench->outstanding;
    }

    return p;
}

/*========================================================================*/

static void bench_release(void *user, void *p){
    s_waterfall_bench *bench = user;

    if(p){
        --bench->outstanding;
        free(p);
    }
}

/*========================================================================*/

static void test_isosurface_storage(void){
    enum{
        SIDE = 6,
        COUNT = SIDE * SIDE * SIDE
    };

    static s_waterfall_bench pool;
    float samples[COUNT];
    s_w95_volume volume = {.samples = {.data = samples, .count = COUNT, .type = W95_F32}, .nx = SIDE, .ny = SIDE, .nz = SIDE,
        .origin = {-.5, -.5, -.5}, .spacing = {1, 2, 3}, .revision = 1};

    for(size_t i = 0; i < COUNT; ++i){
        samples[i] = (float)sin(i * 12.764);
    }

    for(size_t fail = 1; fail <= 12; ++fail){
        pool.fail = fail;
        pool.allocations = 0;
        s_w95_isosurface surface = {.allocator = {&pool, bench_allocate, bench_release}};

        if(!w95_isosurface(&surface, &volume, .25)){
            assert(w95_isosurface(&surface, &volume, .25));
        }

        size_t allocations = pool.allocations;
        assert(w95_isosurface(&surface, &volume, .25) && surface.reused);
        assert(pool.allocations == allocations && surface.data.count && surface.data.count % 3 == 0);

        for(size_t i = 0; i < surface.data.count; ++i){
            s_w95_point3 p = surface.data.points[i];
            s_w95_point3 normal = surface.normals[i];
            assert(p.x >= -.5 && p.x <= 4.5 && p.y >= -.5 && p.y <= 9.5 && p.z >= -.5 && p.z <= 14.5);
            assert(fabs(hypot(hypot(normal.x, normal.y), normal.z) - 1) < 1e-10);
        }

        w95_isosurface_free(&surface);
        assert(!pool.outstanding);
    }
}

/*========================================================================*/

static bool bench_transfer(void *user, s_w95_texture *texture, int width, int height, const uint8_t *rgba, s_w95_rect dirty){
    s_waterfall_bench *bench = user;

    if(rgba){
        assert(width == 256 && height == 128 && dirty.w == width);
        size_t bytes = (size_t)dirty.h * width * 4;
        size_t offset = (size_t)dirty.y * width * 4;
        bench->bytes += bytes;
        memcpy(bench->rgba + offset, rgba + offset, bytes);
        *texture = W95_FONT_TEXTURE + 1;
    }

    return true;
}

/*========================================================================*/

static void bench_waterfall(void){
    static s_waterfall_bench bench;
    static uint8_t reference[sizeof(bench.rgba)];
    static double data[256 * 128];
    double row[256];
    s_w95_color_scale scale = {.range = {0, 255}, .map = w95_colormap(W95_MAP_TURBO)};
    s_w95_allocator a = {&bench, bench_allocate, bench_release};

    for(int cached = 0; cached < 2; ++cached){
        s_w95_history_buffer h = {.data = data, .rows = 128, .channels = 256, .surface = 777, .revision = (uint64_t)cached};
        s_w95 *ctx = w95_create(&a);

        assert(ctx);

        for(int i = 0; i < 256; ++i){
            row[i] = i;
        }

        for(int i = 0; i < 128; ++i){
            assert(w95_history_append(&h, row, 256));
        }

        w95_surface_renderer(ctx, bench_transfer, &bench);

        for(int i = 0; i < 4; ++i){
            assert(w95_history_append(&h, row, 256));
            test_waterfall_frame(ctx, &h, &scale);
        }

        bench.bytes = 0;
        bench.allocations = 0;
        clock_t start = clock();

        for(int i = 0; i < 512; ++i){
            row[0] = i % 256;
            assert(w95_history_append(&h, row, 256));
            test_waterfall_frame(ctx, &h, &scale);
        }

        double elapsed = (double)(clock() - start) / CLOCKS_PER_SEC;
        printf("512 waterfall frames (%s) %.3f ms CPU, %zu bytes copied, %zu warm allocations\n", cached ? "incremental" : "full", elapsed * 1000, bench.bytes, bench.allocations);
        assert(!bench.allocations && bench.bytes == (size_t)512 * 256 * 4 * (cached ? 1 : 128));

        if(cached){
            assert(!memcmp(reference, bench.rgba, sizeof(reference)));
        }else{
            memcpy(reference, bench.rgba, sizeof(reference));
        }

        w95_destroy(ctx);
        assert(!bench.outstanding);
    }
}

/*========================================================================*/

int main(int argc, char **argv){
    test_control_limits();
    test_statistics();
    test_history();
    test_volume();
    test_isosurface_storage();
    test_registration();
    test_measurement();
    test_flow_and_contours();
    test_waterfall();

    if(argc == 2 && !strcmp(argv[1], "--bench")){
        bench_history();
        bench_waterfall();
    }

    puts("analysis tests passed");

    return 0;
}
