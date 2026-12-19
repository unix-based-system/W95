#include "../w95.h"
#include <assert.h>
#include <math.h>

/*========================================================================*/

static void spatial_begin(s_w95 *ctx, const char *label, bool manual){
    w95_begin_frame(ctx, 420, 320, NULL);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 410, .policy = W95_SIZE_FIXED}, .y = {.preferred = 310, .policy = W95_SIZE_FIXED}});
    assert(w95_plot_begin(ctx, label, W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT));

    if(manual){
        s_w95_axis axis = {.range = {-1, 2}, .flags = W95_AXIS_MANUAL};
        w95_plot_axis(ctx, false, 0, axis);
        w95_plot_axis(ctx, true, 0, axis);
    }
}

/*========================================================================*/

static s_w95_plot_metrics spatial_end(s_w95 *ctx){
    w95_plot_end(ctx);
    s_w95_plot_metrics metrics = w95_plot_metrics(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return metrics;
}

/*========================================================================*/

static void spatial_depth(s_w95 *ctx){
    const s_w95_color near_color = W95_RGBA(99, 233, 81, 255), far_color = W95_RGBA(14, 33, 248, 255);
    const s_w95_point3 points[] = {{0, -1, 0}, {0, 1, 0}};
    s_w95_spatial_layer layers[] = {
        {.kind = W95_3D_SCATTER, .points = points, .count = 1, .color = near_color},
        {.kind = W95_3D_SCATTER, .points = points + 1, .count = 1, .color = far_color}
    };

    for(int reverse = 0; reverse < 2; ++reverse){
        s_w95_camera3 camera = {.azimuth = reverse ? acos(-1.0) : 0.0};
        s_w95_color first = reverse ? near_color : far_color;
        s_w95_color last = reverse ? far_color : near_color;
        spatial_begin(ctx, "Depth", true);
        assert(w95_plot_spatial(ctx, (s_w95_series){.label = "Points", .marker = W95_MARKER_SQUARE}, camera, layers, 2));
        s_w95_plot_metrics m = spatial_end(ctx);
        assert(m.processed == 2 && m.visible == 2);
        s_w95_draw_data draw = w95_draw_data(ctx);
        bool seen_first = false, seen_last = false;

        for(size_t i = 0; i < draw.vertex_count; ++i){
            const s_w95_vertex *v = &draw.vertices[i];
            s_w95_color color = W95_RGBA(v->r, v->g, v->b, v->a);

            if(color == first){
                assert(!seen_last);
                seen_first = true;
            }else if(color == last){
                assert(seen_first);
                seen_last = true;
            }
        }

        assert(seen_first && seen_last);
    }
}

/*========================================================================*/

static double spatial_box_hit(s_w95_point3 tip, s_w95_point3 size, double base, const double origin[3], const double direction[3]){
    const double low[] = {tip.x - .5 * size.x, tip.y - .5 * size.y, fmin(base, tip.z)};
    const double high[] = {tip.x + .5 * size.x, tip.y + .5 * size.y, fmax(base, tip.z)};
    double enter = -INFINITY, leave = INFINITY;

    for(int k = 0; k < 3; ++k){
        if(fabs(direction[k]) < 1e-14){
            if(origin[k] <= low[k] || origin[k] >= high[k]){
                return -INFINITY;
            }
        }else{
            double a = (low[k] - origin[k]) / direction[k], b = (high[k] - origin[k]) / direction[k];
            enter = fmax(enter, fmin(a, b));
            leave = fmin(leave, fmax(a, b));
        }
    }

    return leave > enter + 1e-7 ? leave : -INFINITY;
}

/*========================================================================*/

static int spatial_column_ink(s_w95_draw_data draw, const s_w95_color *colors, int count, double x, double y){
    for(size_t i = draw.index_count; i; i -= 3){
        const s_w95_vertex *v[3] = {&draw.vertices[draw.indices[i - 3]], &draw.vertices[draw.indices[i - 2]], &draw.vertices[draw.indices[i - 1]]};
        unsigned pattern = (v[0]->r ? 4u : 0u) | (v[0]->g ? 2u : 0u) | (v[0]->b ? 1u : 0u);

        if(!pattern || pattern == 7){
            continue;
        }

        bool neg = false, pos = false;

        for(int j = 0; j < 3; ++j){
            const s_w95_vertex *a = v[j], *b = v[(j + 1) % 3];
            double side = (b->x - a->x) * (y - a->y) - (b->y - a->y) * (x - a->x);
            neg |= side < 0;
            pos |= side > 0;
        }

        if(pos == neg){
            continue;
        }

        for(int j = 0; j < count; ++j){
            s_w95_color c = colors[j];

            if(pattern == (((c >> 24) ? 4u : 0u) | (((c >> 16) & 255u) ? 2u : 0u) | (((c >> 8) & 255u) ? 1u : 0u))){
                return j;
            }
        }
    }

    return -1;
}

/*========================================================================*/

//<----- compare the topmost emitted triangle with the nearest intersection of a ray and the boxes.
static void spatial_columns(s_w95 *ctx){
    const s_w95_point3 tips[] = {{-.5, -.5, 2.8}, {-.5, .5, .35}, {.5, -.5, -1.7}, {.5, .5, 1.8}};
    const s_w95_point3 sizes[] = {{.92, .95, 0}, {.8, .97, 0}, {.98, .83, 0}, {.86, .89, 0}};
    const s_w95_color colors[] = {0xef0000ffu, 0x00d000ffu, 0x0000f3ffu, 0xdbb100ffu};
    const double bases[] = {-.45, -.85, .3, -.65};
    s_w95_spatial_layer layers[4];
    int overlaps = 0;

    for(int k = 0; k < 4; ++k){
        layers[3 - k] = (s_w95_spatial_layer){.kind = W95_3D_BARS, .points = &tips[k], .count = 1, .size = sizes[k], .baseline = bases[k], .color = colors[k]};
    }

    const double elevations[] = {-1.23, -.68, 0, .68, 1.23};

    for(int orbit = 0; orbit < 40; ++orbit){
        double el = elevations[orbit / 8];
        double az = (orbit % 8) * acos(-1.0) / 4.0 + (fabs(el) > 1.0 ? .19 : 0);
        double ca = cos(az), sa = sin(az), ce = cos(el), se = sin(el);
        const double direction[] = {ce * sa, -ce * ca, se};
        spatial_begin(ctx, "Column occlusion", true);
        s_w95_axis axis = {.range = {-3, 3}, .flags = W95_AXIS_MANUAL};
        w95_plot_axis(ctx, false, 0, axis);
        w95_plot_axis(ctx, true, 0, axis);
        assert(w95_plot_spatial(ctx, (s_w95_series){.label = "Columns"}, (s_w95_camera3){.azimuth = az, .elevation = el}, layers, 4));
        spatial_end(ctx);
        s_w95_draw_data draw = w95_draw_data(ctx);

        for(int row = 0; row < 38; ++row){
            for(int col = 0; col < 27; ++col){
                double x = -1.44 + .109 * col, y = -1.84 + .121 * row;
                const double origin[] = {ca * x - se * sa * y, sa * x + se * ca * y, ce * y};
                double nearest = -INFINITY;
                int hits = 0, expected = -1;

                for(int k = 0; k < 4; ++k){
                    double depth = spatial_box_hit(tips[k], sizes[k], bases[k], origin, direction);

                    if(isfinite(depth)){
                        ++hits;

                        if(depth > nearest){
                            nearest = depth;
                            expected = k;
                        }
                    }
                }

                if(hits >= 2){
                    double px, py;
                    assert(w95_plot_pixels(ctx, (s_w95_point){x, y}, &px, &py));
                    assert(spatial_column_ink(draw, colors, 4, px, py) == expected);
                    ++overlaps;
                }
            }
        }
    }

    assert(overlaps > 500);
}

/*========================================================================*/

static void spatial_partitioned_arrow(s_w95 *ctx){
    const s_w95_point3 tail = {-1.3, 1.8, 1.3}, vector = {2.6, -3.6, 0};
    const s_w95_point3 tips[] = {{.1, -.65, .25}, {-.2, .65, .4}};
    const s_w95_color ink = 0xd000edffu;
    const s_w95_spatial_layer layers[] = {
        {.kind = W95_3D_ARROWS, .points = &tail, .vectors = &vector, .count = 1, .color = ink},
        {.kind = W95_3D_BARS, .points = tips, .count = 2, .size = {.5, .5, 0}, .color = 0x00a000ffu}
    };
    bool reference[17][420];

    for(int pattern = W95_PATTERN_DASH; pattern <= W95_PATTERN_DOT; ++pattern){
        for(int bars = 0; bars <= 1; ++bars){
            spatial_begin(ctx, "Split shaft", true);
            s_w95_axis axis = {.range = {-2, 2}, .flags = W95_AXIS_MANUAL};
            w95_plot_axis(ctx, false, 0, axis);
            w95_plot_axis(ctx, true, 0, axis);
            s_w95_series series = {.label = "Arrows", .pattern = pattern, .thickness = 2, .marker_size = 9};
            assert(w95_plot_spatial(ctx, series, (s_w95_camera3){0}, layers, 1u + (size_t)bars));
            spatial_end(ctx);
            s_w95_draw_data draw = w95_draw_data(ctx);
            double center_x, center_y;
            assert(w95_plot_pixels(ctx, (s_w95_point){0, tail.z}, &center_x, &center_y));
            int marked = 0;

            for(int y = 0; y < 17; ++y){
                for(int x = 0; x < 420; ++x){
                    bool covered = spatial_column_ink(draw, &ink, 1, x + .21, center_y + y - 8.37) == 0;

                    if(bars){
                        assert(covered == reference[y][x]);
                    }else{
                        reference[y][x] = covered;
                    }

                    marked += covered;
                }
            }

            assert(marked > 50);
        }
    }
}

/*========================================================================*/

static void spatial_shapes(s_w95 *ctx){
    const s_w95_point3 p[] = {{0, 0, 0}, {0.4, 0.2, 0.6}, {NAN, 1, 1}, {0.6, 0, 0.2}, {1, 0.5, 1}};
    const s_w95_point3 dir[] = {{0.5, 0.1, 0.3}, {0.1, -0.5, 0.3}};
    const s_w95_camera3 camera = {.azimuth = 0.6, .elevation = 0.5};
    s_w95_series series = {.label = "XYZ", .marker = W95_MARKER_DIAMOND};
    s_w95_spatial_layer layers[] = {
        {.kind = W95_3D_LINE, .points = p, .count = 5},
        {.kind = W95_3D_STEMS, .points = p, .count = 2, .baseline = -0.5},
        {.kind = W95_3D_ARROWS, .points = p, .vectors = dir, .count = 2},
        {.kind = W95_3D_VOXELS, .points = p, .count = 2, .size = {0.2, 0.2, 0.2}}
    };
    spatial_begin(ctx, "Shapes", true);
    assert(w95_plot_spatial(ctx, series, camera, layers, 4));
    s_w95_plot_metrics m = spatial_end(ctx);
    assert(m.processed == 11 && m.visible == 2 + 4 + 2 + 12);
    const s_w95_point3 single[] = {{8, 0, 12}};
    s_w95_spatial_layer box = {.kind = W95_3D_BARS, .points = single, .count = 1, .baseline = -5, .size = {4, 3, 0}};
    spatial_begin(ctx, "Fit", false);
    assert(w95_plot_spatial(ctx, series, (s_w95_camera3){0}, &box, 1));
    m = spatial_end(ctx);
    assert(m.visible == 2 && m.processed == 1);
    s_w95_range x = w95_plot_range(ctx, false, 0), y = w95_plot_range(ctx, true, 0);
    assert(x.min <= 6 && x.max >= 10 && y.min <= -5 && y.max >= 12);
}

/*========================================================================*/

static void spatial_grid(s_w95 *ctx){
    const s_w95_point3 grid[] = {{0, 0, 0}, {1, 0, 1}, {0, 1, 0}, {1, 1, 1}};
    const s_w95_camera3 top = {.elevation = acos(-1.0) / 2.0};
    const s_w95_series series = {.label = "Elevation", .color = 0x983f5bffu};
    const double cuts[] = {0.25, 0.75};
    s_w95_spatial_layer layer = {.points = grid, .count = 4, .rows = 2, .cols = 2, .levels = cuts, .level_count = 2};
    static const s_w95_color palette[] = {0x031747ffu, 0x2a899fffu, 0xe7d24effu};
    w95_plot_style(ctx)->colormap = (s_w95_colormap){palette, 3, true};

    for(int kind = W95_3D_WIREFRAME; kind <= W95_3D_BANDS; ++kind){
        spatial_begin(ctx, "Height grid", true);
        layer.kind = (e_w95_spatial_kind)kind;
        assert(w95_plot_spatial(ctx, series, top, &layer, 1));
        s_w95_plot_metrics m = spatial_end(ctx);
        assert(m.processed == 4);

        if(kind != W95_3D_BANDS){
            assert(m.visible == (kind == W95_3D_SURFACE ? 2u : 4u));
        }else{
            double x0, y0, x1, y1;
            assert(w95_plot_pixels(ctx, (s_w95_point){0, 0}, &x0, &y0));
            assert(w95_plot_pixels(ctx, (s_w95_point){1, 1}, &x1, &y1));
            double area[3] = {0};
            s_w95_draw_data draw = w95_draw_data(ctx);

            for(size_t i = 0; i < draw.index_count; i += 3){
                const s_w95_vertex *a = &draw.vertices[draw.indices[i]];
                const s_w95_vertex *b = &draw.vertices[draw.indices[i + 1]];
                const s_w95_vertex *c = &draw.vertices[draw.indices[i + 2]];
                s_w95_color ink = W95_RGBA(a->r, a->g, a->b, a->a);

                for(int j = 0; j < 3; ++j){
                    if(ink == palette[j]){
                        area[j] += 0.5 * fabs((b->x - a->x) * (c->y - a->y) - (b->y - a->y) * (c->x - a->x));
                    }
                }
            }

            double full = fabs((x1 - x0) * (y1 - y0));
            assert(fabs(area[0] / full - 0.25) < 0.001);
            assert(fabs(area[1] / full - 0.5) < 0.001);
            assert(fabs(area[2] / full - 0.25) < 0.001);
        }
    }

    spatial_begin(ctx, "Invalid", true);
    layer.rows = SIZE_MAX;
    assert(!w95_plot_spatial(ctx, series, top, &layer, 1));
    layer.rows = 2;
    layer.levels = (double[]){1, 1};
    assert(!w95_plot_spatial(ctx, series, top, &layer, 1));
    layer.kind = W95_3D_ARROWS;
    assert(!w95_plot_spatial(ctx, series, top, &layer, 1));
    spatial_end(ctx);
}

/*========================================================================*/

static void spatial_indexed(s_w95 *ctx){
    const s_w95_point3 points[] = {{0, 0, 0}, {1.5, 0, .7}, {.8, 1, .4}, {-.4, .3, -.4}, {NAN, 1, 0}, {10, 10, 10}};
    const uint32_t indices[] = {0, 1, 2, 0, 2, 3, 0, 2, 4, 0, 99, 2, 0, 1, 1};
    const s_w95_camera3 camera = {.elevation = acos(-1.0) / 2};
    const s_w95_series series = {.label = "Irregular mesh"};
    const double level = .25;
    const size_t visible[] = {5, 2, 2, 6};

    for(int kind = W95_3D_WIREFRAME; kind <= W95_3D_BANDS; ++kind){
        s_w95_spatial_layer layer = {.kind = (e_w95_spatial_kind)kind, .points = points, .count = 6, .indices = indices,
            .triangles = 5, .levels = &level, .level_count = 1};
        spatial_begin(ctx, "Indexed", false);
        assert(w95_plot_spatial(ctx, series, camera, &layer, 1));
        layer = (s_w95_spatial_layer){0};
        s_w95_plot_metrics m = spatial_end(ctx);
        assert(m.processed == 5 && m.visible == visible[kind - W95_3D_WIREFRAME]);
        assert(w95_plot_range(ctx, false, 0).max < 3.0);
    }

    s_w95_spatial_layer bad = {.kind = W95_3D_SURFACE, .points = points, .count = 6, .triangles = 3};
    spatial_begin(ctx, "Invalid indices", false);
    assert(!w95_plot_spatial(ctx, series, camera, &bad, 1));
    bad.indices = indices;
    bad.triangles = SIZE_MAX;
    assert(!w95_plot_spatial(ctx, series, camera, &bad, 1));
    spatial_end(ctx);
}

/*========================================================================*/

static void spatial_raster(void){
    enum{
        SIDE = 16,
        N = SIDE * SIDE
    };

    double depth[N];
    uint8_t rgba[N * 4];
    uint32_t ids[N];
    s_w95_raster3 raster = {SIDE, SIDE, rgba, depth, ids};
    const s_w95_point3 a = {-8, -8, -16}, b = {32, -8, 24}, c = {-8, 32, -16};
    const s_w95_point3 d = {-8, -8, 0}, e = {32, -8, 0}, f = {-8, 32, 0};

    for(int reverse = 0; reverse < 2; ++reverse){
        assert(w95_raster3_clear(&raster, W95_RGBA(1, 2, 3, 4)));

        if(reverse){
            w95_raster3_triangle(&raster, d, e, f, W95_COLOR_RED, 1u);
        }

        w95_raster3_triangle(&raster, a, c, b, W95_COLOR_BLUE, 2u);

        if(!reverse){
            w95_raster3_triangle(&raster, d, e, f, W95_COLOR_RED, 1u);
        }

        for(int x = 0; x < SIDE; ++x){
            assert(w95_raster3_pick(&raster, x, 2) == (x < 8 ? 1u : 2u));
            assert(fabs(depth[2 * SIDE + x] - fmax(0.0, x - 7.5)) < 1e-10);
        }

        assert(rgba[0] == (W95_COLOR_RED >> 24) && rgba[4 * 13 + 2] == ((W95_COLOR_BLUE >> 8) & 255u));
        assert(!w95_raster3_pick(&raster, 15, 15));
        assert(!w95_raster3_pick(&raster, 16, 0));
        assert(!w95_raster3_pick(&raster, 0, -1));
        w95_raster3_line(&raster, (s_w95_point3){-1e9, 2, 2}, (s_w95_point3){1e9, 2, 2}, W95_COLOR_YELLOW, 3u);
        assert(w95_raster3_pick(&raster, 0, 2) == 3u && w95_raster3_pick(&raster, 11, 2) == 2u);
        w95_raster3_line(&raster, (s_w95_point3){11, 2, 4}, (s_w95_point3){11, 2, 10}, W95_COLOR_YELLOW, 4u);
        assert(w95_raster3_pick(&raster, 11, 2) == 4u && depth[2 * SIDE + 11] == 10.0);
    }

    assert(w95_raster3_clear(&raster, 0u));
    w95_raster3_triangle(&raster, a, a, b, W95_COLOR_YELLOW, 1u);
    w95_raster3_triangle(&raster, (s_w95_point3){NAN, 1, 2}, b, c, W95_COLOR_YELLOW, 1u);
    w95_raster3_line(&raster, (s_w95_point3){0, INFINITY, 0}, c, W95_COLOR_BLUE, 1u);
    w95_raster3_triangle(&raster, a, b, c, W95_RGBA(10, 20, 30, 128), 2u);
    int covered = 0;

    for(int i = 0; i < SIDE; ++i){
        assert(ids[i] != 1u);
        covered += ids[i] == 2u;
    }

    assert(covered == SIDE / 2);
    raster.ids = NULL;
    assert(w95_raster3_clear(&raster, 0u));
    w95_raster3_triangle(&raster, a, b, c, W95_COLOR_GREEN, 1u);
    assert(!w95_raster3_pick(&raster, 0, 0));
    raster.width = -1;
    assert(!w95_raster3_clear(&raster, 0u));
}

/*========================================================================*/

static void spatial_viewport(s_w95 *ctx){
    for(int frame = 0; frame < 5; ++frame){
        s_w95_input input = {.mx = frame == 3 ? 280 : 120, .my = 110, .wheel_y = 2};
        input.pressed[0] = frame == 2;
        input.down[0] = frame == 2 || frame == 3;
        input.released[0] = frame == 4;
        w95_begin_frame(ctx, 360, 240, &input);

        for(int i = 0; i < 2; ++i){
            bool open = true;
            const char *title = i ? "Front" : "Back";
            assert(w95_begin_window(ctx, title, (s_w95_rect){20 + 40 * i, 20, 180, 160}, &open, W95_WINDOW_DEFAULT));
            s_w95_viewport view = w95_viewport(ctx, "Scene", true);

            if(frame >= 2){
                assert(view.action.hovered == (i && frame != 3));
                assert(view.wheel == (i && frame != 3 ? 2 : 0));
                assert(view.action.held == (i && frame < 4));
                assert(view.action.released == (i && frame == 4));
            }

            w95_end_window(ctx);
        }

        assert(w95_input(ctx)->wheel_y == (frame == 3 ? 2 : 0) || frame < 2);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }
}

/*========================================================================*/

void test_plot_spatial(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    s_w95_camera3 camera = {.target = {1, 2, 3}};
    s_w95_point p;
    double depth;
    assert(w95_project3(camera, (s_w95_point3){3, 5, 7}, &p, &depth));
    assert(p.x == 2 && p.y == 4 && depth == -3);
    assert(!w95_project3(camera, (s_w95_point3){NAN, 0, 0}, &p, NULL));
    spatial_depth(ctx);
    spatial_shapes(ctx);
    spatial_columns(ctx);
    spatial_partitioned_arrow(ctx);
    spatial_grid(ctx);
    spatial_indexed(ctx);
    spatial_raster();
    spatial_viewport(ctx);
    w95_destroy(ctx);
}
