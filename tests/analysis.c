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

int main(int argc, char **argv){
    test_control_limits();
    test_statistics();
    test_history();

    if(argc == 2 && !strcmp(argv[1], "--bench")){
        bench_history();
    }

    puts("analysis tests passed");

    return 0;
}
