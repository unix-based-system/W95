#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*========================================================================*/

static void test_tick_intervals(void){
    s_w95_axis axis = {0};
    double ticks[64];
    size_t count = w95_plot_ticks(axis, (s_w95_range){0, 100}, 5, ticks, 64);
    assert(count == 6);

    for(size_t i = 0; i < count; ++i){
        assert(ticks[i] == 20.0 * i);
    }

    count = w95_plot_ticks(axis, (s_w95_range){-10, 10}, 8, ticks, 64);
    assert(count == 9 && ticks[1] == -7.5 && ticks[4] == 0 && !signbit(ticks[4]) && ticks[8] == 10);
    count = w95_plot_ticks(axis, (s_w95_range){0, 0.001}, 5, ticks, 64);
    assert(count == 6 && ticks[0] == 0 && ticks[5] == 0.001);

    //<----- decimal powers can round one double either way across math libraries.
    for(size_t i = 1; i < 5; ++i){
        double expected = (double)i / 5000.0;
        assert(ticks[i] >= nextafter(expected, 0) && ticks[i] <= nextafter(expected, 1));
    }

    char label[32];
    assert(w95_plot_tick_label(&axis, (s_w95_range){0, 0.001}, ticks[1], label, sizeof(label)));
    assert(!strcmp(label, "0.0002"));
    count = w95_plot_ticks(axis, (s_w95_range){-0.3, 0.3}, 6, ticks, 64);
    assert(count == 7 && ticks[0] == -0.3 && ticks[3] == 0 && ticks[6] == 0.3);
    assert(w95_plot_ticks(axis, (s_w95_range){2, 2}, 5, ticks, 64) == 0);
    assert(w95_plot_ticks(axis, (s_w95_range){2, -2}, 5, ticks, 64) == 0);
    assert(w95_plot_ticks(axis, (s_w95_range){0, INFINITY}, 5, ticks, 64) == 0);
    assert(w95_plot_ticks(axis, (s_w95_range){-1, 1}, 5, NULL, 64) == 0);
    assert(w95_plot_ticks(axis, (s_w95_range){-1, 1}, 5, ticks, 0) == 0);

    count = w95_plot_ticks(axis, (s_w95_range){-1.5, 1.5}, 2, ticks, 64);
    assert(count == 3 && ticks[0] == -1 && ticks[1] == 0 && ticks[2] == 1);

    axis.flags = W95_AXIS_INVERT;
    count = w95_plot_ticks(axis, (s_w95_range){0, 1000}, 5, ticks, 3);
    assert(count == 3 && ticks[0] == 0 && ticks[1] == 200 && ticks[2] == 400);

    axis.scale = W95_SCALE_LOG;
    count = w95_plot_ticks(axis, (s_w95_range){2, 30}, 2, ticks, 64);
    assert(count == 4 && ticks[0] == 2 && ticks[1] == 5 && ticks[2] == 10 && ticks[3] == 20);
    count = w95_plot_ticks(axis, (s_w95_range){0.01, 1000}, 5, ticks, 64);
    assert(count == 6 && ticks[0] == 0.01 && ticks[2] == 1 && ticks[5] == 1000);
    count = w95_plot_ticks(axis, (s_w95_range){0.1, 10}, 6, ticks, 64);
    assert(count == 7 && ticks[1] == 0.2 && ticks[2] == 0.5 && ticks[4] == 2 && ticks[5] == 5);
    assert(!w95_plot_ticks(axis, (s_w95_range){0, 10}, 5, ticks, 64));

    const double positions[] = {NAN, -5, 0, 0.1, 10, 30, 200};
    axis.ticks = positions;
    axis.tick_count = sizeof(positions) / sizeof(positions[0]);
    count = w95_plot_ticks(axis, (s_w95_range){0.1, 100}, 12, ticks, 64);
    assert(count == 3 && ticks[0] == 0.1 && ticks[1] == 10 && ticks[2] == 30);
}

/*========================================================================*/

