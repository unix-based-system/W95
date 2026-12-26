#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <float.h>
#include <math.h>

/*========================================================================*/

static void test_scales(void){
    //<----- exercise every channel through the public scale, including alpha and reversed ramps.
    s_w95_color ramp[2];
    s_w95_color_scale gradient = {.map = {ramp, 2, false}, .range = {0, 512}};

    for(unsigned i = 0; i < 256; ++i){
        ramp[0] = W95_RGBA(i, 255 - i, i / 2, 1);
        ramp[1] = W95_RGBA(255 - i, i, 255, 254);

        for(unsigned j = 0; j <= 512; ++j){
            s_w95_color expected = 0;
            gradient.reversed = (i & 1u) != 0;
            unsigned step = gradient.reversed ? 512 - j : j;

            for(int shift = 0; shift < 32; shift += 8){
                unsigned a = (ramp[0] >> shift) & 255u;
                unsigned b = (ramp[1] >> shift) & 255u;
                expected |= ((a * (512 - step) + b * step + 256) / 512) << shift;
            }

            assert(w95_color_value(&gradient, j) == expected);
        }
    }

    for(int i = 0; i < W95_MAP_COUNT; ++i){
        s_w95_color_scale scale = {.map = w95_colormap(i), .range = {0, 100}};
        assert(scale.map.colors && scale.map.count > 1);
        assert(w95_color_value(&scale, -1) == scale.map.colors[0]);
        assert(w95_color_value(&scale, 101) == scale.map.colors[scale.map.count - 1]);
        scale.reversed = true;
        assert(w95_color_value(&scale, 100) == scale.map.colors[0]);
        assert(w95_color_value(&scale, 0) == scale.map.colors[scale.map.count - 1]);

        if(i == W95_MAP_CYCLIC){
            assert(w95_color_value(&scale, 0) == w95_color_value(&scale, 100));
        }
    }

    const s_w95_color stops[] = {0x00102000u, 0x8090a0ffu};
    s_w95_color_scale scale = {.map = {stops, 2, false}, .range = {-DBL_MAX, DBL_MAX}, .invalid = 1u, .under = 2u, .over = 3u};
    assert(w95_color_value(&scale, 0) == 0x40506080u);
    assert(w95_color_value(&scale, NAN) == 1u);
    assert(w95_color_value(&scale, INFINITY) == 1u);
    assert(w95_color_value(NULL, 0) == 0);
    scale.map.discrete = true;
    assert(w95_color_value(&scale, 0) == stops[1]);
    scale.map.discrete = false;
    scale.logarithmic = true;
    assert(w95_color_value(&scale, 1) == 1u);

    const double values[] = {NAN, -1, 0, 1, 10, INFINITY, 100};
    assert(w95_color_range(&scale, w95_values(values, 7)));
    assert(scale.range.min == 1 && scale.range.max == 100);
    assert(w95_color_value(&scale, 10) == 0x40506080u);
    assert(w95_color_value(&scale, -1) == 1u);
    assert(w95_color_value(&scale, .1) == 2u);
    assert(w95_color_value(&scale, 101) == 3u);
    scale.discard_outside = true;
    assert(w95_color_value(&scale, .1) == 0 && w95_color_value(&scale, 101) == 0);
    assert(!w95_color_range(&scale, w95_values(values, 3)));
    assert(!w95_color_range(&scale, w95_values(values, 0)));
    assert(scale.range.min == 1 && scale.range.max == 100);
    assert(w95_color_range(&scale, w95_values(values + 4, 1)));
    assert(scale.range.min == 10 && scale.range.max == 10);
    assert(w95_color_value(&scale, 10) == 0x40506080u);

    double center = 1e150;
    scale.range = (s_w95_range){nextafter(center, 0), nextafter(center, INFINITY)};
    assert(w95_color_value(&scale, center) == 0x40506080u);
    scale.range = (s_w95_range){1e-300, 1e300};
    assert(w95_color_value(&scale, 1) == 0x40506080u);

    const float strided[] = {2, -500, 4, -500, 8, -500};
    s_w95_values samples = {.data = strided, .count = 2, .offset = 2, .capacity = 3, .stride = 2 * sizeof(float), .type = W95_F32};
    assert(w95_color_range(&scale, samples));
    assert(scale.range.min == 2 && scale.range.max == 8);
}

/*========================================================================*/

static bool has_ink(s_w95 *ctx, s_w95_color ink){
    s_w95_draw_data draw = w95_draw_data(ctx);

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = &draw.vertices[i];

        if(W95_RGBA(v->r, v->g, v->b, v->a) == ink){
            return true;
        }
    }

    return false;
}

