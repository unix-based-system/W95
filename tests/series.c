#include "../w95.h"
#include <assert.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <string.h>

/*========================================================================*/

static double series_value(const void *opaque, size_t index){
    const unsigned *values = opaque;

    return values[index];
}

/*========================================================================*/

static void test_views(void){
    struct{
        uint8_t raw[5];
    } records[3] = {0};

    for(int i = 0; i < 3; ++i){
        int16_t v = (int16_t)(i * 10 - 10);
        memcpy(records[i].raw + 1, &v, sizeof(v));
    }

    s_w95_values packed = {.data = records[0].raw + 1, .count = 3, .stride = sizeof(records[0]), .offset = 2, .type = W95_I16};
    assert(w95_value_at(packed, 0) == 10);
    assert(w95_value_at(packed, 1) == -10);
    assert(w95_value_at(packed, 2) == 0);
    assert(isnan(w95_value_at(packed, 3)));
    packed.count = 2;
    packed.capacity = 3;
    assert(w95_value_at(packed, 0) == 10 && w95_value_at(packed, 1) == -10 && isnan(w95_value_at(packed, 2)));
    const unsigned values[] = {4, 6, 14};
    s_w95_values callback = {.data = values, .count = 3, .offset = 1, .get = series_value};
    assert(w95_value_at(callback, 0) == 6 && w95_value_at(callback, 2) == 4);
    s_w95_xy xy = {.y = callback, .x_start = 7.25, .x_step = 0.5};
    s_w95_point point = w95_xy_at(xy, 2);
    assert(point.x == 8.25 && point.y == 4);

    double samples[] = {-1, 0, NAN, 1, INFINITY};
    s_w95_summary summary = w95_summarize(w95_values(samples, 5));
    assert(summary.count == 3 && summary.min == -1 && summary.max == 1 && summary.mean == 0 && summary.deviation == 1);
    assert(isnan(w95_summarize((s_w95_values){0}).mean));
    s_w95_range r = {-1, 1};
    assert(w95_hist_bin(-1, r, 4) == 0 && w95_hist_bin(1, r, 4) == 3 && w95_hist_bin(0, r, 4) == 2);
    assert(w95_hist_bin(2, r, 4) == -1 && w95_hist_bin(NAN, r, 4) == -1);
    assert(w95_hist_bin(0, (s_w95_range){-DBL_MAX, DBL_MAX}, 6) == 3);
}

/*========================================================================*/

static size_t series_vertex_count(s_w95_draw_data draw, double *highest){
    size_t count = 0;
    *highest = DBL_MAX;

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = draw.vertices + i;

        if(v->r == 123 && v->g == 45 && v->b == 67){
            *highest = fmin(*highest, v->y);
            ++count;
        }
    }

    return count;
}

/*========================================================================*/

