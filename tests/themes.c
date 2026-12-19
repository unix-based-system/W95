#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/*========================================================================*/

static bool has_color(const s_w95 *ctx, s_w95_color color){
    s_w95_draw_data draw = w95_draw_data(ctx);

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = &draw.vertices[i];

        if(W95_RGBA(v->r, v->g, v->b, v->a) == color){
            return true;
        }
    }

    return false;
}

/*========================================================================*/

static void test_theme_ownership(void){
    s_w95 *first = w95_create(NULL);
    s_w95 *other = w95_create(NULL);
    s_w95_style dark;
    s_w95_style custom;
    s_w95_color data[] = {0x336644ffu, 0x883366ffu};

    assert(first && other);
    assert(w95_style(first)->face == 0xc0c0c0ffu && w95_style(first)->field == 0xffffffffu);
    assert(!w95_theme_apply(first, -1) && !w95_theme_get(NULL, W95_THEME_CLASSIC, &dark));
    assert(!w95_theme_get(first, W95_THEME_DARK, NULL) && !w95_style_pop(first));
    assert(w95_theme_get(first, W95_THEME_DARK, &dark));
    assert(dark.dark_palette && dark.text != dark.field && dark.shadow != dark.highlight);
    custom = dark;
    custom.title = 0x187564ffu;
    int id = w95_theme_register(first, &custom);
    custom.title = 0;
    assert(id >= W95_THEME_CUSTOM && !w95_theme_apply(other, id));
    assert(w95_theme_get(first, id, &custom) && custom.title == 0x187564ffu);
    assert(w95_style(other)->face == w95_style(first)->face);

    s_w95_plot_style *plot = w95_plot_style(first);
    s_w95_color light_series = w95_plot_palette(first, 0);
    plot->colormap = (s_w95_colormap){data, 2, false};
    plot->axis = 0xa57918ffu;
    plot->thickness = 3.5f;
    plot->antialias = false;
    w95_style(first)->padding = 8;
    w95_style(first)->window_shadows = true;
    w95_style(first)->window_overflow = true;
    size_t before = w95_memory_used(first);

    for(int i = 0; i < 80; ++i){
        bool night = (i & 1) == 0;
        assert(w95_theme_apply(first, night ? id : W95_THEME_CLASSIC));
        const s_w95_style *style = w95_style(first);
        assert(style->title == (night ? custom.title : w95_style(other)->title));
        assert(style->window_shadows && style->window_overflow && style->padding == 8);
        assert(plot->axis == 0xa57918ffu && plot->thickness == 3.5f && !plot->antialias);
        assert(plot->background == style->field && plot->grid == style->plot_grid);
        assert(w95_plot_color(first, 0.0) == data[0] && w95_plot_color(first, 1.0) == data[1]);
        assert((w95_plot_palette(first, 0) != light_series) == night);
        assert(w95_memory_used(first) == before);
    }

    plot->palette = (s_w95_colormap){data, 2, true};
    assert(w95_theme_apply(first, W95_THEME_DARK));
    assert(w95_plot_palette(first, 1) == data[1]);
    assert(w95_style(first)->face == dark.face && !w95_style(other)->dark_palette);

    for(int i = 0; i < 40; ++i){
        custom.spacing = i;
        assert(w95_style_push(first, &custom));
        plot->thickness = (float)i;
        assert(w95_theme_register(first, &custom) > id);
    }

    for(int i = 39; i >= 0; --i){
        assert(w95_style(first)->spacing == i && plot->thickness == (float)i);
        assert(w95_style_pop(first));
    }

    assert(!w95_style_pop(first) && plot->thickness == 3.5f && w95_style(first)->spacing == dark.spacing);
    assert(w95_theme_apply(first, id) && w95_style(first)->title == custom.title);
    w95_destroy(first);
    w95_destroy(other);
}

/*========================================================================*/

