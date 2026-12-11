#include "../w95.h"
#include <assert.h>
#include <math.h>

/*========================================================================*/

static void analysis_submit(s_w95 *ctx, int example){
    static const double values[] = {0, 1, 3, 7, -1, NAN}, weights[] = {2, 3, 1, 100, 2, 23};
    static const double edges[] = {0, 1, 3}, repeated[] = {1, 1, 2, 4, NAN};
    static const double zero[] = {0, 0, 0}, x[] = {1, 2, 3}, y[] = {0, 1, 2, 3};
    static const double hex_x[] = {.98, 1.02, 0}, hex_y[] = {.99, 1.01, 0};
    static double a[32], b[32];
    s_w95_series series = {.label = "Result"};

    if(example == 0 || example == 1){
        assert(w95_plot_ecdf(ctx, series, w95_values(repeated, 5), example == 1));
    }else if(example == 2 || example == 3){
        unsigned flags = example == 2 ? W95_HIST_DENSITY : W95_HIST_DENSITY | W95_HIST_CUMULATIVE | W95_HIST_INCLUDE_OUTLIERS | W95_HIST_HORIZONTAL;
        assert(w95_plot_histogram_edges(ctx, series, w95_values(values, 6), w95_values(weights, 6), edges, 3, flags));
    }else if(example == 4){
        assert(w95_plot_violin(ctx, series, w95_values(zero, 3), 1, .5, 1, 9, false));
    }else if(example == 5){
        assert(w95_plot_hexbin(ctx, series, w95_xy(hex_x, hex_y, 3), 4, 4, (s_w95_range){0, 2}, (s_w95_range){0, 2}));
    }else if(example == 13 || example == 14){
        assert(w95_plot_correlation(ctx, series, w95_values(x, 3), example == 13 ? (s_w95_values){0} : w95_values(y, 4), 0, example == 13));
    }else if(example == 25){
        static const double large[] = {1e308, 1e308}, small[] = {1e-308, 1e-308};
        assert(w95_plot_correlation(ctx, series, w95_values(large, 2), w95_values(small, 2), 0, false));
    }else if(example == 23 || example == 24){
        double amplitude = example == 23 ? 1e160 : 1e-200;

        for(int i = 0; i < 32; ++i){
            a[i] = amplitude * cos(6.28318530717958647693 * i / 8);
            b[i] = a[i] * (i < 16 ? 1 : -1);
        }

        assert(w95_plot_spectrum(ctx, series, W95_SPECTRUM_COHERENCE, w95_values(a, 32), w95_values(b, 32), (s_w95_spectrum_options){.sample_rate = 16, .length = 16, .hop = 16, .rectangular = true}));
    }else if(example >= 20){
        static const double signed_weights[] = {-4, 1, 1};
        static const double bin_values[] = {.5, 1, 3};
        unsigned flags = example == 21 ? W95_HIST_DENSITY : example == 22 ? W95_HIST_CUMULATIVE : 0;
        assert(w95_plot_histogram_edges(ctx, series, w95_values(bin_values, 3), w95_values(signed_weights, 3), edges, 3, flags));
    }else if(example >= 15){
        s_w95_spectrum_options o = {.sample_rate = 16, .length = 16, .hop = 16, .rectangular = true, .remove_mean = example == 18};

        for(int i = 0; i < 32; ++i){
            double angle = 6.28318530717958647693 * 2 * i / 16;
            a[i] = example == 17 && i == 0 ? NAN : cos(angle) * (example == 17 ? 3 : 1);
            b[i] = sin(angle) * (i < 16 ? 1 : -1);

            if(example == 18){
                a[i] += 10;
            }else if(example == 19){
                a[i] = (i & 1) ? -3 : 3;
            }
        }

        static const e_w95_spectrum kinds[] = {W95_SPECTRUM_COHERENCE, W95_SPECTRUM_CSD, W95_SPECTRUM_PSD, W95_SPECTRUM_PSD, W95_SPECTRUM_MAGNITUDE};
        assert(w95_plot_spectrum(ctx, series, kinds[example - 15], w95_values(a, 32), w95_values(b, 32), o));
    }else{
        static const e_w95_spectrum kinds[] = {
            W95_SPECTRUM_MAGNITUDE, W95_SPECTRUM_ANGLE, W95_SPECTRUM_PHASE, W95_SPECTRUM_PSD,
            W95_SPECTRUM_CSD, W95_SPECTRUM_COHERENCE, W95_SPECTROGRAM
        };
        s_w95_spectrum_options options = {.sample_rate = 16, .length = 16, .hop = 16, .rectangular = true, .component = W95_CSD_IMAGINARY};

        for(int i = 0; i < 32; ++i){
            double angle = 6.28318530717958647693 * i / 16;
            int freq = example == 12 ? (i < 16 ? 1 : 3) : 2;
            a[i] = example == 7 || example == 8 ? (i == 3) : cos(freq * angle);
            b[i] = sin(2 * angle);
        }

        assert(w95_plot_spectrum(ctx, series, kinds[example - 6], w95_values(a, 32), w95_values(b, 32), options));
    }
}

