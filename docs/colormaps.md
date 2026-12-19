# Scalar colors, markers and legends

Open **Plot Gallery → Fields → Scalar color scales** to explore all 16 built-in maps and a four-stop custom ramp. Move over the colorbar to read a value, roll the wheel to narrow or widen its range around the cursor, and click to reverse the colors. **Fit range** rescans the original samples. A pink square marks a missing measurement. **Plot style** shows marker outlines, layout choices and an external legend.

## Choose a map

`w95_colormap(int kind)` returns a small descriptor by value. Its RGBA stops have static lifetime and need no cleanup. Unknown kinds select the original categorical palette. The symbolic names below all have the `W95_MAP_` prefix. Iterate from 0 to `W95_MAP_COUNT - 1`.

| Names | Intended use |
| --- | --- |
| `CATEGORICAL`, `QUALITATIVE` | Unordered series. Both default to discrete steps. The second uses the eight Okabe–Ito colors. |
| `SEQUENTIAL`, `DIVERGING` | The original pale-to-deep blue and blue-to-red ramps. |
| `VIRIDIS`, `PLASMA`, `INFERNO`, `MAGMA` | Compact 17-stop samples of the [CC0 BIDS colormaps](https://github.com/BIDS/colormap/blob/master/colormaps.py) by Nathaniel J. Smith, Stéfan van der Walt and Eric Firing. |
| `CIVIDIS`, `TURBO` | Hand-tuned approximations of the [Cividis blue-yellow scale](https://doi.org/10.1371/journal.pone.0199239) and the [Turbo rainbow scale](https://research.google/blog/turbo-an-improved-rainbow-colormap-for-visualization/). |
| `JET`, `HOT`, `COOL`, `GRAYSCALE` | Familiar stylized ramps. Rainbow maps can accentuate arbitrary thresholds. Check quantitative readings with labels. |
| `BWR`, `CYCLIC` | Blue-white-red with a white midpoint, and a phase ramp with identical endpoints. Wrap angles in the application before mapping. |

Use Viridis or Cividis for ordered data where lightness should increase with the measurement. Interpolation between a small number of rounded sRGB stops means these ramps can differ from other libraries and do not guarantee uniform perceptual distances. For exact reference samples, construct `s_w95_colormap` from your own array. Keep it alive while the descriptor is in use.

```c
static const s_w95_color stops[] = {0x162640ffu, 0x228575ffu, 0xffed94ffu};
s_w95_color_scale power = {
    .map = {stops, sizeof(stops) / sizeof(stops[0]), false},
    .range = {0.01, 100},
    .logarithmic = true,
    .invalid = 0xff44c7ffu,
    .under = 0x15162bffu,
    .over = 0xffffeaffu
};
s_w95_color ink = w95_color_value(&power, 1.0);
```

This returns the middle stop, since 1 lies halfway between 0.01 and 100 on a logarithmic scale. A map's `discrete` field divides the normalized interval into equal-width bins. Continuous sampling interpolates all four channels independently and rounds to 8 bits.

## Map and inspect data

- `w95_color_value(const s_w95_color_scale *scale, double value)` returns one RGBA sample, with no GUI context, allocation or retained state. The default transform is linear. Set `logarithmic` for positive data and positive bounds. Set `reversed` to reverse the palette without reversing numeric limits. A finite constant range maps its one value to the middle. Nonfinite inputs, nonpositive logarithmic inputs, missing stops and malformed ranges use `invalid`, transparent by default. A null scale returns zero. Outside the interval the default is to clamp. Nonzero `under` and `over` colors replace the corresponding endpoint. `discard_outside` takes precedence and returns transparent black.
- `w95_color_range(s_w95_color_scale *scale, s_w95_values values)` scans a typed, strided, circular or callback view once and writes the smallest and largest usable measurements to `scale->range`. It skips nonfinite samples and, on a log scale, nonpositive samples. It returns false for a missing scale or no usable data and leaves the old bounds intact. Input storage is borrowed for this call. For static data, run it once per source revision. To share bounds across plots, point each series at the same scale.
- `w95_colorbar(s_w95 *ctx, const char *label, s_w95_color_scale *scale, const char *units)` occupies one layout slot during a frame and returns true when user input changes the scale. The label provides the widget ID. The optional units string is borrowed for this call. Hover shows the value at the cursor when space permits. Click, Space or Enter reverses the map. Wheel zoom uses the current scale transform. Invalid scales return false without placing a widget. Keep the mutable scale in application state to preserve changes. The existing `w95_color_scale(ctx, label, min, max)` draws a passive bar for the current plot style.
- For manual image conversion, volume slices and custom series, call `w95_color_value` for each scalar. The descriptor and its map never change when the GUI theme switches. The context's `w95_plot_style(ctx)->palette` supplies default dataset colors. Its `colormap` supplies the default scalar ramp. Use `w95_plot_color(ctx, fraction)` for a normalized value and `w95_plot_palette(ctx, index)` for a wrapping palette index.

```c
s_w95_color_scale temperature = {.map = w95_colormap(W95_MAP_CIVIDIS)};
s_w95_values cells = w95_values(samples, rows * cols);
bool valid = w95_color_range(&temperature, cells);
```

Keep `temperature` between frames. Once initialized, submit the colorbar before the data so its changes take effect immediately.

```c
if(valid){
    w95_colorbar(ctx, "Temperature", &temperature, "K");

    if(w95_plot_begin(ctx, "Field", W95_PLOT_NO_LEGEND)){
        s_w95_series series = {.label = "Temperature", .scale = &temperature};
        w95_plot_heatmap(ctx, series, cells, rows, cols, (s_w95_point){0, 0},
                         (s_w95_point){1, 1}, temperature.range, false);
        w95_plot_end(ctx);
    }
}
```

`s_w95_series.scale` borrows the scale and its stops through plot end. A supplied scale takes precedence over a positional color range. Heatmaps, 2D histograms, spectrograms, hexagons and colored field meshes use the original scalar or bin value. Triangular field meshes average vertex samples for each face. Contour lines sample their level and bands sample the midpoint of adjacent levels. In `w95_plot_spatial`, explicit layer colors take precedence, surfaces use mean triangle height and open-ended bands use their finite boundary. Nonfinite geometry is omitted. A null scale keeps existing per-widget behavior.

## Markers and legends

Series support circle, square, diamond, four directional triangles, cross, plus, asterisk and the line markers `W95_MARKER_VERTICAL` and `W95_MARKER_HORIZONTAL`. Set `W95_MARKER_AUTO` on a series to cycle by submission index. A shared subplot legend uses its shared series ID for stable symbol assignment. Filled shapes use `marker_fill` or the normal series ink when zero. A nonzero `marker_outline` adds a one-pixel border or supplies the stroke for open shapes.

```c
s_w95_plot_style *style = w95_plot_style(ctx);
s_w95_plot_style previous = *style;
style->legend_position = W95_LEGEND_BOTTOM;
style->legend_flags = W95_LEGEND_HORIZONTAL | W95_LEGEND_OUTSIDE;

if(w95_plot_begin(ctx, "Readings", 0)){
    s_w95_series readings = {
        .label = "Probe", .key = "sensor1", .marker = W95_MARKER_DIAMOND,
        .marker_fill = style->background, .marker_outline = style->axis
    };
    w95_plot_series(ctx, W95_LINE, readings, data, (s_w95_plot_options){0});
    w95_plot_end(ctx);
    bool highlight = w95_plot_legend_hovered(ctx, "sensor1");
    (void)highlight;
}

*style = previous;
```

The default local legend is vertical at the upper right. Set `legend_position` to a corner or `W95_LEGEND_TOP`, `BOTTOM`, `LEFT` or `RIGHT` with that prefix. An outside horizontal legend reserves space above or below the axes. An outside vertical legend reserves space to the left or right, capped at one third of the widget width. Use the wheel to reach entries that do not fit. Very small widgets can clip text or suppress the legend. Nonzero `legend_text`, `legend_background` and `legend_border` override theme colors. `W95_PLOT_NO_LEGEND` and `W95_SERIES_NO_LEGEND` suppress the local legend and individual entries respectively. A shared subplot legend keeps its bottom strip.

Click a legend entry to toggle visibility, Ctrl-click to isolate, or right-click for visibility, isolation and **Show all**. Set `W95_LEGEND_NO_BUTTONS` to disable those controls or `W95_LEGEND_NO_HIGHLIGHT` to suppress automatic line and marker enlargement. Hover feedback preserves scalar colors. Visibility persists by key. `w95_plot_set_visible` and `w95_plot_is_visible` operate on a submitted key, which defaults to the full label. A shared legend applies input at subplot end.

`w95_plot_legend_hovered(const s_w95 *ctx, const char *key)` returns true for the hovered entry in the current plot during callback replay or after `w95_plot_end`, until the next successful plot begin. Unknown or null keys return false. It borrows the key during the call and retains no application pointers.

Run the standalone [color and legend checks](../tests/colors.c) with the regular test suite.