static size_t series_frame(s_w95 *ctx, s_w95_xy xy, unsigned flags, s_w95_range xr, double *highest, s_w95_plot_metrics *metrics){
    w95_begin_frame(ctx, 640, 320, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 600, .policy = W95_SIZE_FIXED}, .y = {.preferred = 300, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Envelope", W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT));
    w95_plot_axis(ctx, false, 0, (s_w95_axis){.range = xr, .flags = W95_AXIS_MANUAL});
    w95_plot_axis(ctx, true, 0, (s_w95_axis){.range = {-1, 11}, .flags = W95_AXIS_MANUAL});
    s_w95_series series = {.label = "Samples", .color = W95_RGBA(123, 45, 67, 255)};
    assert(w95_plot_series(ctx, W95_LINE, series, xy, (s_w95_plot_options){.flags = flags}));
    w95_plot_end(ctx);
    *metrics = w95_plot_metrics(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return series_vertex_count(w95_draw_data(ctx), highest);
}

/*========================================================================*/

static void series_axes(s_w95 *ctx, const char *label, s_w95_range x, s_w95_range y, e_w95_scale scale){
    w95_begin_frame(ctx, 640, 320, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 600, .policy = W95_SIZE_FIXED}, .y = {.preferred = 300, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, label, W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT));
    w95_plot_axis(ctx, false, 0, (s_w95_axis){.range = x, .flags = W95_AXIS_MANUAL});
    w95_plot_axis(ctx, true, 0, (s_w95_axis){.range = y, .scale = scale, .flags = W95_AXIS_MANUAL});
}

/*========================================================================*/

static void series_quad(s_w95 *ctx, s_w95_color color, s_w95_point a, s_w95_point b){
    s_w95_draw_data draw = w95_draw_data(ctx);
    double x1, y1, x2, y2;
    assert(w95_plot_pixels(ctx, a, &x1, &y1) && w95_plot_pixels(ctx, b, &x2, &y2));

    for(size_t i = 0; i + 3 < draw.vertex_count; ++i){
        const s_w95_vertex *v = &draw.vertices[i];

        if(v->r != (color >> 24) || v->g != ((color >> 16) & 255) || v->b != ((color >> 8) & 255)){
            continue;
        }

        if(fabs(v[0].x - fmin(x1, x2)) <= 1 && fabs(v[0].y - fmin(y1, y2)) <= 1 && fabs(v[2].x - fmax(x1, x2)) <= 1 && fabs(v[2].y - fmax(y1, y2)) <= 1){
            return;
        }
    }

    assert(!"expected a filled rectangle at the requested data coordinates");
}

/*========================================================================*/

static void test_hist_geometry(s_w95 *ctx){
    double samples[] = {-5, 0, .5, 2, 2, 3.5, 8, NAN};
    const s_w95_color fill = W95_RGBA(21, 50, 130, 255);
    s_w95_series s = {.label = "Distribution", .color = W95_RGBA(33, 48, 26, 255), .fill = fill};

    const struct{
        unsigned flags;
        double first;
        double second;
    } modes[] = {
        {W95_HIST_DENSITY, .2, .3},
        {W95_HIST_DENSITY | W95_HIST_CUMULATIVE, .4, 1},
        {W95_HIST_DENSITY | W95_HIST_CUMULATIVE | W95_HIST_INCLUDE_OUTLIERS, 3.0 / 7, 6.0 / 7},
        {W95_HIST_DENSITY | W95_HIST_HORIZONTAL, .2, .3}
    };

    for(size_t i = 0; i < sizeof(modes) / sizeof(modes[0]); ++i){
        bool horizontal = (modes[i].flags & W95_HIST_HORIZONTAL) != 0;
        s_w95_range x = {-.1, 4.1}, y = {-.1, 1.1};
        series_axes(ctx, "Histogram geometry", horizontal ? y : x, horizontal ? x : y, W95_SCALE_LINEAR);
        assert(w95_plot_histogram(ctx, s, w95_values(samples, 8), 2, (s_w95_range){0, 4}, modes[i].flags));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && w95_plot_metrics(ctx).visible == 2);

        if(horizontal){
            series_quad(ctx, fill, (s_w95_point){0, 0}, (s_w95_point){modes[i].first, 2});
            series_quad(ctx, fill, (s_w95_point){0, 2}, (s_w95_point){modes[i].second, 4});
        }else{
            series_quad(ctx, fill, (s_w95_point){0, 0}, (s_w95_point){2, modes[i].first});
            series_quad(ctx, fill, (s_w95_point){2, 0}, (s_w95_point){4, modes[i].second});
        }
    }
}

/*========================================================================*/

static void test_stacked_visibility(s_w95 *ctx){
    double heights[3][2] = {{3, -4}, {7, -8}, {2, -1}};
    s_w95_xy groups[] = {w95_xy(NULL, heights[0], 2), w95_xy(NULL, heights[1], 2), w95_xy(NULL, heights[2], 2)};
    const s_w95_color fill = W95_RGBA(21, 50, 130, 255);
    s_w95_series series[] = {{.label = "Lower"}, {.label = "Hidden", .flags = W95_SERIES_HIDDEN}, {.label = "Upper", .fill = fill}};

    series_axes(ctx, "Stacked", (s_w95_range){-1, 2}, (s_w95_range){-14, 14}, W95_SCALE_LINEAR);
    assert(w95_plot_bar_groups(ctx, series, groups, 3, .8, true, false));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(w95_plot_metrics(ctx).visible == 4);
    series_quad(ctx, fill, (s_w95_point){-.4, 3}, (s_w95_point){.4, 5});
    series_quad(ctx, fill, (s_w95_point){.6, -4}, (s_w95_point){1.4, -5});
}

