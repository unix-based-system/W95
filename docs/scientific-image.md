# Scientific image inspection

Use `w95_image_viewer` to navigate a calibrated image inside an expanding layout cell, inspect native pixels and edit named regions. Use `w95_image_render` for the same display pipeline without a GUI. Both use the [CPU resampler](resampling.md), [scalar maps](colormaps.md) and a per-view cache. Define `W95_NO_RESAMPLE` to remove this subsystem. The viewer and CSV writers still work with `W95_NO_IMAGES`. That switch removes the image codecs and the two encoding helpers.

The [demo](../demos/demo_scientific.h) shows a synthetic grating and a reference exposure. Select **Engineering → Scientific image**. On a narrow display, the last drop-down on the second row switches among the image, row profile and histogram.

## Start with a 16-bit image

Keep the viewer and editable ROI array between frames. The source buffer, callbacks, names, polygon vertices, annotations and custom palette belong to the application. The following declarations can live inside an application function as static storage.

```c
static const uint16_t pixels[] = {7, 511, 4095, 65535, 122, 513, 4000, 62000};
static s_w95_roi regions[] = {
    {.name = "Center", .a = {1, 0}, .b = {3, 2}}
};
static s_w95_image_viewer viewer = {
    .flags = W95_IMAGE_INSPECT | W95_IMAGE_CROSSHAIR | W95_IMAGE_SCALE |
             W95_IMAGE_HIGHLIGHT | W95_IMAGE_EDIT_ROIS,
    .rois = regions, .roi_count = 1
};
s_w95_scientific_image image = {
    .source = {.width = 4, .height = 2, .data = pixels, .format = W95_SAMPLE_U16, .revision = 1},
    .origin = {-.04, -.02}, .spacing = {.02, .02}, .units = "mm"
};

if(w95_image_viewer(ctx, "Line scan", &viewer, &image)){
    if(viewer.hovered){
        char text[96];
        snprintf(text, sizeof(text), "Pixel (%d, %d) = %.17g", viewer.pixel.x, viewer.pixel.y, viewer.pixel.value);
        w95_label(ctx, text);
    }

    if(w95_colorbar(ctx, "Signal", &viewer.scale, "counts")){
        viewer.manual_range = true;
    }
}
```

The return value indicates successful submission. `picked` and `roi_changed` are one-frame events. For a changing source, increment `source.revision` whenever the samples change. A zero revision disables sample reuse. A nonzero revision also requires a fresh generation when reusing an address for different data. Call `w95_image_viewer_free(&viewer)` when the viewer is retired. Never copy a live viewer. Use one viewer per simultaneous viewport and share navigation independently.

The context owns uploaded textures. The supplied OpenGL backend manages them automatically. A custom backend can register `w95_surface_renderer`. Without it W95 emits solid spans, which can generate a large draw list for photographic data. Save `w95_last_widget_id(ctx)` immediately after submission if you need to call `w95_surface_drop(ctx, id)` after rendering the last frame. Otherwise context cleanup releases these resources.

## Coordinates and source precision

`s_w95_scientific_image.source` uses the ordinary `s_w95_source` contract. Supply a top-down buffer, dimensions and a byte stride, or leave stride zero for packed rows. Multibyte samples use native byte order. A scalar `read(x, y, user)` overrides the buffer. The optional `release(first, end, user)` can release mapped pages after sequential scans. Individual pixel and profile reads can revisit rows in arbitrary order. Their storage lifetime remains the provider's responsibility.

| Source format | Channels |
| --- | --- |
| `W95_SAMPLE_U8`, `W95_SAMPLE_U16` | Unsigned grayscale |
| `W95_SAMPLE_I16`, `W95_SAMPLE_I32` | Signed grayscale |
| `W95_SAMPLE_F32`, `W95_SAMPLE_F64` | Floating-point scalar |
| `W95_SAMPLE_RGB8`, `W95_SAMPLE_RGBA8` | Interleaved color |

Use `channel = 0` for the natural image. True-color display preserves the color channels and bypasses scalar windowing. Scalar operations on a natural RGB(A) image use the red channel. Use one-based `channel` to inspect and map a single component, including alpha. Signed and floating-point measurements travel through double precision. Only the displayed image is quantized to RGBA8.