/*========================================================================*/

static void test_mapped_series(s_w95 *ctx){
    const s_w95_color stops[] = {0x16385affu, 0x96b8daffu};
    s_w95_color_scale scale = {.map = {stops, 2, false}, .range = {1, 100}, .logarithmic = true, .invalid = 0xc07d41ffu};
    s_w95_color_scale reversed = scale;
    reversed.reversed = true;
    const double values[] = {NAN, 1, 10};
    s_w95_series series = {.label = "mapped", .scale = &scale};
    s_w95_series other = {.label = "reverse", .scale = &reversed};
    w95_begin_frame(ctx, 420, 300, NULL);
    assert(w95_plot_begin(ctx, "maps", W95_PLOT_NO_LEGEND));
    assert(w95_plot_heatmap(ctx, series, w95_values(values, 3), 1, 3, (s_w95_point){0, 0}, (s_w95_point){1, 1}, (s_w95_range){0}, false));
    assert(w95_plot_heatmap(ctx, other, w95_values(values + 1, 1), 1, 1, (s_w95_point){1, 0}, (s_w95_point){2, 1}, (s_w95_range){0}, false));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    assert(has_ink(ctx, scale.invalid) && has_ink(ctx, stops[0]) && has_ink(ctx, stops[1]));
    assert(has_ink(ctx, w95_color_value(&scale, 10)));

    const s_w95_point3 points[] = {{0, 0, 10}, {1, 0, 10}, {0, 1, 10}, {1, 1, 10}};
    s_w95_spatial_layer layer = {.kind = W95_3D_SURFACE, .points = points, .count = 4, .rows = 2, .cols = 2};
    w95_begin_frame(ctx, 420, 300, NULL);
    assert(w95_plot_begin(ctx, "height", W95_PLOT_NO_LEGEND));
    assert(w95_plot_spatial(ctx, series, (s_w95_camera3){.elevation = 1}, &layer, 1));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    assert(has_ink(ctx, w95_color_value(&scale, 10)));
}

/*========================================================================*/

static void test_markers(s_w95 *ctx){
    const double values[] = {0, 1};
    s_w95_series series = {.label = "scatter", .marker_outline = 0xf53049ffu, .marker_fill = 0x854763ffu};

    for(int i = W95_MARKER_CIRCLE; i <= W95_MARKER_AUTO; ++i){
        series.marker = i;
        w95_begin_frame(ctx, 420, 300, NULL);
        assert(w95_plot_begin(ctx, "markers", W95_PLOT_NO_LEGEND));
        assert(w95_plot_series(ctx, W95_SCATTER, series, w95_xy(NULL, values, 2), (s_w95_plot_options){0}));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        assert(has_ink(ctx, series.marker_outline));
        assert(has_ink(ctx, series.marker_fill) == (i < W95_MARKER_CROSS || i == W95_MARKER_AUTO));
    }
}

/*========================================================================*/