/*========================================================================*/

static void series_sample_ink(void *user, size_t i, s_w95_series *s){
    const s_w95_color *colors = user;
    s->color = colors[i];
}

/*========================================================================*/

static void test_item_options(s_w95 *ctx){
    double values[] = {1, 0, 2, -1, 3};
    s_w95_series s = {.label = "Breaks", .color = W95_RGBA(123, 45, 67, 255)};
    series_axes(ctx, "Log breaks", (s_w95_range){0, 4}, (s_w95_range){.1, 10}, W95_SCALE_LOG);
    assert(w95_plot_series(ctx, W95_LINE, s, w95_xy(NULL, values, 5), (s_w95_plot_options){0}));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    double top;
    assert(series_vertex_count(w95_draw_data(ctx), &top) == 0);

    s_w95_color colors[] = {s.color, W95_RGBA(96, 73, 25, 255)};
    series_axes(ctx, "Per point ink", (s_w95_range){-1, 2}, (s_w95_range){-1, 2}, W95_SCALE_LINEAR);
    assert(w95_plot_series(ctx, W95_SCATTER, s, w95_xy(NULL, values, 2), (s_w95_plot_options){.style_at = series_sample_ink, .user = colors}));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    bool second = false;

    for(size_t i = 0; i < draw.vertex_count; ++i){
        second |= draw.vertices[i].r == 96 && draw.vertices[i].g == 73 && draw.vertices[i].b == 25;
    }

    assert(second && series_vertex_count(draw, &top) > 0);
}

/*========================================================================*/

static void series_dense_fit_pick(s_w95 *ctx, s_w95_xy xy, unsigned flags){
    s_w95_input input = {0};

    for(int frame = 0; frame < 2; ++frame){
        w95_begin_frame(ctx, 420, 250, &input);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 400, .policy = W95_SIZE_FIXED}, .y = {.preferred = 230, .policy = W95_SIZE_FIXED}});
        assert(w95_plot_begin(ctx, "Dense fit and pick", W95_PLOT_NEAREST | W95_PLOT_NO_LEGEND));
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.range = {700, 3600}, .flags = W95_AXIS_MANUAL});
        w95_plot_axis(ctx, true, 0, (s_w95_axis){.flags = W95_AXIS_RANGE_FIT});
        assert(w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Dense"}, xy, (s_w95_plot_options){.flags = flags}));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        s_w95_range yr = w95_plot_range(ctx, true, 0);
        assert(yr.min <= 0 && yr.max >= 10 && yr.max < 100);
        assert(w95_plot_metrics(ctx).visible == 2900);

        if(frame == 0){
            double x, y;
            assert(w95_plot_pixels(ctx, (s_w95_point){2048, 5}, &x, &y));
            input.mx = (int)lround(x);
            input.my = (int)lround(y);
        }else{
            s_w95_point hit;
            assert(w95_plot_pick(ctx, &hit, NULL) && hit.x == 2048 && hit.y == 5);
        }
    }
}

/*========================================================================*/

