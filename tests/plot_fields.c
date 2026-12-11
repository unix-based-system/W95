#include "../w95.h"
#include <assert.h>
#include <float.h>
#include <math.h>

/*========================================================================*/

static void field_test_begin(s_w95 *ctx, const char *name, s_w95_range x, s_w95_range y){
    w95_begin_frame(ctx, 600, 360, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 560, .policy = W95_SIZE_FIXED}, .y = {.preferred = 320, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, name, W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT));
    w95_plot_axis(ctx, false, 0, (s_w95_axis){.range = x, .flags = W95_AXIS_MANUAL});
    w95_plot_axis(ctx, true, 0, (s_w95_axis){.range = y, .flags = W95_AXIS_MANUAL});
}

/*========================================================================*/

static s_w95_plot_metrics field_test_end(s_w95 *ctx){
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return w95_plot_metrics(ctx);
}

/*========================================================================*/

static s_w95_range field_test_extent(s_w95 *ctx, s_w95_color color, bool vertical, size_t *count){
    s_w95_draw_data draw = w95_draw_data(ctx);
    s_w95_range r = {DBL_MAX, -DBL_MAX};
    *count = 0;

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = draw.vertices + i;
        assert(isfinite(v->x) && isfinite(v->y));

        if(v->r == (color >> 24) && v->g == ((color >> 16) & 255) && v->b == ((color >> 8) & 255) && v->a == (color & 255)){
            double a = vertical ? v->y : v->x;
            r.min = fmin(r.min, a);
            r.max = fmax(r.max, a);
            ++*count;
        }
    }

    return r;
}

/*========================================================================*/

static void field_test_geometry(s_w95 *ctx){
    double x[] = {0, 2, 0, 2}, y[] = {0, 0, 1, 1}, values[] = {0, 2, 0, 2};
    double rect_x[] = {0, 2}, rect_y[] = {0, 1}, bands[] = {.5, 1.5};
    uint32_t indices[] = {0, 1, 3, 0, 3, 2, 0, 1, 9, 0, 0, 1};
    const s_w95_color line = W95_RGBA(33, 99, 77, 255), fill = W95_RGBA(34, 98, 78, 255);
    s_w95_series s = {.label = "Field", .color = line, .thickness = 2, .opacity = .5f};
    s_w95_range xr = {-.2, 2.2}, yr = {-.2, 1.2};
    s_w95_tri_mesh mesh = {w95_xy(x, y, 4), indices, 4};
    s_w95_field_grid rect = {.rows = 2, .cols = 2, .x = w95_values(rect_x, 2), .y = w95_values(rect_y, 2)};
    s_w95_field_grid curved = {.rows = 2, .cols = 2, .x = w95_values(x, 4), .y = w95_values(y, 4), .curvilinear = true};
    s_w95_values z = w95_values(values, 4);
    s_w95_colormap old = w95_plot_style(ctx)->colormap;
    w95_plot_style(ctx)->colormap = (s_w95_colormap){&fill, 1, false};

    for(int kind = 0; kind < 4; ++kind){
        bool filled = kind % 2 != 0, triangles = kind >= 2;
        s_w95_values levels = w95_values(bands, filled ? 2 : 1);
        field_test_begin(ctx, "Interpolation", xr, yr);

        if(triangles){
            assert(w95_plot_tricontour(ctx, s, mesh, z, levels, filled));
        }else{
            assert(w95_plot_contour(ctx, s, rect, z, levels, filled));
        }

        assert(field_test_end(ctx).visible == (triangles ? 2u : 1u));
        double left, right, unused;
        assert(w95_plot_pixels(ctx, (s_w95_point){.5, 0}, &left, &unused));
        assert(w95_plot_pixels(ctx, (s_w95_point){1.5, 0}, &right, &unused));
        size_t count;
        s_w95_range extent = field_test_extent(ctx, filled ? (fill & ~255u) | 127 : line, false, &count);
        assert(count && fabs(extent.min - left) < 2 && fabs(extent.max - (filled ? right : left)) < 2);
    }

    for(int k = 0; k < 4; ++k){
        field_test_begin(ctx, "Mesh coloring", xr, yr);

        if(k == 0){
            assert(w95_plot_quadmesh(ctx, s, curved, w95_values(bands, 1), (s_w95_range){0}, true));
        }else if(k == 1){
            assert(w95_plot_triplot(ctx, s, mesh));
        }else{
            assert(w95_plot_tripcolor(ctx, s, mesh, z, k == 2, (s_w95_range){0, 2}, false));
        }

        assert(field_test_end(ctx).visible == (k == 0 ? 1u : 2u));
        size_t count;
        field_test_extent(ctx, k == 1 ? line : (fill & ~255u) | 127, false, &count);
        assert(count);
    }

    double missing[] = {1, NAN, 0, 2};
    field_test_begin(ctx, "Missing cell", xr, yr);
    assert(w95_plot_contour(ctx, s, rect, w95_values(missing, 4), w95_values(bands, 2), true));
    assert(field_test_end(ctx).visible == 0);
    w95_plot_style(ctx)->colormap = old;
}

/*========================================================================*/

