#include "../w95.h"
#include "../demos/demo_symbols.h"
#include <cassert>

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(nullptr);
    assert(ctx);
    assert(w95_theme_apply(ctx, W95_THEME_DARK));
#ifndef W95_NO_APPLICATION
    s_w95_history *history = w95_history_create(2, nullptr);
    int target = 0;
    const int value = 5;
    assert(history && w95_history_set(history, "Edit", &target, &value, sizeof(value)));
    assert(target == 5 && w95_history_undo(history) && !target);
    w95_history_destroy(history);
#endif

    s_w95_font symbols = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), nullptr, 0, W95_FONT_BORROW);

#ifdef W95_NO_TRUETYPE
    assert(symbols == W95_FONT_INVALID && w95_error(ctx));
    assert(w95_font_current(ctx) == W95_FONT_EMBEDDED);
#else
    assert(symbols != W95_FONT_INVALID);
    assert(w95_font_push(ctx, symbols, 18.5f));
    assert(w95_font_preload(ctx, "AV") && w95_font_stats(ctx).glyphs == 2);
    w95_font_pop(ctx);
    assert(w95_font_remove(ctx, symbols));
#endif

#ifdef W95_NO_EMBEDDED_FONTS
    assert(!w95_font_has_glyph(ctx, W95_FONT_EMBEDDED, 'A'));
    assert(w95_font_has_glyph(ctx, W95_FONT_EMBEDDED, 0xfffdu));
#endif

#ifndef W95_NO_SCENE3
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {};
    scene.view = &view;
    const s_w95_point3 position = {};
    s_w95_object3 point = {};
    point.data.kind = W95_3D_SCATTER;
    point.data.points = &position;
    point.data.count = 1;
    uint8_t rgba[9 * 9 * 4];
    double depth[9 * 9];
    uint32_t ids[9 * 9];
    s_w95_raster3 raster = {9, 9, rgba, depth, ids};
    s_w95_hit3 hit = {};
    assert(w95_scene3_render(ctx, &scene, &point, 1, &raster, 0));
    assert(w95_scene3_pick(&scene, &point, 1, &raster, 4, 4, &hit));
    assert(hit.valid && hit.object == 0 && hit.element == 0);
#endif

#ifndef W95_NO_NODES
    s_w95_nodes *nodes = w95_nodes_create(nullptr);
    assert(nodes && !w95_nodes_count(nodes));
    w95_nodes_destroy(nodes);
#endif

#ifndef W95_NO_RESAMPLE
    s_w95_resampler cache = {};
    assert(!w95_resampler_bytes(&cache));
    w95_resampler_free(&cache);
#endif

#ifndef W95_NO_IMAGES
    s_w95_bitmap image = {};
    w95_bitmap_free(&image);
#endif

    s_w95_canvas canvas = w95_canvas_default();
    s_w95_layer_view section = w95_layer_defaults();
    assert(canvas.view.scale.x == 1 && section.canvas.view.scale.y == 1);
    uint64_t selected_ids[2] = {};
    s_w95_selection selection = {selected_ids, 0, 2, 0};
    assert(w95_selection_set(&selection, 7, false) && w95_selection_has(&selection, 7));
#ifndef W95_NO_SCENE3
    s_w95_gizmo3 gizmo = w95_gizmo3_default();
    assert(gizmo.size > 0);
#endif
#ifndef W95_NO_RESAMPLE
    s_w95_image_viewer viewer = {};
    w95_image_viewer_free(&viewer);
#endif

    s_w95_color_scale scale = {};
    scale.map = w95_colormap(W95_MAP_GRAYSCALE);
    const double samples[] = {2, 4};
    assert(w95_color_range(&scale, w95_values(samples, 2)));
    assert(w95_color_value(&scale, 3) == 0x808080ffu);
    w95_begin_frame(ctx, 420, 320, nullptr);
    w95_button(ctx, "Enabled");
    assert(w95_plot_begin(ctx, "Probe", 0));
    s_w95_series series = {};
    series.label = "Points";
    series.marker = W95_MARKER_AUTO;
    assert(w95_plot_series(ctx, W95_SCATTER, series, w95_xy(nullptr, samples, 2), s_w95_plot_options{}));
    w95_plot_end(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx) && w95_draw_data(ctx).vertex_count);
    w95_destroy(ctx);

    return 0;
}