static void test_dense_fit_pick(s_w95 *ctx){
    double values[4096] = {0};
    values[2047] = 10;
    values[2048] = 5;
    values[3] = 1000;
    values[2800] = NAN;
    series_dense_fit_pick(ctx, w95_xy(NULL, values, 4096), W95_DATA_SORTED | W95_DATA_LOD);

    //<----- packed channels wrap independently, with the peak and picked point straddling a seam.
    uint8_t records[4131][1 + sizeof(double) + sizeof(float)] = {0};
    size_t capacity = sizeof(records) / sizeof(records[0]);
    s_w95_xy ring = {
        .x = {.data = records[0] + 1, .count = 4096, .capacity = capacity, .offset = capacity - 1200, .stride = sizeof(records[0])},
        .y = {.data = records[0] + 1 + sizeof(double), .count = 4096, .capacity = capacity, .offset = 2 * capacity - 2048, .stride = sizeof(records[0]), .type = W95_F32}
    };

    for(size_t i = 0; i < ring.y.count; ++i){
        double x = (double)i;
        float y = (float)values[i];
        memcpy(records[(ring.x.offset + i) % capacity] + 1, &x, sizeof(x));
        memcpy(records[(ring.y.offset + i) % capacity] + 1 + sizeof(x), &y, sizeof(y));
    }

    series_dense_fit_pick(ctx, ring, W95_DATA_SORTED | W95_DATA_LOD);
    series_dense_fit_pick(ctx, ring, W95_DATA_SORTED);
}

/*========================================================================*/

static void test_screen_clipping(s_w95 *ctx){
    const s_w95_color ink = W95_RGBA(123, 45, 67, 128);
    s_w95_point a = {-DBL_MAX, -DBL_MAX};
    s_w95_point b = {DBL_MAX, DBL_MAX};
    w95_begin_frame(ctx, 100, 100, NULL);
    assert(w95_push_clip(ctx, (s_w95_rect){22, 20, 40, 40}));
    assert(w95_push_clip(ctx, (s_w95_rect){25, 10, 31, 49}));
    w95_triangle(ctx, INT_MIN, 20, -40, 25, -10, 50, ink);
    w95_screen_segment(ctx, a, (s_w95_point){DBL_MAX, -1e90}, ink, 2, W95_PATTERN_DOT);
    assert(w95_draw_data(ctx).vertex_count == 0);

    const s_w95_point endpoints[][2] = {{a, b}, {{-1e250, -1e250}, {7e250, 7e250}}};
    size_t start = 0;

    for(size_t j = 0; j < sizeof(endpoints) / sizeof(endpoints[0]); ++j){
        w95_screen_segment(ctx, endpoints[j][0], endpoints[j][1], ink, 2, W95_PATTERN_DOT);
        s_w95_draw_data draw = w95_draw_data(ctx);
        assert(draw.vertex_count > start && draw.vertex_count <= start + 120);

        for(size_t i = start; i < draw.vertex_count; ++i){
            const s_w95_vertex *v = draw.vertices + i;
            assert(v->x >= 21 && v->x <= 60 && fabs(v->x - v->y) < 2.2);
        }

        start = draw.vertex_count;
    }

    w95_triangle(ctx, INT_MIN, INT_MIN, INT_MAX, INT_MIN, INT_MAX, INT_MAX, ink);
    w95_pop_clip(ctx);
    w95_pop_clip(ctx);
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    assert(!w95_error(ctx) && draw.vertex_count > start && draw.vertex_count <= start + 15);
    double area = 0;

    for(size_t i = start; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = draw.vertices + i;
        assert(v->x >= 25 && v->x <= 56 && v->y >= 20 && v->y <= 59 && v->a == 128);

        if((i - start) % 3 == 2){
            area += .5 * fabs((v[-1].x - v[-2].x) * (v->y - v[-2].y) - (v[-1].y - v[-2].y) * (v->x - v[-2].x));
        }
    }

    //<----- the nested clip leaves a trapezoid under y = x with parallel sides of 5 and 36.
    assert(fabs(area - 635.5) < .01);
}

/*========================================================================*/

