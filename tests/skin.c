#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

/*========================================================================*/

static void test_registry(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95 *other = w95_create_themed(NULL, W95_THEME_WINDOWS_2000);
    s_w95_style custom;
    assert(ctx && other && !w95_create_themed(NULL, W95_THEME_CUSTOM));
    assert(w95_theme_current(ctx) == W95_THEME_CLASSIC && w95_theme_count(ctx) == 5);
    assert(w95_theme_current(other) == W95_THEME_WINDOWS_2000);
    assert(!w95_theme_description(ctx, -1) && !w95_theme_name(ctx, W95_THEME_CUSTOM));
    assert(!w95_theme_defaults(-1, &custom) && !w95_theme_defaults(0, NULL));
    assert(!w95_theme_defaults(W95_THEME_CUSTOM, &custom));

    for(int id = 0; id < W95_THEME_CUSTOM; ++id){
        assert(w95_theme_id(ctx, id) == id);
        assert(*w95_theme_name(ctx, id) && *w95_theme_description(ctx, id));
        assert(w95_theme_apply(ctx, id) && w95_theme_current(ctx) == id);
        assert(w95_theme_defaults(id, &custom));
        const s_w95_style *style = w95_style(ctx);
        assert(style->face == custom.face && style->button_radius == custom.button_radius);
        assert(style->text != style->face && style->selection != style->selection_text);

        for(int key = 0; key < W95_STYLE_COUNT; ++key){
            u_w95_value value;
            assert(w95_style_read(style, key, &value));
            assert(w95_style_write(&custom, key, value));
        }
    }

    assert(!w95_theme_accent(&custom, 0) && w95_theme_accent(&custom, 0x111233ffu));
    assert(custom.selection_text == 0xffffffffu);
    assert(w95_theme_accent(&custom, 0xffe055ffu) && custom.selection_text == 0x000000ffu);
    assert(!w95_theme_update(ctx, W95_THEME_CLASSIC, &custom));
    int first = w95_theme_add(ctx, "One", "Operator", &custom);
    int second = w95_theme_add(ctx, "Two", NULL, &custom);
    assert(first == W95_THEME_CUSTOM && second == first + 1);
    assert(!w95_theme_apply(other, first));
    assert(w95_theme_remove(ctx, first) && !w95_theme_remove(ctx, first));
    assert(w95_theme_id(ctx, W95_THEME_CUSTOM) == second && w95_theme_id(ctx, W95_THEME_CUSTOM + 1) == -1);
    assert(w95_theme_apply(ctx, second));
    custom.window_radius = 47;
    assert(w95_theme_update(ctx, second, &custom) && w95_style(ctx)->window_radius == 47);
    assert(w95_theme_reset(ctx, second) && w95_style(ctx)->window_radius != 47);
    assert(w95_theme_remove(ctx, second) && w95_theme_current(ctx) == W95_THEME_CLASSIC);
    assert(w95_theme_count(ctx) == W95_THEME_CUSTOM && !w95_theme_apply(ctx, second));
    size_t before = w95_memory_used(ctx);

    for(int i = 0; i < 128; ++i){
        int id = w95_theme_register(ctx, &custom);
        assert(id > second && w95_theme_id(ctx, W95_THEME_CUSTOM) == id);
        assert(!w95_theme_apply(ctx, first) && w95_theme_remove(ctx, id));
    }

    assert(w95_memory_used(ctx) == before);
    w95_destroy(other);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_scopes(void){
    s_w95 *ctx = w95_create(NULL);
    const s_w95_style *s = w95_style(ctx);
    s_w95_color original = s->accent;
    assert(!w95_push_int(ctx, W95_COL_BUTTON, 1));
    assert(!w95_push_float(ctx, W95_STYLE_OPACITY, NAN));
    assert(!w95_push_pair(ctx, W95_STYLE_FRAME_PADDING, (s_w95_pair){-9, 0}));
    assert(!w95_push_int(ctx, W95_STYLE_COUNT, 0));
    assert(w95_push_color(ctx, W95_COL_ACCENT, 0xfa3456ffu));
    assert(s->progress == s->accent && s->plot_crosshair == s->accent);
    assert(w95_theme_push(ctx, W95_THEME_MODERN_LIGHT));
    assert(w95_push_pair(ctx, W95_STYLE_FRAME_PADDING, (s_w95_pair){13, 9}));
    assert(w95_push_int(ctx, W95_STYLE_CHECK_MODE, W95_CHECK_SWITCH));
    assert(w95_push_float(ctx, W95_STYLE_OPACITY, 0.5f));
    assert(s->check_mode == W95_CHECK_SWITCH && s->frame_padding.y == 9 && s->opacity == 0.5f);

    for(int i = 0; i < 4; ++i){
        assert(w95_style_pop(ctx));
    }

    assert(s->accent == 0xfa3456ffu && w95_theme_current(ctx) == W95_THEME_CLASSIC);
    assert(w95_style_pop(ctx) && s->accent == original);
    w95_begin_frame(ctx, 200, 150, NULL);

    for(int i = 0; i < W95_STYLE_MAX_DEPTH; ++i){
        assert(w95_push_color(ctx, W95_COL_BUTTON, W95_RGBA(i, 1, 2, 255)));
    }

    assert(!w95_theme_push(ctx, W95_THEME_DARK) && w95_error(ctx));
    w95_end_frame(ctx);
    assert(w95_error(ctx) && s->button == 0);
    w95_begin_frame(ctx, 200, 150, NULL);
    assert(!w95_error(ctx) && !w95_style_pop(ctx) && w95_error(ctx));
    w95_end_frame(ctx);
    w95_destroy(ctx);
}

/*========================================================================*/

static bool paint_probe(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    int *calls = user;
    ++*calls;
    assert(item->kind == W95_SKIN_BUTTON && item->text_bytes == 3 && item->action.disabled);
    assert(item->clip.x == 17 && item->clip.w == 24);
    assert(!w95_push_color(ctx, W95_COL_BUTTON, 0xffbb33ffu));
    w95_pop_clip(ctx);
    w95_box(ctx, (s_w95_rect){0, 0, 200, 200}, 0xffa020ffu, 0x10a040ffu, 0x202020ffu, 1, 8, W95_CORNER_TOP);

    return true;
}

/*========================================================================*/

static void test_paint(void){
    s_w95 *ctx = w95_create(NULL);
    int calls = 0;
    w95_style(ctx)->disabled_opacity = 0.5f;
    w95_style(ctx)->opacity = 0.5f;
    w95_begin_frame(ctx, 200, 200, NULL);
    test_layout_fixture(ctx, (s_w95_rect){10, 10, 120, 40});
    assert(w95_push_clip(ctx, (s_w95_rect){17, 15, 24, 21}));
    assert(w95_push_skin(ctx, W95_SKIN_BUTTON, (s_w95_skin){.draw = paint_probe, .user = &calls}));
    w95_set_disabled(ctx, true);
    assert(!w95_button(ctx, "Run##1"));
    w95_set_disabled(ctx, false);
    assert(w95_style_pop(ctx));
    w95_pop_clip(ctx);
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    assert(calls == 1 && draw.command_count && draw.vertex_count);

    for(size_t i = 0; i < draw.command_count; ++i){
        s_w95_rect clip = draw.commands[i].clip;
        assert(clip.x == 17 && clip.y == 15 && clip.w == 24 && clip.h == 21);
    }

    for(size_t i = 0; i < draw.vertex_count; ++i){
        assert(draw.vertices[i].a == 64);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void measure_plot(const s_w95_skin_item *item, s_w95_pair *size, void *user){
    (void)user;
    assert(item->kind == W95_SKIN_PLOT && item->id);
    size->y += 8;
}

/*========================================================================*/

static bool plot_frame(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    int *frames = user;
    ++*frames;
    assert(item->kind == W95_SKIN_PLOT && item->read_only);
    assert(item->part.w < item->bounds.w && item->part.h > 0);
    assert(w95_plot_id(ctx) == item->id);

    return false;
}

/*========================================================================*/

static void check_series(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    (void)ctx;
    (void)fit;
    const s_w95_color *color = payload;
    assert(series->color == *color && series->marker_fill == 0);
}

/*========================================================================*/

static void test_plot(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_plot_style *plot = w95_plot_style(ctx);
    s_w95_color colors[] = {0x14eac0ffu, 0x552032ffu};
    s_w95_id id = 0;
    int frames = 0;
    s_w95_range initial = {4, 17};
    assert(w95_push_color(ctx, W95_COL_SERIES_1, colors[1]));
    assert(w95_plot_palette(ctx, 0) == colors[1]);
    w95_plot_style_pin(ctx, true);
    assert(w95_theme_apply(ctx, W95_THEME_MODERN_DARK));
    assert(w95_plot_palette(ctx, 0) == colors[1]);
    w95_plot_style_pin(ctx, false);
    assert(plot->background == w95_style(ctx)->field && w95_plot_palette(ctx, 0) != colors[1]);
    assert(w95_style_pop(ctx));
    plot->colormap = plot->palette = (s_w95_colormap){colors, 2, false};
    plot->thickness = 3.25f;
    plot->axis = colors[0];
    static const float scales[] = {0.75f, 1, 1.25f, 1.5f, 1.75f, 2, 1.37f};
    const int scale_count = (int)(sizeof(scales) / sizeof(*scales));
    const int frame_count = 2 * W95_THEME_CUSTOM * scale_count;

    for(int i = 0; i < frame_count; ++i){
        int theme = i % W95_THEME_CUSTOM;
        float scale = scales[(i / W95_THEME_CUSTOM) % scale_count];
        assert(w95_theme_apply(ctx, theme));
        int height = w95_style(ctx)->control_h;
        assert(w95_set_pixel_scale(ctx, scale) && w95_pixel_scale(ctx) == scale);
        assert(height == w95_style(ctx)->control_h);
        assert(w95_plot_palette(ctx, 0) == colors[0] && plot->colormap.colors == colors);
        assert(plot->thickness == 3.25f && plot->axis == colors[0]);
        w95_begin_frame(ctx, 480, 300, NULL);
        assert(w95_push_skin(ctx, W95_SKIN_PLOT, (s_w95_skin){.draw = plot_frame, .measure = i % 2 ? measure_plot : NULL, .user = &frames}));
        assert(w95_push_color(ctx, W95_COL_PLOT_MARKER, 0xbb1070ffu));
        assert(w95_push_color(ctx, W95_COL_PLOT_MINOR, 0x454667ffu));
        assert(plot->minor == 0x454667ffu);
        assert(w95_plot_begin(ctx, "Scope", W95_PLOT_NO_INPUT));

        if(i == 0){
            id = w95_plot_id(ctx);
            w95_plot_axis(ctx, false, 0, (s_w95_axis){.link = &initial});
        }

        assert(id && w95_plot_id(ctx) == id);
        assert(w95_plot_register(ctx, (s_w95_series){.label = "A", .color = colors[1]}, check_series, &colors[1], sizeof(colors[1])));
        w95_plot_end(ctx);
        s_w95_range range = w95_plot_range(ctx, false, 0);
        assert(range.min == 4 && range.max == 17);
        assert(w95_style_pop(ctx) && w95_style_pop(ctx) && w95_style_pop(ctx));
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(frames == frame_count && !w95_set_pixel_scale(ctx, NAN));
    w95_destroy(ctx);
}

/*========================================================================*/

static void benchmark(void){
    s_w95 *ctx = w95_create(NULL);
    w95_plot_style(ctx);
    const int count = 100000;
    size_t before = w95_memory_used(ctx);
    clock_t start = clock();

    for(int i = 0; i < count; ++i){
        assert(w95_theme_apply(ctx, i % W95_THEME_CUSTOM));
    }

    double us = (clock() - start) * 1.0e6 / CLOCKS_PER_SEC;
    printf("%d theme changes, %.3f us/change, %zu additional live bytes, %d properties, %zu bytes/style\n",
           count, us / count, w95_memory_used(ctx) - before, W95_STYLE_COUNT, sizeof(s_w95_style));
    w95_destroy(ctx);
}

/*========================================================================*/

int main(int argc, char **argv){
    test_registry();
    test_scopes();
    test_paint();
    test_plot();

    if(argc == 2 && !strcmp(argv[1], "--bench")){
        benchmark();
    }

    puts("Theme registry, nested styles, painting, scaling and plot isolation passed.");

    return 0;
}
