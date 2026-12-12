#include "../w95.h"
#include <assert.h>
#include <math.h>

/*========================================================================*/

static void charts_begin(s_w95 *ctx, const char *name){
    w95_begin_frame(ctx, 600, 400, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 570, .policy = W95_SIZE_FIXED}, .y = {.preferred = 360, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, name, W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT));
}

/*========================================================================*/

static void charts_end(s_w95 *ctx){
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_projections(s_w95 *ctx){
    const double pi = acos(-1.0);
    s_w95_point p;
    const double edge[] = {pi, pi, 2 * sqrt(2.0), 2 * sqrt(2.0)};

    for(int i = 0; i < 4; ++i){
        s_w95_projection projection = {.kind = (e_w95_projection)i, .central_longitude = 40};
        assert(w95_project_point(projection, (s_w95_point){220, 0}, &p));
        assert(fabs(p.x - edge[i]) < 1e-12 && fabs(p.y) < 1e-12);
        assert(w95_project_point(projection, (s_w95_point){40, 0}, &p));
        assert(p.x == 0 && p.y == 0);
        assert(!w95_project_point(projection, (s_w95_point){0, 100}, &p));
    }

    assert(w95_project_point((s_w95_projection){.kind = W95_PROJ_LAMBERT_AZIMUTHAL, .central_latitude = 35}, (s_w95_point){0, 35}, &p));
    assert(fabs(p.x) < 1e-12 && fabs(p.y) < 1e-12);
    assert(!w95_project_point((s_w95_projection){.kind = W95_PROJ_LAMBERT_AZIMUTHAL}, (s_w95_point){180, 0}, &p));
    assert(!w95_project_point((s_w95_projection){.kind = W95_PROJ_MERCATOR}, (s_w95_point){0, 90}, &p));
    assert(w95_project_point((s_w95_projection){.kind = W95_PROJ_SKEW_LOG_P, .skew = 30}, (s_w95_point){-10, 500}, &p));
    assert(fabs(p.y - log(2.0)) < 1e-12 && fabs(p.x - (-10 + 30 * log(2.0))) < 1e-12);

    charts_begin(ctx, "Seam crossing");
    s_w95_series s = {.label = "Route", .color = W95_RGBA(93, 21, 114, 255)};
    w95_plot_axis(ctx, false, 0, (s_w95_axis){.flags = W95_AXIS_MANUAL, .range = {-pi, pi}});
    w95_plot_axis(ctx, true, 0, (s_w95_axis){.flags = W95_AXIS_MANUAL, .range = {-1, 1}});
    double lon[] = {167, -173}, lat[] = {5, 15};
    assert(w95_plot_projected(ctx, s, (s_w95_projection){0}, w95_xy(lon, lat, 2), false));
    charts_end(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    s_w95_rect area = w95_plot_area(ctx);
    bool east = false, west = false;

    for(size_t j = 0; j + 2 < draw.index_count; j += 3){
        const s_w95_vertex *a = &draw.vertices[draw.indices[j]], *b = &draw.vertices[draw.indices[j + 1]], *c = &draw.vertices[draw.indices[j + 2]];

        if(a->r == 93 && a->g == 21 && a->b == 114){
            assert(fabs(a->x - b->x) < area.w / 8 && fabs(a->x - c->x) < area.w / 8);
            east |= a->x > area.x + area.w * .9;
            west |= a->x < area.x + area.w * .1;
        }
    }

    assert(east && west);
}

/*========================================================================*/

static void test_graticule_labels(s_w95 *ctx){
    const s_w95_color ink = W95_RGBA(12, 34, 56, 255);
    s_w95_color saved = w95_style(ctx)->text;
    w95_style(ctx)->text = ink;
    w95_begin_frame(ctx, 600, 300, NULL);
    assert(w95_plot_begin(ctx, "Grid labels", W95_PLOT_NO_LEGEND | W95_PLOT_NO_TITLE | W95_PLOT_NO_INPUT));
    const s_w95_axis axis = {.flags = W95_AXIS_NO_GRID | W95_AXIS_NO_TICKS | W95_AXIS_NO_LABELS};
    w95_plot_axis(ctx, false, 0, axis);
    w95_plot_axis(ctx, true, 0, axis);
    s_w95_graticule grid = {.x = {-180, 180}, .y = {-90, 90}, .x_step = 45, .y_step = 30, .labels = true};
    assert(w95_plot_graticule(ctx, (s_w95_series){.label = "Grid", .color = 0xeeeeeeffu}, (s_w95_projection){0}, grid));
    charts_end(ctx);
    w95_style(ctx)->text = saved;

    s_w95_rect area = w95_plot_area(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    size_t vertices = 0u;

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = &draw.vertices[i];

        if(W95_RGBA(v->r, v->g, v->b, v->a) == ink){
            assert(v->x >= area.x && v->x <= area.x + area.w);
            assert(v->y >= area.y && v->y <= area.y + area.h);
            ++vertices;
        }
    }

    //<----- the latitude zero label overlaps the first longitude at this width.
    const char labels[] = "-180" "-135" "-90" "-45" "0" "45" "90" "135" "180" "-90" "-60" "-30" "30" "60" "90";
    assert(vertices == 4 * (sizeof(labels) - 1));
}

/*========================================================================*/

static bool charts_filled_at(s_w95 *ctx, s_w95_point p, s_w95_color color){
    double x, y;
    assert(w95_plot_pixels(ctx, p, &x, &y));
    s_w95_draw_data draw = w95_draw_data(ctx);

    for(size_t i = 0; i + 2 < draw.index_count; i += 3){
        const s_w95_vertex *a = &draw.vertices[draw.indices[i]], *b = &draw.vertices[draw.indices[i + 1]], *c = &draw.vertices[draw.indices[i + 2]];

        if(a->r != (color >> 24) || a->g != ((color >> 16) & 255) || a->b != ((color >> 8) & 255)){
            continue;
        }

        double u = (b->x - a->x) * (y - a->y) - (b->y - a->y) * (x - a->x);
        double v = (c->x - b->x) * (y - b->y) - (c->y - b->y) * (x - b->x);
        double z = (a->x - c->x) * (y - c->y) - (a->y - c->y) * (x - c->x);

        if((u > 0 && v > 0 && z > 0) || (u < 0 && v < 0 && z < 0)){
            return true;
        }
    }

    return false;
}

/*========================================================================*/

static void test_stacks_and_flows(s_w95 *ctx){
    const double a[] = {1, 2, 1}, b[] = {1, 1, 1}, c[] = {100, 100, 100};
    const s_w95_series series[] = {{.label = "Top", .order = 2}, {.label = "Base"}, {.label = "Hidden"}};
    const s_w95_xy layers[] = {w95_xy(NULL, a, 3), w95_xy(NULL, b, 3), w95_xy(NULL, c, 3)};
    charts_begin(ctx, "Centered stack");
    assert(w95_plot_stackplot(ctx, series, layers, 3, W95_STACK_CENTER));
    assert(w95_plot_set_visible(ctx, "Hidden", false));
    charts_end(ctx);
    s_w95_range y = w95_plot_range(ctx, true, 0);
    assert(y.min <= -1.5 && y.min > -2 && y.max >= 1.5 && y.max < 2);
    assert(w95_plot_metrics(ctx).visible == 6);

    charts_begin(ctx, "Signed stack");
    const s_w95_color ink = W95_RGBA(93, 21, 114, 255), cap = W95_RGBA(63, 117, 18, 255);
    const s_w95_series signed_series[] = {{.label = "Base"}, {.label = "Reversing", .fill = ink}, {.label = "Cap", .fill = cap}};
    const s_w95_xy signed_layers[] = {w95_xy(NULL, (double[]){10, 10}, 2), w95_xy(NULL, (double[]){5, -5}, 2), w95_xy(NULL, (double[]){2, 2}, 2)};
    assert(w95_plot_stackplot(ctx, signed_series, signed_layers, 3, W95_STACK_ZERO));
    charts_end(ctx);
    assert(charts_filled_at(ctx, (s_w95_point){.25, 11}, ink));
    assert(!charts_filled_at(ctx, (s_w95_point){.25, 8}, ink));
    assert(charts_filled_at(ctx, (s_w95_point){.75, -1}, ink));
    assert(charts_filled_at(ctx, (s_w95_point){.75, 11}, cap));

    charts_begin(ctx, "Log area crossing viewport");
    w95_plot_axis(ctx, false, 0, (s_w95_axis){.flags = W95_AXIS_MANUAL, .range = {0, 1}});
    w95_plot_axis(ctx, true, 0, (s_w95_axis){.flags = W95_AXIS_MANUAL, .range = {.1, 100}, .scale = W95_SCALE_LOG});
    s_w95_xy crossing = w95_xy((double[]){-1, 2}, (double[]){1, 10}, 2);
    assert(w95_plot_stackplot(ctx, series, &crossing, 1, W95_STACK_ZERO));
    charts_end(ctx);
    assert(w95_plot_metrics(ctx).visible == 1);

    charts_begin(ctx, "Flows");
    const s_w95_sankey_node nodes[] = {
        {.color = W95_RGBA(115, 29, 68, 255)}, {0}, {0}, {.color = W95_RGBA(47, 29, 68, 255)}
    };
    s_w95_sankey_link flows[] = {{0, 1, 4}, {1, 2, 3}, {2, 0, 1}};
    assert(!w95_plot_sankey(ctx, series[0], nodes, 4, flows, 3));
    flows[2].target = 3;
    assert(w95_plot_sankey(ctx, series[0], nodes, 4, flows, 3));
    charts_end(ctx);
    assert(w95_plot_metrics(ctx).visible == 7);
    s_w95_draw_data draw = w95_draw_data(ctx);
    double min_y[] = {400, 400}, max_y[] = {0, 0};

    for(size_t j = 0; j < draw.vertex_count; ++j){
        const s_w95_vertex *v = &draw.vertices[j];

        if(v->a == 255 && v->g == 29 && v->b == 68 && (v->r == 115 || v->r == 47)){
            int group = v->r == 47;
            min_y[group] = fmin(min_y[group], v->y);
            max_y[group] = fmax(max_y[group], v->y);
        }
    }

    double small = max_y[1] - min_y[1], large = max_y[0] - min_y[0];
    assert(small > 1 && fabs(large - 4 * small) <= 6);
}

/*========================================================================*/

static void test_chart_geometry(s_w95 *ctx){
    s_w95_series series = {.label = "Samples"};
    const double x[] = {-1, 1, 0, 0, NAN}, y[] = {0, 0, -1, 1, 1};
    charts_begin(ctx, "Ellipse");
    assert(!w95_plot_confidence_ellipse(ctx, series, w95_xy(x, y, 1), .95, true));
    assert(w95_plot_confidence_ellipse(ctx, series, w95_xy(x, y, 5), 1 - exp(-.75), true));
    charts_end(ctx);
    s_w95_range xr = w95_plot_range(ctx, false, 0), yr = w95_plot_range(ctx, true, 0);
    assert(xr.min <= -1 && xr.max >= 1 && xr.max < 1.2 && fabs(xr.max - yr.max) < 1e-12);

    charts_begin(ctx, "Quarter sector");
    assert(w95_plot_polar_bars(ctx, series, w95_xy((double[]){0}, (double[]){2}, 1), acos(-1.0) / 2, 1));
    charts_end(ctx);
    xr = w95_plot_range(ctx, false, 0);
    yr = w95_plot_range(ctx, true, 0);
    assert(xr.min > .4 && xr.min <= sqrt(.5) && xr.max >= 3);
    assert(yr.max >= 3 * sqrt(.5) && yr.max < 2.5);

    charts_begin(ctx, "Event timings");
    assert(w95_plot_events(ctx, series, w95_values(x, 5), 2, 1, false));
    assert(w95_plot_broken_bars(ctx, (s_w95_series){.label = "Durations"}, w95_xy((double[]){1, 2}, (double[]){4, -1}, 2), 5, 2, false));
    charts_end(ctx);
    assert(w95_plot_metrics(ctx).visible == 5);
    assert(w95_plot_range(ctx, false, 0).max >= 5 && w95_plot_range(ctx, true, 0).max >= 6);

    charts_begin(ctx, "Ring rollback");
    s_w95_series slices[] = {{.label = "First"}, {.label = "Second"}};
    s_w95_ring rings[] = {{slices, w95_values(y, 1)}, {NULL, w95_values(y, 1)}};
    assert(!w95_plot_nested_donut(ctx, rings, 2, (s_w95_point){0}, .3, 1, 0));
    assert(!w95_plot_is_visible(ctx, "First"));
    assert(w95_plot_packed_bubbles(ctx, slices, w95_values((double[]){4, 1}, 2), .2));
    charts_end(ctx);
    assert(w95_plot_metrics(ctx).visible == 2);
}

/*========================================================================*/

void test_plot_charts(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_projections(ctx);
    test_graticule_labels(ctx);
    test_stacks_and_flows(ctx);
    test_chart_geometry(ctx);
    w95_destroy(ctx);
}