static void test_skipped_samples(s_w95 *ctx){
    double samples[] = {1, NAN, NAN, NAN, NAN, NAN, 9};
    s_w95_range zoom = {2, 4};
    s_w95_plot_metrics metrics;
    double top;
    assert(!series_frame(ctx, w95_xy(NULL, samples, 7), 0, zoom, &top, &metrics));
    assert(series_frame(ctx, w95_xy(NULL, samples, 7), W95_DATA_SKIP_NAN, zoom, &top, &metrics));

    double pairs[] = {NAN, 1, NAN, 9};
    assert(!series_frame(ctx, w95_xy(NULL, pairs, 4), W95_DATA_SKIP_NAN | W95_DATA_SEGMENTS, (s_w95_range){0, 3}, &top, &metrics));
}

/*========================================================================*/

static void test_dense_markers(s_w95 *ctx){
    double samples[2048] = {0};
    s_w95_series s = {.label = "Samples", .color = W95_RGBA(123, 45, 67, 255), .marker = W95_MARKER_SQUARE, .marker_size = 5};

    for(int overhang = 0; overhang < 2; ++overhang){
        unsigned flags = W95_DATA_LOD | (overhang ? W95_DATA_MARKER_OVERHANG : 0u);
        series_axes(ctx, "Dense markers", (s_w95_range){0, 2047}, (s_w95_range){-1, 1}, W95_SCALE_LINEAR);
        assert(w95_plot_series(ctx, W95_LINE, s, w95_xy(NULL, samples, 2048), (s_w95_plot_options){.flags = flags}));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        s_w95_draw_data draw = w95_draw_data(ctx);
        int left = w95_plot_area(ctx).x;
        bool extends = false;

        for(size_t i = 0; i < draw.command_count; ++i){
            const s_w95_command *cmd = &draw.commands[i];

            if(cmd->clip.x >= left){
                continue;
            }

            for(size_t j = 0; j < cmd->count; ++j){
                const s_w95_vertex *v = &draw.vertices[draw.indices[cmd->first + j]];
                extends |= v->r == 123 && v->g == 45 && v->b == 67 && v->x < left - 3;
            }
        }

        assert(extends == (overhang != 0));
    }
}

/*========================================================================*/

static void test_digital_lanes(s_w95 *ctx){
    double levels[] = {2, 2, 2};
    const s_w95_color lower = W95_RGBA(17, 33, 55, 255), upper = W95_RGBA(21, 50, 130, 255);
    s_w95_xy data = w95_xy(NULL, levels, 3);
    series_axes(ctx, "Digital levels", (s_w95_range){-.1, 2.1}, (s_w95_range){-1, 4}, W95_SCALE_LINEAR);
    assert(w95_plot_series(ctx, W95_DIGITAL, (s_w95_series){.label = "Bus A", .color = lower}, data, (s_w95_plot_options){.width = 10}));
    assert(w95_plot_series(ctx, W95_DIGITAL, (s_w95_series){.label = "Bus B", .color = upper}, data, (s_w95_plot_options){.width = 8}));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    s_w95_rect area = w95_plot_area(ctx);
    double bottom = area.y + area.h - 1, x, y;
    s_w95_point a, b;
    assert(w95_plot_pixels(ctx, (s_w95_point){0, 0}, &x, &y) && w95_plot_coords(ctx, x, bottom, &a) && w95_plot_coords(ctx, x, bottom - 20, &b));
    b.x = 2;
    series_quad(ctx, lower, a, b);
    assert(w95_plot_coords(ctx, x, bottom - 24, &a) && w95_plot_coords(ctx, x, bottom - 40, &b));
    b.x = 2;
    series_quad(ctx, upper, a, b);
    assert(w95_plot_metrics(ctx).visible == 4);
}

/*========================================================================*/