/*========================================================================*/

static void analysis_pick(s_w95 *ctx, int example, double x, double y){
    s_w95_input input = {0};

    for(int frame = 0; frame < 2; ++frame){
        w95_begin_frame(ctx, 600, 360, &input);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
        assert(w95_plot_begin(ctx, "Analysis pick", W95_PLOT_NO_LEGEND | W95_PLOT_NEAREST));
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.range = {x - 3, x + 3}, .flags = W95_AXIS_MANUAL});
        w95_plot_axis(ctx, true, 0, (s_w95_axis){.range = {y - 1, y + 1}, .flags = W95_AXIS_MANUAL});
        analysis_submit(ctx, example);
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(!frame){
            double px, py;
            assert(w95_plot_pixels(ctx, (s_w95_point){x, y}, &px, &py));
            input.mx = (int)lround(px);
            input.my = (int)lround(py);
        }else{
            s_w95_point hit;
            assert(w95_plot_pick(ctx, &hit, NULL));
            assert(fabs(hit.x - x) < 1e-8 && fabs(hit.y - y) < 1e-8);
        }
    }
}

/*========================================================================*/

//<----- inspect cell colors at the centers of the expected time and frequency bins.
static void analysis_spectrogram(s_w95 *ctx){
    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Spectrogram", W95_PLOT_NO_LEGEND));
    analysis_submit(ctx, 12);
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(w95_plot_metrics(ctx).visible == 18);
    s_w95_draw_data draw = w95_draw_data(ctx);
    s_w95_color peak = w95_plot_color(ctx, 1);

    for(int frame = 0; frame < 2; ++frame){
        double x, y;
        assert(w95_plot_pixels(ctx, (s_w95_point){frame + .5, frame ? 3 : 1}, &x, &y));
        bool seen = false;

        for(size_t i = 0; i + 3 < draw.vertex_count; ++i){
            const s_w95_vertex *v = draw.vertices + i;

            if(v[0].r == (peak >> 24) && v[0].g == ((peak >> 16) & 255) && v[0].b == ((peak >> 8) & 255) && v[0].x < x && v[2].x > x && v[0].y < y && v[2].y > y){
                seen = true;
                break;
            }
        }

        assert(seen);
    }
}

/*========================================================================*/

static void analysis_hex_vertices(s_w95 *ctx){
    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Hexagonal cells", W95_PLOT_NO_LEGEND));
    analysis_submit(ctx, 5);
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(w95_plot_metrics(ctx).visible == 2);
    s_w95_draw_data draw = w95_draw_data(ctx);
    s_w95_color peak = w95_plot_color(ctx, 1);
    const s_w95_point corners[] = {{1, 2./3}, {1.25, 5./6}, {1.25, 7./6}, {1, 4./3}, {.75, 7./6}, {.75, 5./6}};

    for(size_t j = 0; j < sizeof(corners) / sizeof(corners[0]); ++j){
        double x, y;
        assert(w95_plot_pixels(ctx, corners[j], &x, &y));
        bool seen = false;

        for(size_t i = 0; i < draw.vertex_count; ++i){
            const s_w95_vertex *v = draw.vertices + i;

            if(v->r == (peak >> 24) && v->g == ((peak >> 16) & 255) && v->b == ((peak >> 8) & 255) && fabs(v->x - x) < .6 && fabs(v->y - y) < .6){
                seen = true;
                break;
            }
        }

        assert(seen);
    }
}

/*========================================================================*/

static double analysis_counted_sample(const void *source, size_t i){
    size_t *reads = (size_t *)source;
    ++*reads;

    return (double)i;
}

/*========================================================================*/

