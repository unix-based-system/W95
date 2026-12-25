#include "../w95.h"
#include <assert.h>
#include <math.h>

/*========================================================================*/

static void extreme_segment(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    (void)payload;

    if(!fit){
        s_w95_point lo = {-1e150, 0.5}, hi = {1e150, 0.5};
        w95_plot_segment(ctx, lo, hi, series->color, 2, W95_PATTERN_DASH);
        w95_plot_triangle(ctx, lo, hi, (s_w95_point){0.5, 1e150}, series->fill);
        w95_plot_rectangle(ctx, lo, (s_w95_point){1e150, 1e150}, series->fill);
        w95_plot_marker(ctx, lo, series->color, 3, W95_MARKER_CIRCLE);
    }
}

/*========================================================================*/

static void layout_frame(s_w95 *ctx, s_w95_input input, float *widths){
    static const double points[] = {0, 1};
    w95_begin_frame(ctx, 500, 300, &input);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 240, .policy = W95_SIZE_FIXED}});
    assert(w95_subplots_begin(ctx, "grid", 1, 2, 6, NULL, widths, W95_SUBPLOT_LEGEND | W95_SUBPLOT_RESIZE | W95_SUBPLOT_LINK_Y));

    for(int col = 0; col < 2; ++col){
        assert(w95_subplot_cell(ctx, 0, col));
        assert(w95_plot_begin(ctx, "Cell", 0));
        s_w95_axis axis = {.flags = W95_AXIS_MANUAL, .range = {0, 1}};
        w95_plot_axis(ctx, false, 0, axis);
        w95_plot_axis(ctx, true, 0, axis);
        assert(w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Shared"}, w95_xy(NULL, points, 2), (s_w95_plot_options){0}));
        assert(w95_plot_register(ctx, (s_w95_series){.label = "##clipping"}, extreme_segment, NULL, 0));
        w95_plot_end(ctx);
        s_w95_rect area = w95_plot_area(ctx);
        assert(area.w > 0 && area.h > 0 && area.x >= 0 && area.x + area.w <= 500);
    }

    w95_subplots_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    s_w95_draw_data d = w95_draw_data(ctx);
    assert(d.vertex_count > 0 && d.vertex_count < 20000);

    for(size_t i = 0; i < d.vertex_count; ++i){
        assert(isfinite(d.vertices[i].x) && fabs(d.vertices[i].x) <= 1000);
        assert(isfinite(d.vertices[i].y) && fabs(d.vertices[i].y) <= 1000);
    }
}

/*========================================================================*/

static void test_linked_fit(s_w95 *ctx){
    static const double lower[] = {-100, -95}, upper[] = {30, 45};

    s_w95_rect last_cell = {0};
    double full_span = 0;

    for(int frame = 0; frame < 4; ++frame){
        s_w95_input input = {0};

        if(frame == 2){
            input = (s_w95_input){.mx = last_cell.x + last_cell.w / 2, .my = last_cell.y + last_cell.h / 2, .wheel_y = 1, .alt = true};
        }

        w95_begin_frame(ctx, 640, 300, &input);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 245, .policy = W95_SIZE_FIXED}});
        assert(w95_subplots_begin(ctx, "Autoscaled channels", 1, 2, 6, NULL, NULL, W95_SUBPLOT_LINK_Y));
        s_w95_range ranges[2];

        for(int col = 0; col < 2; ++col){
            assert(w95_subplot_cell(ctx, 0, col));
            assert(w95_plot_begin(ctx, "Signal", 0));
            assert(w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Channel"}, w95_xy(NULL, col ? upper : lower, 2), (s_w95_plot_options){0}));
            w95_plot_end(ctx);
            ranges[col] = w95_plot_range(ctx, true, 0);
            last_cell = w95_plot_area(ctx);
        }

        w95_subplots_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(frame == 1){
            full_span = ranges[0].max - ranges[0].min;
            assert(ranges[0].min <= lower[0] && ranges[0].max >= upper[1]);
            assert(ranges[0].min == ranges[1].min && ranges[0].max == ranges[1].max);
        }else if(frame == 3){
            assert(ranges[0].min == ranges[1].min && ranges[0].max == ranges[1].max);
            assert(fabs((ranges[0].max - ranges[0].min) / full_span - 0.8) < 1e-8);
        }
    }
}

/*========================================================================*/

static void test_shared_legend(s_w95 *ctx){
    for(int frame = 0; frame < 4; ++frame){
        s_w95_input in = {.mx = 14, .my = 231, .time = 10 + frame};

        if(frame == 1){
            in.pressed[W95_MOUSE_LEFT] = in.down[W95_MOUSE_LEFT] = true;
        }else if(frame == 2){
            in.released[W95_MOUSE_LEFT] = true;
        }

        w95_begin_frame(ctx, 480, 260, &in);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 240, .policy = W95_SIZE_FIXED}});
        assert(w95_subplots_begin(ctx, "Legend test", 1, 2, 5, NULL, NULL, W95_SUBPLOT_LEGEND));

        for(int col = 0; col < 2; ++col){
            assert(w95_subplot_cell(ctx, 0, col));
            assert(w95_plot_begin(ctx, "Scope", 0));
            assert(w95_plot_dummy(ctx, (s_w95_series){.label = col ? "Second channel" : "First channel", .key = "shared channel"}));
            assert(w95_plot_is_visible(ctx, "shared channel") == (frame < 3));
            w95_plot_end(ctx);
        }

        w95_subplots_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }
}

