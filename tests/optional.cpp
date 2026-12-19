#include "../w95.h"
#include <cassert>

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(nullptr);
    assert(ctx);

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