static void analysis_histogram_reads(s_w95 *ctx){
    size_t automatic = 0, fixed = 0, hidden = 0, paired = 0;
    s_w95_values values = {.count = 128, .data = &automatic, .get = analysis_counted_sample};
    s_w95_range domain = {0, 127};

    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Histogram passes", W95_PLOT_NO_LEGEND));
    assert(w95_plot_histogram(ctx, (s_w95_series){.label = "Automatic", .order = 2}, values, W95_BINS_RICE, (s_w95_range){0}, 0));
    values.data = &fixed;
    assert(w95_plot_histogram(ctx, (s_w95_series){.label = "Fixed"}, values, 80, domain, 0));
    values.data = &hidden;
    assert(w95_plot_histogram(ctx, (s_w95_series){.label = "Hidden", .flags = W95_SERIES_HIDDEN}, values, W95_BINS_SCOTT, (s_w95_range){0}, 0));
    values.data = &paired;
    assert(w95_plot_histogram2d(ctx, (s_w95_series){.label = "Pairs"}, (s_w95_xy){.x = values, .y = values}, 3, 5, (s_w95_range){0}, (s_w95_range){0}, 0));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    assert(automatic == 2 * values.count && fixed == values.count && !hidden);
    assert(paired == 4 * values.count);
}

/*========================================================================*/

typedef struct{
    size_t indices[16];
    size_t count;
} s_analysis_grid_reads;

/*========================================================================*/

static double analysis_grid_sample(const void *source, size_t i){
    s_analysis_grid_reads *reads = (s_analysis_grid_reads *)source;
    assert(reads->count < sizeof(reads->indices) / sizeof(reads->indices[0]));
    reads->indices[reads->count++] = i;

    return (double)i;
}

/*========================================================================*/

static void analysis_heatmap(s_w95 *ctx){
    const double cells[] = {1, 1000, 1000, 0};
    s_w95_values circular = w95_values(cells, 4);
    circular.offset = 3;
    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Circular heatmap", W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT));
    assert(w95_plot_heatmap(ctx, (s_w95_series){.label = "Grid"}, circular, 1, 2, (s_w95_point){0, 0}, (s_w95_point){2, 1}, (s_w95_range){0}, false));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    s_w95_color peak = w95_plot_color(ctx, 1);
    assert(draw.vertex_count && w95_plot_metrics(ctx).processed == 4);
    const s_w95_vertex *last = &draw.vertices[draw.vertex_count - 1];
    assert(last->r == (peak >> 24) && last->g == ((peak >> 16) & 255) && last->b == ((peak >> 8) & 255));

    for(int major = 0; major < 2; ++major){
        s_analysis_grid_reads reads = {0};
        s_w95_values values = {.data = &reads, .count = 16, .get = analysis_grid_sample};
        s_w95_axis axis = {.flags = W95_AXIS_MANUAL, .range = {1, 2}};
        w95_begin_frame(ctx, 600, 360, NULL);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
        assert(w95_plot_begin(ctx, "Zoomed heatmap", W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT));
        w95_plot_axis(ctx, false, 0, axis);
        w95_plot_axis(ctx, true, 0, axis);
        assert(w95_plot_heatmap(ctx, (s_w95_series){.label = "Grid"}, values, 4, 4, (s_w95_point){0, 0}, (s_w95_point){4, 4}, (s_w95_range){0, 15}, major != 0));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(reads.count == 9);

        for(size_t i = 0; i < reads.count; ++i){
            size_t row = 1 + i / 3, col = i % 3;
            assert(reads.indices[i] == (major ? col * 4 + row : row * 4 + col));
        }
    }

    size_t offscreen = 0;
    s_w95_values values = {.data = &offscreen, .count = 16, .get = analysis_counted_sample};
    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Offscreen heatmap", W95_PLOT_NO_LEGEND));
    w95_plot_axis(ctx, true, 0, (s_w95_axis){.flags = W95_AXIS_MANUAL, .range = {5, 6}});
    assert(w95_plot_heatmap(ctx, (s_w95_series){.label = "Grid"}, values, 4, 4, (s_w95_point){0, 0}, (s_w95_point){4, 4}, (s_w95_range){0}, false));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!offscreen);
}

/*========================================================================*/

static void analysis_hidden(s_w95 *ctx){
    size_t reads = 0;
    s_w95_values data = {.count = 8, .data = &reads, .get = analysis_counted_sample};

    for(int frame = 0; frame < 2; ++frame){
        w95_begin_frame(ctx, 600, 360, NULL);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
        assert(w95_plot_begin(ctx, "Visibility", 0));
        assert(w95_plot_spectrum(ctx, (s_w95_series){.label = "Toggle"}, W95_SPECTRUM_MAGNITUDE, data, (s_w95_values){0}, (s_w95_spectrum_options){0}));
        assert(w95_plot_set_visible(ctx, "Toggle", frame != 0));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(reads == (frame ? 8u : 0u));
    }
}

/*========================================================================*/