static void field_test_saddle(s_w95 *ctx){
    double saddle[] = {DBL_MAX, -DBL_MAX, -DBL_MAX, DBL_MAX}, level = .5 * DBL_MAX;
    s_w95_field_grid grid = {.cols = 2, .rows = 2};
    s_w95_series s = {.label = "Saddle", .color = W95_RGBA(46, 113, 69, 255), .thickness = 1};
    s_w95_range r = {-.1, 1.1};
    field_test_begin(ctx, "Alternating cell", r, r);
    assert(w95_plot_contour(ctx, s, grid, w95_values(saddle, 4), w95_values(&level, 1), false));
    assert(field_test_end(ctx).visible == 1);

    s_w95_draw_data draw = w95_draw_data(ctx);
    size_t southwest = 0, northeast = 0;

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = draw.vertices + i;

        if(v->r == 46 && v->g == 113 && v->b == 69){
            s_w95_point p;
            assert(w95_plot_coords(ctx, v->x, v->y, &p));

            if(p.x < .27 && p.y < .27){
                ++southwest;
            }else{
                assert(p.x > .73 && p.y > .73);
                ++northeast;
            }
        }
    }

    assert(southwest && northeast);
    double flat[] = {1, 1, 1, 1}, levels[] = {0, 1, 2};
    const s_w95_color palette[] = {W95_RGBA(23, 45, 70, 255), W95_RGBA(96, 29, 66, 255)};
    s_w95_colormap old = w95_plot_style(ctx)->colormap;
    w95_plot_style(ctx)->colormap = (s_w95_colormap){palette, 2, false};
    field_test_begin(ctx, "Plateau", r, r);
    assert(w95_plot_contour(ctx, s, grid, w95_values(flat, 4), w95_values(levels, 3), true));
    assert(field_test_end(ctx).visible == 1);
    size_t first, second;
    field_test_extent(ctx, palette[0], false, &first);
    field_test_extent(ctx, palette[1], false, &second);
    assert(first == 0 && second > 0);
    w95_plot_style(ctx)->colormap = old;
}

/*========================================================================*/

static void field_test_vectors(s_w95 *ctx){
    double y[] = {.5}, u[] = {1, 1, 1, 1, 1, 1}, v[] = {0, 0, 0, 0, 0, 0};
    double x[] = {1}, axis[] = {0, .4, 2};
    s_w95_field_grid grid = {.cols = 3, .rows = 2, .x = w95_values(axis, 3)};
    s_w95_series s = {.label = "Flow", .color = W95_RGBA(53, 117, 92, 255), .thickness = 2};
    s_w95_xy seed = w95_xy(x, y, 1);
    s_w95_range xr = {-.3, 2.3}, yr = {-.2, 1.2};
    size_t count;
    double left, right, center, unused;

    field_test_begin(ctx, "Uniform field", xr, yr);
    assert(w95_plot_streamlines(ctx, s, grid, w95_values(u, 6), w95_values(v, 6), seed, 10, SIZE_MAX, true));
    s_w95_plot_metrics metrics = field_test_end(ctx);
    assert(metrics.visible == 3 && metrics.processed < 10);
    assert(w95_plot_pixels(ctx, (s_w95_point){0, .5}, &left, &center));
    assert(w95_plot_pixels(ctx, (s_w95_point){2, .5}, &right, &unused));
    s_w95_range extent = field_test_extent(ctx, s.color, false, &count);
    assert(count && fabs(extent.min - left) < 2 && fabs(extent.max - right) < 2);
    extent = field_test_extent(ctx, s.color, true, &count);
    assert(fabs(extent.min - center) < 2 && fabs(extent.max - center) < 2);

    double vectors[] = {0, 5, 10, 50, NAN};
    double ox[] = {.2, .6, 1, 1.4, 1.8}, oy[] = {.5, .5, .5, .5, .5};
    field_test_begin(ctx, "Wind", xr, yr);
    assert(w95_plot_barbs(ctx, s, w95_xy(ox, oy, 5), w95_values(vectors, 5), w95_values(v, 5), 28));
    assert(field_test_end(ctx).visible == 4);

    field_test_begin(ctx, "Arrow", xr, yr);
    assert(w95_plot_quiver(ctx, s, seed, w95_values(u, 1), w95_values(v, 1), .5));
    assert(field_test_end(ctx).visible == 1);
    assert(w95_plot_pixels(ctx, (s_w95_point){1.5, .5}, &right, &unused));
    extent = field_test_extent(ctx, s.color, false, &count);
    assert(count && fabs(extent.max - right) < 2);

    u[1] = NAN;
    field_test_begin(ctx, "Masked trajectory", xr, yr);
    assert(w95_plot_streamlines(ctx, s, grid, w95_values(u, 6), w95_values(v, 6), seed, .1, 100, true));
    assert(field_test_end(ctx).visible == 0);

    field_test_begin(ctx, "Invalid fields", xr, yr);
    axis[1] = axis[0];
    assert(!w95_plot_streamlines(ctx, s, grid, w95_values(u, 6), w95_values(v, 6), seed, 1, 5, true));
    assert(!w95_plot_contour(ctx, s, grid, w95_values(u, 6), w95_values(v, 3), false));
    assert(!w95_plot_barbs(ctx, s, seed, w95_values(u, 1), w95_values(v, 1), INFINITY));
    assert(!w95_plot_quiver(ctx, s, seed, (s_w95_values){0}, w95_values(v, 1), 1));
    grid.rows = SIZE_MAX;
    assert(!w95_plot_quadmesh(ctx, s, grid, w95_values(u, 6), (s_w95_range){0}, false));
    field_test_end(ctx);
}

/*========================================================================*/

void test_plot_fields(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    field_test_geometry(ctx);
    field_test_saddle(ctx);
    field_test_vectors(ctx);
    w95_destroy(ctx);
}