static void test_distributions(s_w95 *ctx){
    double values[] = {2, -1, 7, NAN, 5, 2, 0};
    s_w95_color fill = W95_RGBA(21, 50, 130, 255);
    s_w95_series bars = {.label = "Ranks", .fill = fill}, curve = {.label = "Fraction", .flags = W95_SERIES_HIDDEN};
    series_axes(ctx, "Pareto ranks", (s_w95_range){-1, 6}, (s_w95_range){-1, 8}, W95_SCALE_LINEAR);
    assert(w95_plot_pareto(ctx, bars, curve, w95_values(values, 7)));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    series_quad(ctx, fill, (s_w95_point){-.4, 0}, (s_w95_point){.4, 7});
    series_quad(ctx, fill, (s_w95_point){.6, 0}, (s_w95_point){1.4, 5});
    series_quad(ctx, fill, (s_w95_point){1.6, 0}, (s_w95_point){2.4, 2});

    double equal[] = {1, 1};
    s_w95_series slices[] = {{.label = "First"}, {.label = "Second", .fill = W95_RGBA(123, 45, 67, 255)}};
    series_axes(ctx, "Pie visibility", (s_w95_range){-2, 2}, (s_w95_range){-2, 2}, W95_SCALE_LINEAR);
    assert(w95_plot_pie_ex(ctx, slices, w95_values(equal, 2), (s_w95_point){0, 0}, 1, .5, 0, W95_PIE_IGNORE_HIDDEN, (s_w95_value_labels){0}));
    assert(w95_plot_set_visible(ctx, "First", false));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    double top, x, y;
    assert(series_vertex_count(w95_draw_data(ctx), &top) > 0);
    assert(w95_plot_pixels(ctx, (s_w95_point){0, 1}, &x, &y) && fabs(top - y) < 1);
    assert(w95_plot_metrics(ctx).visible == 1);
}

/*========================================================================*/

void test_series(void){
    test_views();
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_hist_geometry(ctx);
    test_stacked_visibility(ctx);
    test_item_options(ctx);
    test_dense_fit_pick(ctx);
    test_screen_clipping(ctx);
    test_skipped_samples(ctx);
    test_dense_markers(ctx);
    test_digital_lanes(ctx);
    test_distributions(ctx);
    double samples[12000] = {0};
    samples[6001] = 10;
    s_w95_xy xy = w95_xy(NULL, samples, sizeof(samples) / sizeof(samples[0]));
    double peak, raw_peak;
    s_w95_plot_metrics metrics;
    s_w95_range full = {0, 11999};
    size_t raw = series_frame(ctx, xy, W95_DATA_SORTED, full, &raw_peak, &metrics);
    size_t reduced = series_frame(ctx, xy, W95_DATA_SORTED | W95_DATA_LOD, full, &peak, &metrics);
    assert(raw > 10000 && reduced < raw / 3 && fabs(peak - raw_peak) < 1);
    series_frame(ctx, xy, W95_DATA_SORTED | W95_DATA_LOD, (s_w95_range){5900, 6100}, &peak, &metrics);
    assert(metrics.processed < 250 && metrics.visible > 0);

    xy.x_start = 1700000000;
    xy.x_step = 0.000001;
    s_w95_range stamp = {xy.x_start, xy.x_start + 11999 * xy.x_step};
    raw = series_frame(ctx, xy, W95_DATA_SORTED, stamp, &raw_peak, &metrics);
    reduced = series_frame(ctx, xy, W95_DATA_SORTED | W95_DATA_LOD, stamp, &peak, &metrics);
    assert(raw > 10000 && reduced < raw / 3 && fabs(peak - raw_peak) < 1);

    xy.x_start = 0;
    xy.x_step = 1e-312;
    s_w95_range tiny = {0, 11999 * xy.x_step};
    raw = series_frame(ctx, xy, W95_DATA_SORTED, tiny, &raw_peak, &metrics);
    reduced = series_frame(ctx, xy, W95_DATA_SORTED | W95_DATA_LOD, tiny, &peak, &metrics);
    assert(raw > 10000 && reduced < raw / 3 && fabs(peak - raw_peak) < 1);

    double broken[] = {0, NAN, 1, INFINITY, 4};
    size_t disconnected = series_frame(ctx, w95_xy(NULL, broken, 5), 0, (s_w95_range){0, 4}, &peak, &metrics);
    assert(disconnected == 0);
    series_frame(ctx, (s_w95_xy){0}, W95_DATA_LOD, (s_w95_range){0, 1}, &peak, &metrics);
    w95_destroy(ctx);
}