static void analysis_hex_reuse(s_w95 *ctx){
    for(int frame = 0; frame < 2; ++frame){
        double point = frame ? 1.5 : .5;
        s_w95_range range = {0, 2};
        w95_begin_frame(ctx, 600, 360, NULL);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
        assert(w95_plot_begin(ctx, "Changing hex bins", W95_PLOT_NO_LEGEND));
        assert(w95_plot_hexbin(ctx, (s_w95_series){.label = "Hex"}, w95_xy(&point, &point, 1), 4, 4, range, range));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && w95_plot_metrics(ctx).visible == 1);
    }
}

/*========================================================================*/

void test_plot_analysis(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    analysis_pick(ctx, 0, 1, .5);
    analysis_pick(ctx, 1, 2, .25);
    analysis_pick(ctx, 2, 2, 1.0 / 3);
    analysis_pick(ctx, 3, 4.0 / 108, .5);
    analysis_pick(ctx, 4, 1.5, 0);
    analysis_pick(ctx, 5, 1, 1);
    analysis_pick(ctx, 6, 2, 1);
    analysis_pick(ctx, 7, 5, 3.14159265358979323846 / 8);
    analysis_pick(ctx, 8, 5, -15 * 3.14159265358979323846 / 8);
    analysis_pick(ctx, 9, 2, .5);
    analysis_pick(ctx, 10, 2, -.5);
    analysis_pick(ctx, 11, 2, 1);
    analysis_spectrogram(ctx);
    analysis_pick(ctx, 13, 1, 8.0 / 14);
    analysis_pick(ctx, 14, -1, 14);
    analysis_pick(ctx, 14, 2, 0);
    analysis_pick(ctx, 15, 2, 0);
    analysis_pick(ctx, 16, 2, 0);
    analysis_pick(ctx, 17, 2, 4.5);
    analysis_pick(ctx, 18, 0, 0);
    analysis_pick(ctx, 19, 8, 3);
    analysis_hex_vertices(ctx);
    analysis_hex_reuse(ctx);
    analysis_hidden(ctx);
    analysis_histogram_reads(ctx);
    analysis_heatmap(ctx);
    analysis_pick(ctx, 20, .5, -4);
    analysis_pick(ctx, 21, 2, -.5);
    analysis_pick(ctx, 22, 2, -2);
    analysis_pick(ctx, 23, 2, 0);
    analysis_pick(ctx, 24, 2, 0);
    analysis_pick(ctx, 25, 0, 2);

    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Signed weights", 0));
    analysis_submit(ctx, 20);
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    s_w95_range fit = w95_plot_range(ctx, true, 0);
    assert(fit.min <= -4 && fit.max >= 2);

    const double cancelling[] = {-1, 1}, locations[] = {.5, 1.5}, edges[] = {0, 1, 2};
    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Undefined density", 0));
    assert(w95_plot_histogram_edges(ctx, (s_w95_series){.label = "Cancel"}, w95_values(locations, 2), w95_values(cancelling, 2), edges, 3, W95_HIST_DENSITY));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(w95_plot_metrics(ctx).visible == 0);

    double samples[] = {0, 1, 1};
    s_w95_values data = w95_values(samples, 3);
    s_w95_series series = {.label = "Invalid"};
    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 330, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Invalid analysis", 0));
    assert(!w95_plot_histogram_edges(ctx, series, data, (s_w95_values){0}, samples, 3, 0));
    assert(!w95_plot_histogram_edges(ctx, series, data, w95_values(samples, 1), samples, 2, 0));
    assert(!w95_plot_violin(ctx, series, data, 0, 1, -1, 10, false));
    assert(!w95_plot_hexbin(ctx, series, w95_xy(NULL, samples, 3), -1, 5, (s_w95_range){0, 1}, (s_w95_range){0, 1}));
    assert(!w95_plot_spectrum(ctx, series, W95_SPECTRUM_PSD, data, data, (s_w95_spectrum_options){.length = 3}));
    assert(!w95_plot_spectrum(ctx, series, W95_SPECTRUM_PSD, (s_w95_values){.count = SIZE_MAX}, data, (s_w95_spectrum_options){.length = 2}));
    assert(!w95_plot_spectrum(ctx, series, W95_SPECTRUM_PSD, data, data, (s_w95_spectrum_options){.sample_rate = nextafter(0, 1)}));
    assert(!w95_plot_spectrum(ctx, series, W95_SPECTRUM_CSD, data, (s_w95_values){0}, (s_w95_spectrum_options){0}));
    assert(!w95_plot_correlation(ctx, series, (s_w95_values){.count = SIZE_MAX}, data, 2, true));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    w95_destroy(ctx);
}