static void test_extremes(void){
    s_w95_axis axis = {0};
    double ticks[64];
    double least = nextafter(0, 1);
    const s_w95_range ranges[] = {
        {0, 10 * least}, {1e12, nextafter(1e12, DBL_MAX)}, {-1e-300, 1e-300}, {-DBL_MAX, DBL_MAX}, {0, DBL_MAX},
        {1e12, 1e12 + 0.01}, {-1e12, -1e12 + 0.01}, {1e-20, 1e-20 + 1e-34}
    };

    for(size_t i = 0; i < sizeof(ranges) / sizeof(ranges[0]); ++i){
        s_w95_range r = ranges[i];
        size_t count = w95_plot_ticks(axis, r, 5, ticks, 64);
        char previous[64] = {0};

        assert(count >= 2 && count <= 8);

        for(size_t n = 0; n < count; ++n){
            double value = ticks[n];
            char label[64];

            assert(isfinite(value) && value >= r.min && value <= r.max);
            assert(!n || value > ticks[n - 1]);
            assert(w95_plot_tick_label(&axis, r, value, label, sizeof(label)));
            assert(strcmp(previous, label));
            assert(isfinite(strtod(label, NULL)));
            strcpy(previous, label);
        }
    }
}

/*========================================================================*/

static void test_unit_label(double value, char *out, size_t capacity, void *user){
    unsigned *seen = user;
    int index = (int)lround(value * 10) + 3;

    if(index >= 0 && index < 7 && fabs(10 * value - (index - 3)) < 1e-10){
        *seen |= 1u << index;
    }

    snprintf(out, capacity, "%.1f m", value);
}

/*========================================================================*/

static void test_manual_ticks(void){
    unsigned seen = 0;
    s_w95_axis axis = {.range = {-0.3, 0.3}, .format = test_unit_label, .user = &seen};
    char label[32];
    assert(w95_plot_tick_label(&axis, axis.range, -0.2, label, sizeof(label)));
    assert(seen == 2 && !strcmp(label, "-0.2 m"));

#ifndef W95_NO_SCENE3
    s_w95 *ctx = w95_create(NULL);
    s_w95_view3 view = w95_view3_default();
    s_w95_rect area = {0, 0, 1000, 760};
    s_w95_projection3 projection;
    assert(ctx);
    seen = 0;
    view.equal = false;
    view.axes[0] = axis;
    view.tick_step[0] = 0.1;
    w95_view3_preset(&view, W95_VIEW3_TOP);
    assert(w95_view3_prepare(&projection, &view, area));
    w95_begin_frame(ctx, area.w, area.h, NULL);
    w95_view3_axes(ctx, &projection);
    w95_end_frame(ctx);
    assert(!w95_error(ctx) && seen == 127u);
    w95_destroy(ctx);
#endif
}

/*========================================================================*/

static void test_tick_formats(void){
    s_w95_axis axis = {.flags = W95_AXIS_DECIMAL, .precision = 3};
    s_w95_range r = {-1, 1};
    char out[64];

    assert(w95_plot_tick_label(&axis, r, -0.5, out, sizeof(out)) && !strcmp(out, "-0.500"));
    assert(!w95_plot_tick_label(&axis, r, -0.5, out, 3) && out[2] == 0);
    assert(!w95_plot_tick_label(&axis, r, NAN, out, sizeof(out)) && !out[0]);
    assert(!w95_plot_tick_label(NULL, r, 0.5, out, sizeof(out)));
    assert(!w95_plot_tick_label(&axis, r, 0.5, NULL, sizeof(out)));
    assert(!w95_plot_tick_label(&axis, r, 0.5, out, 0));

    axis.flags = W95_AXIS_SCIENTIFIC;
    axis.precision = 2;
    assert(w95_plot_tick_label(&axis, r, 0.000123, out, sizeof(out)) && !strcmp(out, "1.23e-04"));
    axis.flags = W95_AXIS_ENGINEERING;
    assert(w95_plot_tick_label(&axis, r, 0.000123, out, sizeof(out)) && !strcmp(out, "123.00e-06"));
    assert(w95_plot_tick_label(&axis, r, 999999, out, sizeof(out)) && !strcmp(out, "1.00e+06"));
    assert(w95_plot_tick_label(&axis, r, nextafter(0, 1), out, sizeof(out)) && strstr(out, "e-324"));

    axis = (s_w95_axis){.scale = W95_SCALE_TIME};
    assert(w95_plot_tick_label(&axis, (s_w95_range){0, 20}, 15, out, sizeof(out)) && !strcmp(out, "00:00:15"));
    assert(w95_plot_tick_label(&axis, (s_w95_range){0, 86400}, 0, out, sizeof(out)) && !strcmp(out, "1970-01-01"));
}

/*========================================================================*/

int main(void){
    test_tick_intervals();
    test_extremes();
    test_tick_formats();
    test_manual_ticks();
    puts("Shared tick intervals, axis scales and numeric formatting passed.");

    return 0;
}