static void test_constant_scale(s_w95 *ctx){
    const s_w95_color stops[] = {0x16385affu, 0x96b8daffu};
    s_w95_color_scale scale = {.map = {stops, 2, false}, .range = {5, 5}};
    s_w95_colormap old = w95_plot_style(ctx)->colormap;
    w95_plot_style(ctx)->colormap = scale.map;

    for(int frame = 0; frame < 3; ++frame){
        w95_begin_frame(ctx, 405, 150, NULL);

        if(frame == 0){
            assert(!w95_colorbar(ctx, "pressure", &scale, "Pa"));
        }else{
            w95_color_scale(ctx, "pressure", 5, frame == 1 ? 5 : 10);
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        assert(has_ink(ctx, stops[0]) == (frame == 2));
        assert(has_ink(ctx, stops[1]) == (frame == 2));

        if(frame < 2){
            assert(has_ink(ctx, w95_color_value(&scale, 5)));
        }
    }

    w95_plot_style(ctx)->colormap = old;
}

/*========================================================================*/

static void test_colorbar(s_w95 *ctx){
    s_w95_color_scale scale = {.map = w95_colormap(W95_MAP_CIVIDIS), .range = {1, 100}, .logarithmic = true};
    s_w95_input input = {0};

    for(int frame = 0; frame < 4; ++frame){
        input.wheel_y = frame == 1;
        input.pressed[0] = input.down[0] = frame == 2;
        input.released[0] = frame == 3;
        w95_begin_frame(ctx, 405, 150, &input);
        assert(w95_colorbar(ctx, "pressure", &scale, "Pa") == (frame == 1 || frame == 3));
        s_w95_rect bar = w95_last_rect(ctx);
        input.mx = bar.x + bar.w / 2;
        input.my = bar.y + 4;
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(scale.reversed && scale.range.min > 1 && scale.range.max < 100);
    assert(fabs(log10(scale.range.max / scale.range.min) - 1.6) < 1e-12);
}

/*========================================================================*/

static void observe_legend(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    (void)payload;

    if(!fit){
        bool hovered = w95_plot_legend_hovered(ctx, series->key);
        bool enabled = !(w95_plot_style(ctx)->legend_flags & W95_LEGEND_NO_HIGHLIGHT);
        assert(series->thickness == (hovered && enabled ? 3.0f : 2.0f));
    }
}

/*========================================================================*/

static s_w95_rect legend_frame(s_w95 *ctx, s_w95_input input, unsigned legend_flags, int count){
    s_w95_plot_style *style = w95_plot_style(ctx);
    style->legend_flags = legend_flags;
    style->legend_position = W95_LEGEND_TOP_LEFT;
    style->legend_border = 0x138941ffu;
    style->legend_background = 0xdecbabffu;
    w95_begin_frame(ctx, 500, 300, &input);
    assert(w95_plot_begin(ctx, "legend", W95_PLOT_NO_TITLE));

    for(int i = 0; i < count; ++i){
        char key[24];
        snprintf(key, sizeof(key), "item%d", i);
        s_w95_series series = {.label = "Legend", .key = key, .thickness = 2.0f, .marker = W95_MARKER_AUTO};
        assert(w95_plot_register(ctx, series, observe_legend, NULL, 0));
    }

    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
    assert(has_ink(ctx, style->legend_background) && has_ink(ctx, style->legend_border));

    return w95_plot_area(ctx);
}

/*========================================================================*/

static void test_legend(s_w95 *ctx){
    s_w95_rect normal = legend_frame(ctx, (s_w95_input){0}, 0, 3);
    s_w95_rect outside = legend_frame(ctx, (s_w95_input){0}, W95_LEGEND_OUTSIDE, 3);
    assert(outside.x > normal.x && outside.w < normal.w);
    outside = legend_frame(ctx, (s_w95_input){0}, W95_LEGEND_OUTSIDE | W95_LEGEND_HORIZONTAL, 3);
    assert(outside.y > normal.y && outside.h < normal.h);

    s_w95_input input = {.mx = normal.x + 10, .my = normal.y + 10};
    legend_frame(ctx, input, 0, 3);
    assert(w95_plot_legend_hovered(ctx, "item0") && !w95_plot_legend_hovered(ctx, "item1"));
    legend_frame(ctx, input, W95_LEGEND_NO_HIGHLIGHT, 3);
    input.ctrl = true;
    input.pressed[0] = input.down[0] = true;
    legend_frame(ctx, input, 0, 3);
    input.pressed[0] = input.down[0] = false;
    input.released[0] = true;
    legend_frame(ctx, input, 0, 3);
    assert(w95_plot_is_visible(ctx, "item0") && !w95_plot_is_visible(ctx, "item1"));
    input.ctrl = input.released[0] = false;
    input.pressed[W95_MOUSE_RIGHT] = input.down[W95_MOUSE_RIGHT] = true;
    legend_frame(ctx, input, 0, 3);
    input.pressed[W95_MOUSE_RIGHT] = input.down[W95_MOUSE_RIGHT] = false;
    input.key[W95_KEY_A] = true;
    legend_frame(ctx, input, 0, 3);
    assert(w95_plot_is_visible(ctx, "item1") && w95_plot_is_visible(ctx, "item2"));
    input.key[W95_KEY_A] = false;
    input.wheel_y = -1;
    legend_frame(ctx, input, W95_LEGEND_HORIZONTAL, 35);
    assert(w95_plot_legend_hovered(ctx, "item1"));
    input.wheel_y = 0;
    input.pressed[0] = input.down[0] = true;
    legend_frame(ctx, input, W95_LEGEND_NO_BUTTONS, 3);
    input.pressed[0] = input.down[0] = false;
    input.released[0] = true;
    legend_frame(ctx, input, W95_LEGEND_NO_BUTTONS, 3);
    assert(w95_plot_is_visible(ctx, "item0"));
}

/*========================================================================*/

int main(void){
    test_scales();
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_mapped_series(ctx);
    test_markers(ctx);
    test_constant_scale(ctx);
    test_colorbar(ctx);
    test_legend(ctx);
    w95_destroy(ctx);
    puts("Color scales, marker styling and legend interaction passed.");

    return 0;
}