Source coordinates start at the outer edge (0, 0). Pixel (i, j) has center (i + 0.5, j + 0.5). Its physical position is `origin + spacing * center` component by component. Spacing must be positive, with zero defaulting to one. The unit defaults to px. Calibration affects readouts, measurements and overlays. The display uses square image pixels even when the physical pitches differ.

* `w95_image_pixel(&image, x, y, &pixel)` reads an integer source position. The result includes `values[4]`, `channels`, the chosen scalar `value` and calibrated `physical` coordinates. Read the viewer's `pixel` when `hovered` for the same data plus `color`, the filtered, mapped RGBA under the pointer before overlays. A reduced pixel can cover many samples. The native readout uses the center.
* After a successful render, `w95_image_to_screen(&viewer, pixel)` and `w95_image_from_screen(&viewer, screen)` convert double-precision edge coordinates. Pass mouse coordinates plus 0.5 for the center of the logical screen pixel. The forward transform targets the first comparison pane. The inverse accepts either pane. Outside points remain outside. Check bounds before indexing.
* `w95_image_render(&viewer, &image, width, height)` sets `bounds` at the origin. A GUI submission uses absolute logical desktop coordinates. `viewer.transform` is the underlying `s_w95_image_transform` in oriented pane-local space. The widget applies flips and rotation to screen indexing after sampling a positive-step source rectangle.

## Navigation and overlays

| Action | Result |
| --- | --- |
| Wheel | Zoom at the pointer. The default `wheel_factor` is 1.2 per step. |
| Shift + drag | Pan with capture, including movement beyond the viewport. |
| Ctrl + drag | Fit a rectangle of at least three logical pixels per axis on release. |
| Double-click, F or Home | Fit the whole image. |
| Arrow keys, Page Up or Page Down | Pan by 10% or zoom around the center while focused. |
| Left press | Select a native pixel and any ROI under the pointer. The active ROI has editable handles when enabled. |

Zero `navigation.zoom` applies `navigation.fit` on each resize. Choose `W95_FIT_IMAGE`, `W95_FIT_WIDTH`, `W95_FIT_HEIGHT` or `W95_FIT_ACTUAL`. Actual size aligns each source pixel to one logical display pixel. For manual framing set positive `zoom` and a source `center`. `min_zoom` and `max_zoom` default to 1e-8 and 1e6. Set `turns` to the number of clockwise quarter-turns, followed by `flip_x` and `flip_y` in screen space. Arbitrary-angle display rotation would need a different sampling footprint.

To synchronize cameras, give each viewer's `link` the same application-owned `s_w95_image_navigation *`. Manual center and zoom are shared even when the viewport sizes differ. Each view computes its own scale in fit mode. As with other immediate-mode links, a view submitted earlier sees a later change next frame.

Combine display flags as needed.

| Flag | Behavior |
| --- | --- |
| `W95_IMAGE_INSPECT` | Tooltip with native position, value, channels, calibrated position and mapped color. Supply a `metadata(pixel, user)` callback returning a borrowed string to append text. |
| `W95_IMAGE_CROSSHAIR` | Draw the stored `crosshair` when `marked` is true. Set these fields directly or use `picked` to update an external plot. |
| `W95_IMAGE_GRID`, `W95_IMAGE_VALUES`, `W95_IMAGE_HIGHLIGHT` | Draw native boundaries at 6×, values when the text fits at 40× or higher, and an outline around the hovered pixel. |
| `W95_IMAGE_SCALE`, `W95_IMAGE_RULERS` | Draw a calibrated scale bar and adaptive coordinate labels using the plot tick generator. |
| `W95_IMAGE_EDIT_ROIS` | Permit movement, resizing and drawing in borrowed writable ROI storage. |

Set `ink` to override the default yellow inspection color. Supply `annotations` and `annotation_count` to add `s_w95_image_annotation` records. `W95_ANCHOR_PIXEL` and `W95_ANCHOR_PHYSICAL` follow navigation. `W95_ANCHOR_SCREEN` is relative to each pane's top left. The label and marker use point `a`. Arrows run from `a` to `b`, distances measure those endpoints, and the angle vertex is `b` between `a` and `c`. An optional `text` overrides an automatic dimension label. The units of a screen-anchored distance are logical pixels.