static void test_scoped_windows(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_style dark;
    assert(ctx && w95_theme_get(ctx, W95_THEME_DARK, &dark));

    //<----- the second window deactivates the first after its style scope has ended.
    w95_begin_frame(ctx, 600, 300, NULL);
    assert(w95_style_push(ctx, &dark));
    assert(w95_begin_window(ctx, "One", (s_w95_rect){10, 10, 250, 150}, NULL, W95_WINDOW_DEFAULT));
    w95_button(ctx, "Dark");
    w95_end_window(ctx);
    assert(w95_style_pop(ctx));
    assert(w95_begin_window(ctx, "Two", (s_w95_rect){100, 50, 250, 150}, NULL, W95_WINDOW_DEFAULT));
    w95_button(ctx, "Classic");
    w95_end_window(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx) && w95_window_is_active(ctx, "Two"));
    assert(has_color(ctx, dark.inactive_title) && has_color(ctx, dark.inactive_text));
    assert(has_color(ctx, w95_style(ctx)->title_end));
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_theme_frames(void){
    s_w95 *ctx = w95_create(NULL);
    const s_w95_window_placement saved = {.bounds = {43, 32, 500, 300}};
    const s_w95_point3 path[] = {{0, 0, 0}, {1, 1, 1}};
    const s_w95_spatial_layer line = {.kind = W95_3D_LINE, .points = path, .count = 2, .color = 0x1ac992ffu};
    s_w95_rect box = {0};
    bool shown = true;
    bool checked = false;

    assert(ctx && w95_window_set_placement(ctx, "Scope", saved));

    for(int i = 0; i < 6; ++i){
        s_w95_input input = {.time = i * 0.5, .mx = box.x + 7, .my = box.y + 8};
        input.pressed[0] = input.down[0] = i == 1;
        input.released[0] = i == 2;
        assert(w95_theme_apply(ctx, i >= 2 && i < 5 ? W95_THEME_DARK : W95_THEME_CLASSIC));
        w95_begin_frame(ctx, 600, 400, &input);
        assert(w95_begin_window(ctx, "Scope", (s_w95_rect){0, 0, 200, 220}, &shown, W95_WINDOW_DEFAULT));
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 150, 23});
        w95_checkbox(ctx, "Run", &checked);
        box = w95_last_rect(ctx);
        assert(checked == (i >= 2));

        s_w95_camera3 *camera = w95_state(ctx, w95_id(ctx, "camera"), sizeof(*camera));
        assert(camera);

        if(!i){
            camera->azimuth = 0.7;
            camera->elevation = -0.5;
            camera->target.x = 0.5;
        }

        assert(camera->azimuth == 0.7 && camera->elevation == -0.5 && camera->target.x == 0.5);
        test_layout_fixture(ctx, (s_w95_rect){0, 30, 440, 190});
        assert(w95_plot_begin(ctx, "Inspection", W95_PLOT_EQUAL));
        assert(w95_plot_spatial(ctx, (s_w95_series){.label = "Path"}, *camera, &line, 1));
        assert(w95_plot_dummy(ctx, (s_w95_series){.label = "Hidden", .key = "hidden"}));

        if(!i){
            assert(w95_plot_set_visible(ctx, "hidden", false));
        }

        assert(!w95_plot_is_visible(ctx, "hidden"));
        w95_plot_end(ctx);
        w95_end_window(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && has_color(ctx, line.color));
        const s_w95_style *style = w95_style(ctx);
        assert(has_color(ctx, style->face) && has_color(ctx, style->field));
        assert(has_color(ctx, style->dark) && has_color(ctx, style->highlight));
        s_w95_window_placement placement;
        assert(w95_window_get_placement(ctx, "Scope", &placement));
        assert(placement.bounds.x == saved.bounds.x && placement.bounds.y == saved.bounds.y);
        assert(placement.bounds.w == saved.bounds.w && placement.bounds.h == saved.bounds.h);
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void test_theme_editors(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_code *code = w95_code_create("#define COUNT 3\nint x = 1; //<----- value\nchar *s = \"text\";", NULL);
    assert(ctx && code && w95_code_select(code, 1, 2));

#ifndef W95_NO_NODES
    s_w95_nodes *nodes = w95_nodes_create(NULL);
    s_w95_port port = {.id = 2, .node = 1, .label = "Signal", .color = 0x124376ffu, .dark_color = 0x97e2baffu};
    assert(nodes);
    assert(w95_nodes_set_node(nodes, (s_w95_node){.id = 1, .title = "Probe", .x = 30, .y = 24}));
    assert(w95_nodes_set_port(nodes, port));
    w95_nodes_view(nodes)->minor_color = 0x3f5061ffu;
    w95_nodes_state(nodes, 1)->selected = true;
#endif

    for(int frame = 0; frame < 4; ++frame){
        assert(w95_theme_apply(ctx, frame % 2 ? W95_THEME_DARK : W95_THEME_CLASSIC));
        w95_begin_frame(ctx, 560, 450, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 500, 190});
        w95_code_editor(ctx, "Code", code, NULL);

#ifndef W95_NO_NODES
        test_layout_fixture(ctx, (s_w95_rect){0, 200, 500, 235});
        w95_node_editor(ctx, "Network", nodes);
#endif

        w95_end_frame(ctx);
        const s_w95_style *style = w95_style(ctx);
        assert(!w95_error(ctx) && has_color(ctx, style->code_keyword));
        assert(has_color(ctx, style->code_number) && has_color(ctx, style->code_string));
        assert(has_color(ctx, style->code_comment) && has_color(ctx, style->code_directive));

#ifndef W95_NO_NODES
        assert(has_color(ctx, style->node_background) && has_color(ctx, style->node_major));
        assert(has_color(ctx, 0x3f5061ffu) && has_color(ctx, style->dark_palette ? port.dark_color : port.color));
        assert(w95_nodes_state(nodes, 1)->selected && w95_nodes_port(nodes, 2)->color == port.color);
#endif

        size_t anchor, caret;
        w95_code_selection(code, &anchor, &caret);
        assert(anchor == 1 && caret == 2);
    }

#ifndef W95_NO_NODES
    w95_nodes_destroy(nodes);
#endif
    w95_code_destroy(code);
    w95_destroy(ctx);
}

/*========================================================================*/

static void *theme_alloc(void *user, size_t bytes){
    return *(const bool *)user ? NULL : malloc(bytes);
}

/*========================================================================*/

static void theme_free(void *user, void *ptr){
    (void)user;
    free(ptr);
}

/*========================================================================*/

static void test_theme_failure(void){
    bool fail = false;
    s_w95 *ctx = w95_create(&(s_w95_allocator){&fail, theme_alloc, theme_free});
    s_w95_style style;
    assert(ctx && w95_theme_get(ctx, W95_THEME_DARK, &style));
    fail = true;
    assert(w95_theme_register(ctx, &style) == -1);
    assert(!w95_style_push(ctx, &style) && !w95_style_pop(ctx));
    assert(!w95_style(ctx)->dark_palette && w95_theme_apply(ctx, W95_THEME_DARK));
    assert(w95_style(ctx)->dark_palette);
    fail = false;
    assert(w95_theme_register(ctx, &style) == W95_THEME_CUSTOM);
    assert(w95_style_push(ctx, &style));
    w95_destroy(ctx);
}

/*========================================================================*/

int main(void){
    test_theme_ownership();
    test_scoped_windows();
    test_theme_frames();
    test_theme_editors();
    test_theme_failure();
    puts("Theme switching, scoped styles, input, plots and editor colors passed.");

    return 0;
}