/*========================================================================*/

static void test_plot_scope_recovery(s_w95 *ctx){
    w95_begin_frame(ctx, 400, 250, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 240, .policy = W95_SIZE_FIXED}});
    assert(w95_subplots_begin(ctx, "Grid scope", 1, 1, 0, NULL, NULL, 0));
    assert(w95_subplot_cell(ctx, 0, 0));
    assert(w95_plot_begin(ctx, "Interrupted", 0));
    w95_end_frame(ctx);
    assert(w95_error(ctx));

    w95_begin_frame(ctx, 400, 250, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 400, .policy = W95_SIZE_FIXED}, .y = {.preferred = 200, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, "Next frame", 0));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_plot_window_wheel(s_w95 *ctx){
    static const char *const names[] = {"Back window", "Front window"};
    const s_w95_range initial = {0, 10};
    s_w95_rect areas[2] = {0}, before = {0};
    s_w95_range visible[2];
    s_w95_input in = {0};

    for(int frame = 0; frame < 4; ++frame){
        if(frame == 2){
            before = areas[1];
            in = (s_w95_input){.mx = before.x + before.w / 2, .my = before.y + before.h / 2, .wheel_y = -1};
        }else{
            in.wheel_y = 0;
        }

        w95_begin_frame(ctx, 540, 360, &in);

        for(int w = 0; w < 2; ++w){
            assert(w95_begin_window(ctx, names[w], (s_w95_rect){10 + w * 18, 10 + w * 12, 395, 245}, NULL, W95_WINDOW_DEFAULT | W95_WINDOW_SCROLL_Y));
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 178, .policy = W95_SIZE_FIXED}});
            assert(w95_plot_begin(ctx, "Embedded", W95_PLOT_NO_LEGEND));
            w95_plot_axis(ctx, false, 0, (s_w95_axis){.flags = W95_AXIS_MANUAL, .range = initial});
            w95_plot_end(ctx);
            areas[w] = w95_plot_area(ctx);
            visible[w] = w95_plot_range(ctx, false, 0);
            w95_window_content_size(ctx, 0, 750);
            w95_end_window(ctx);
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(visible[0].max - visible[0].min == 10);
    assert(visible[1].max - visible[1].min > 10);
    assert(areas[1].y == before.y);
}

typedef struct{
    int first;
    s_w95_rect plot;
    s_w95_range range;
} s_plot_table;

/*========================================================================*/

static void table_trace(s_w95 *ctx, int row, int column, void *user){
    s_plot_table *table = user;
    (void)column;

    if(table->first < 0){
        table->first = row;
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 75, .policy = W95_SIZE_FIXED}});
    if(w95_plot_begin(ctx, "Trend", W95_PLOT_NO_LEGEND)){
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.range = {0, 10}, .flags = W95_AXIS_MANUAL});
        w95_plot_end(ctx);

        if(row == 0){
            table->plot = w95_plot_area(ctx);
            table->range = w95_plot_range(ctx, false, 0);
        }
    }
}

/*========================================================================*/

static void test_table_plot_wheel(s_w95 *ctx){
    s_w95_column col = {.title = "Trend", .mode = W95_COL_WEIGHT, .size = 1};
    s_plot_table table = {0};

    for(int frame = 0; frame < 4; ++frame){
        s_w95_input in = {0};

        if(frame == 1){
            in = (s_w95_input){.mx = table.plot.x + table.plot.w / 2, .my = table.plot.y + table.plot.h / 2, .wheel_y = -1};
        }else if(frame == 2){
            in = (s_w95_input){.mx = 30, .my = 90, .wheel_y = -1};
        }

        table.first = -1;
        w95_begin_frame(ctx, 400, 260, &in);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 250, .policy = W95_SIZE_FIXED}});
        w95_table(ctx, "Scrollable trends", &col, 1, 64, 112, W95_TABLE_CHILD_WHEEL, NULL, table_trace, &table);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));

        if(frame == 1){
            assert(table.first == 0 && table.range.max - table.range.min > 10);
        }else if(frame == 3){
            assert(table.first == 3);
        }
    }
}

/*========================================================================*/

void test_plot_layout(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    w95_plot_style(ctx)->antialias = true;
    float widths[] = {1, 1};
    layout_frame(ctx, (s_w95_input){0}, widths);
    layout_frame(ctx, (s_w95_input){.mx = 250, .my = 80, .down = {true}, .pressed = {true}}, widths);
    layout_frame(ctx, (s_w95_input){.mx = 294, .my = 80, .down = {true}}, widths);
    layout_frame(ctx, (s_w95_input){.mx = 294, .my = 80, .released = {true}}, widths);
    assert(widths[0] > widths[1]);
    float previous = widths[0];
    layout_frame(ctx, (s_w95_input){.key[W95_KEY_LEFT] = true}, widths);
    assert(widths[0] < previous);
    s_w95_color palette[] = {0x000000ffu, 0xffffffffu};
    w95_plot_style(ctx)->colormap = (s_w95_colormap){palette, 2, false};
    assert(w95_plot_color(ctx, 0.5) == 0x808080ffu);
    w95_plot_style(ctx)->colormap.discrete = true;
    assert(w95_plot_color(ctx, 0.5) == palette[1]);
    test_linked_fit(ctx);
    test_shared_legend(ctx);
    test_plot_scope_recovery(ctx);
    test_plot_window_wheel(ctx);
    test_table_plot_wheel(ctx);
    w95_destroy(ctx);
}