```c
static const s_w95_image_annotation marks[] = {
    {.kind = W95_IMAGE_DISTANCE, .anchor = W95_ANCHOR_PIXEL, .a = {1, 1}, .b = {3, 1}},
    {.kind = W95_IMAGE_ARROW, .anchor = W95_ANCHOR_PHYSICAL, .a = {-.02, -.01}, .b = {0, 0}, .text = "Origin"}
};
viewer.annotations = marks;
viewer.annotation_count = 2;
```

## Sampling, calibration and comparison

`filter`, `sigma` and `disable_aa` use the [resampler's conventions](../API.md#filters). Automatic reduction integrates finite samples by covered area. Aligned unit steps retain native samples, and enlargement interpolates bilinearly. Explicit nearest, bilinear, bicubic, Lanczos 2–4, area and Gaussian all use the same coefficient cache. Resampling precedes display mapping.

The default grayscale map uses finite source extrema. Set `scale.map` to a built-in or custom map. Increment `palette_revision` when modifying custom stops in place. `scale.logarithmic` excludes nonpositive values. `scale.reversed` inverts the palette. `scale.invalid` covers missing measurements. The margins beyond the source are transparent. Set `scale.under` and `scale.over` for saturation warnings. `scale.discard_outside` hides out-of-range values. A manual range uses `manual_range = true` and `scale.range`, or call `w95_image_window(&viewer, width, level)`. Reset `manual_range` to resume automatic fits.

After normalization, the display applies `(fraction - 0.5) * contrast + 0.5 + brightness`, clamps to [0, 1] and raises the result to `1 / gamma`. Zero contrast and gamma settings mean one. The standard colorbar describes the base scalar scale. It does not show subsequent brightness, contrast or gamma adjustments.

For comparisons set `reference` to another image. `w95_image_compatible` checks matching dimensions, origin, pitches and unit strings. All modes require a matching grid. The host chooses whether the intensity definitions are comparable. No registration or silent resizing occurs.

| `comparison` | Calculation |
| --- | --- |
| `W95_IMAGE_SINGLE` | Primary image |
| `W95_IMAGE_PAIR` | Linked panes with a shared mapping |
| `W95_IMAGE_SPLIT` | Drag the divider or set `split` from 0 to 1 for the primary fraction. |
| `W95_IMAGE_BLEND` | Cross-fade mapped images, weighting the reference by `alpha` in [0, 1] and accounting for coverage. |
| `W95_IMAGE_DIFFERENCE`, `W95_IMAGE_ABSOLUTE`, `W95_IMAGE_RATIO` | Native A − B, its absolute value, or A / B before resampling. Invalid operands and zero denominators are missing. |

Set `split` and `alpha` explicitly, for example to 0.5. A zeroed split shows B and a zeroed blend shows A. Pair and split inspection follows the visible source. In other modes the native readout remains A. ROI and profile calls operate on the source argument supplied by the host. A callback can express domain-specific differences, ratios or missing-value thresholds.

## Regions, profiles and plots

Each ROI is an application-owned `s_w95_roi`. Supply `name`, optional `color`, and the geometry in source pixels. The selected index is `active`. Set it to `SIZE_MAX` to clear selection. Last-drawn shapes win overlap tests.

* Rectangle and ellipse use `a` and `b` as opposite corners. Rectangles include the low edges and exclude the high edges. Circles use center `a` and rim point `b`.
* Line membership is within half a pixel of the finite segment. Polygons use a borrowed `vertices` array with `count` of at least three. They use even-odd inclusion with the boundary included.
* Drag a shape to move it or drag a handle on the active shape to adjust its geometry. Set `draw_roi = true` and `draw_kind` to a rectangle, ellipse, circle or line to replace the active record on the next press and drag. Create polygons programmatically and drag their vertices to edit them.
* Only pixels whose centers pass membership contribute. `pixels` includes missing samples. `valid` counts finite measurements. `area` is the in-image pixel count times both pitches. Mean, sum, min, max, RMS, population variance and population standard deviation use finite samples. For zero finite samples sum is zero and the remaining intensity statistics are NaN.

Run `w95_roi_statistics` on demand, passing a null ROI for the full image and null outputs for a streaming summary. The widget performs no automatic ROI scans. Mark results dirty on source revision, selection or `roi_changed`, then recompute when `!viewer.dragging`. The [demo](../demos/demo_scientific.h) follows this pattern. Supply optional caller-owned outputs for histograms and exact percentiles.

```c
double sorted[8];
double bins[4];
s_w95_roi_outputs out = {
    .sorted = sorted, .capacity = 8,
    .bins = bins, .bin_count = 4, .range = {0, 65535}
};
s_w95_roi_stats stats;

if(w95_roi_statistics(&image, &regions[0], &out, &stats)){
    w95_image_percentiles(&viewer, sorted, stats.valid, 2, 98);
}
```

Histogram bins follow `w95_hist_bin`, include the final upper edge and skip outliers. Set `sorted` only when needed. It must fit the finite samples. On insufficient capacity the call fails and optional outputs can be partial. `median` is NaN without sorted storage. `w95_roi_percentile` interpolates adjacent sorted samples at index `(n - 1) * percentile / 100`. `w95_image_percentiles` sets the manual display range from two such values, excluding nonpositive samples for logarithmic ranges. The extra sort costs O(n log n) time and caller storage for n doubles.

Use `w95_image_profile` to extract rows, columns, oblique lines and strip averages. Points include both endpoints for counts greater than one. The strip takes equally weighted samples at unit pixel offsets normal to the segment, centered about it. Each uses the containing native pixel and ignores out-of-bounds or missing values. Use an odd strip width for a center sample. Pass `physical = true` for calibrated distance from the first point. Either distance or bin centers pair with values for ordinary W95 plots.

```c
double x[4];
double y[4];
s_w95_point a = {.5, .5};
s_w95_point b = {3.5, .5};

if(w95_image_profile(&image, a, b, 1, true, 4, x, y) && w95_plot_begin(ctx, "Row 0", W95_PLOT_CROSSHAIR)){
    s_w95_series series = {.label = "Signal"};
    w95_plot_series(ctx, W95_LINE, series, w95_xy(x, y, 4), (s_w95_plot_options){0});
    w95_plot_end(ctx);
}
```

## Export choices

| API | Contents |
| --- | --- |
| `w95_image_original_png` | Original U8, U16, RGB8 or RGBA8 buffer, including every channel. Signed, floating-point and callback sources are rejected. |
| `w95_image_csv` | Original samples and physical positions, optionally restricted to an ROI. Exports all channels at 17 significant decimal digits. |
| `w95_roi_outline_csv`, `w95_roi_csv` | Shape control points and name, or computed measurement summary. |
| `w95_profile_csv`, `w95_annotations_csv` | Profile or histogram XY pairs, or annotation coordinates, colors and labels. |
| `w95_image_viewer_encode` | Last mapped RGBA8 viewport encoded with the existing PNG or JPEG codec, without overlays. Use `w95_image_render` at the oriented source dimensions and actual size for a full mapped image. |
| `w95_plot_encode` | Crop `viewer.bounds` from an already captured framebuffer to include rendered overlays. Account for framebuffer scale and any occluding windows. |

A CSV writer receives `(void *user, const char *text, size_t bytes)` and returns whether all bytes were accepted. Output can be partial on failure. Use the C numeric locale for decimal points. Treat exported text labels as data when opening CSV in spreadsheet software. Pass a fresh `s_w95_image_buffer` to the encoders and release it with `w95_image_buffer_free`. See [image formats and capture](images.md).

## Limits and performance

The default `max_pixels` is 16,777,216 **viewport** pixels. Set a smaller limit before rendering on constrained devices. Source axes follow the resampler's 16,777,216 limit. Supply a complete allocator before first use or leave it zero for the default. The private cache retains the largest requested buffers until free. One scalar layer needs eight bytes per sampled viewport pixel plus four bytes per output pixel. Color layers sample three or four doubles per pixel. Split and blend retain two sample planes. Coefficient buffers, optional native caches, GPU textures and the application source are additional. Set `sample_budget` in bytes per sampler to opt into caching large revisioned scalar callbacks.

The first automatic range fit scans native data. A manual range avoids that pass when opening mapped datasets. Panning and resizing resample the new viewport. Palette-only changes remap cached doubles. Stable frames reuse the packed image and can skip texture upload. A hidden or replaced viewport uploads on its next submission. There is no mandatory threading, tile pyramid or incremental image update. Arbitrary polygon inspection scales with the pixel bounding box and edge count. Simplify display geometry only when appropriate for the measurement. Run `make test-engineering` and `build/test-scientific_image --bench` to check the [native and frame-level tests](../tests/scientific_image.c).
