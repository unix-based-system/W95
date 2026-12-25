# Reusing a static 3D scene

For a fixed point cloud, mesh or other dataset, set `s_w95_scene3.revision` to a nonzero data version. The next `w95_plot_scene3` rendering pass saves color, depth and object IDs under the current context and plot ID. An unchanged frame can reuse these pixels without projecting the data or rasterizing its geometry. A moving camera still requires a repaint.

```c
s_w95_view3 camera = w95_view3_default();
s_w95_scene3 scene = {.view = &camera, .revision = 1};
```

The [standalone model viewer](model-viewer.md) uses the same revision rules. It keeps allocated buffers at revision zero for dynamic scenes. Object transforms, optional bounds and cap colors are part of the key.

Retain these two values in the application. Submit a live descriptor for each frame and advance the revision when the observations change.

```c
if(samples_changed){
    ++scene.revision;
}

if(w95_plot_begin(ctx, "Survey", 0)){
    s_w95_object3 cloud = {
        .series = {.label = "Stations", .marker_size = 2},
        .data = {.kind = W95_3D_SCATTER, .points = samples, .count = count}
    };
    w95_plot_scene3(ctx, &scene, &cloud, 1);
    w95_plot_end(ctx);
}
```

## Invalidation and ownership

- **Application data.** Change the revision when coordinates, indexing, normals, texture pixels, UVs, per-face or per-vertex colors, scalar or vector data, numeric source interpretation or getter results change. Use distinct revisions for different datasets submitted to the same plot. A reused version with different data can leave stale pixels and incorrect picks. For continuously changing data, keep the default revision of zero.
- **Automatic checks.** W95 compares the viewport size, camera, scale transforms, limits, aspect, clip planes, box clipping, dataset keys and visibility, geometry descriptors, material and stroke settings, resolved series colors, scale options, color stops and legend hover. Pointer addresses are omitted. Moving a plot without resizing it can reuse the same pixels. A custom axis transform disables caching because its result may depend on external state.
- **Live data.** Keep all submitted objects and referenced arrays valid through `w95_plot_end`, including on a hit. Picking and annotations still use the current frame's sources. The cache retains no borrowed geometry, callback state or application texture handles. Axis decorations, text, selection, legend and hover feedback are drawn each frame.
- **Presentation.** `scene.cache_hit` is an output. It becomes true when the previous raster is reused, before the upload callback, and can be read after plot end. The upload callback runs on every presentation. Its raster is read-only and borrowed for that call. A host may return an existing texture on a hit if that texture still represents this exact plot and context. If the texture was repurposed or lost, upload the provided raster. Without an upload callback the context surface renderer can reuse its texture on a hit. The software span path still emits draw geometry on each frame. Direct `w95_scene3_render` calls always render into caller storage.
- **Cost.** Each opted-in plot retains one raster, typically 16 bytes per pixel, plus a small key proportional to the object count and palette sizes. The buffer grows to the largest required size and is reused when possible. The total is included in `w95_memory_used`. Separate plot IDs retain separate buffers. To release one, replay that plot with `revision = 0` or call `w95_scene3_drop_cache(ctx, plot_id)` outside plot submission. Save `w95_plot_id(ctx)` between begin and end in the same context. The next submission will repaint. The ordinary shared scratch buffer can then grow as needed. Context destruction releases all buffers. Check `w95_error` after the frame for allocation failures.
- **Metrics.** On a hit, the scene contributes zero newly processed primitives to `w95_plot_metrics` and preserves the visible count. Draw buffer metrics still reflect the work of presenting the scene.

## Zoom and redraw cost

Zooming keeps the raster dimensions fixed. A larger projected face covers more pixels, and several faces at different depths can cover the same pixel. At 4× zoom, the original 150-voxel gallery example tested about 7.1 million pixel positions on an 800 × 480 raster. Only 370,110 pixels showed geometry. At still higher magnification more of the model can leave the viewport, so the cost can fall again.

The triangle renderer limits long rows to the projected triangle, skips pixels hidden by nearer geometry and computes uniform face lighting once where the result is constant. It keeps the pixel-center coverage test and full-resolution depth and picking buffers. Mapped surfaces, smooth normals and textures still need per-pixel interpolation. Points and wireframes use separate drawing paths.

**Voxels** and **3D columns** also skip rear faces for solid, uncut boxes in the gallery's orthographic view. Slicing, wireframes, edges, stippling and perspective keep both sides. Applications still control `object.cull` explicitly. The gallery reuses rasters and context-managed textures for fixed datasets, including **Surface survey** and **100,000 samples**. The image planes and editable axis examples redraw their mutable sources. The stress test lets you toggle reuse. The gallery drops the previous plot cache when a different scene takes its viewport. A zero processed count with visible geometry is expected on a cache hit.

### Measuring a moving view

Use `make bench-zoom` for fresh shaded renders from 1× to 100,000×, an indexed mesh with edges, and perspective motion. The [rendering review](performance.md) includes the pixel counts, frame-time distributions and limits. Use `build/demo --stress` for an interactive comparison with stationary cache hits.

Run `make bench-plots` or `build/test-scene_cache --bench` after `make test-science`. The [voxel benchmark](../tests/scene_cache.c) forces a fresh render at each zoom level. For comparison with an older header, compile the same test source against that header. The table shows CPU milliseconds per redraw on Linux x86-64 with GCC 13.3 at `-O2`. Each entry is the median of three runs of six frames after a warm-up, excluding the widget, texture upload and GPU rendering.

| Zoom relative to fit | Previous two-sided rendering (`0a1938d`) | Updated two-sided rendering | Updated gallery with culling |
| --- | ---: | ---: | ---: |
| 1× | 11.78 | 3.76 | 2.57 |
| 2× | 41.01 | 8.07 | 5.05 |
| 4× | 70.74 | 17.01 | 11.17 |
| 8× | 48.83 | 10.92 | 6.46 |

## Axis layout

Each plot drawing XYZ axes retains a separate, bounded block of tick values, built-in strings, widths, range keys, the previous edge and its outward direction, and one placement byte per generated tick. W95 rechecks each saved text position against the current clip and occupied rectangles before using it. It works with or without a scene revision. On the tested 64-bit build the three axes take 15,816 bytes plus the context storage entry. They are allocated on first use and released with the context. Reuse plot IDs across frames.

W95 projects corners and evaluates spacing, clipping and collisions every frame. Zoom, orientation, aspect, viewport size and display scale affect projected lengths in logical pixels. A change to the requested interval count, range, step, transform, precision or flags refreshes the generated ticks. A small tolerance around each density threshold prevents repeated reformatting during tiny movements. Titles are compared by content. Custom transforms, callback formatters and explicit tick sources are read again each frame because their contents can change behind a stable pointer. Theme colors are resolved during drawing. The embedded font has fixed logical metrics at every framebuffer scale.

Run `make bench-plots` or `build/test-axes3 --bench` after `make test-science`. The [axis benchmark](../tests/axes3.c) draws an 800 × 600 isometric frame with engineering notation on all three axes. The first loop forces regeneration. The second uses the same camera and tick cache. Both include drawing the grid, labels, box and frame, with no scene rasterization or GPU calls. On Linux x86-64 with GCC 13.3 at `-O2`, the median of three runs of 3,000 frames per loop was **67.04 µs with regeneration and 38.26 µs with reuse**. These figures measure the benefit within this implementation. A moving or dynamically formatted plot can spend more time on labels.

## Reproduce the CPU measurement

```sh
mkdir -p build
gcc -std=c99 -O2 -Wall -Wextra -Wpedantic -Werror tests/scene_cache.c -lm -o build/scene-cache
build/scene-cache --bench
```

The test uses `clock()` to average process CPU time after two warmup frames per configuration. An 800 × 600 frame contains a 784 × 567 raster with a static 100,000-point sinusoidal trajectory shown as a scatter plot, two-pixel markers and a top view. The upload stub reads the center pixel and returns an existing texture ID. Timing includes the GUI frame and draw-list construction. GPU transfer, backend rendering and display synchronization are excluded.

One Linux x86-64 run used an Intel Core i7-7700K and GCC 13.3.0 at `-O2`.

| Revision | Timed frames | Mean CPU ms/frame | Retained context bytes | Allocations in timed loop |
| --- | ---: | ---: | ---: | ---: |
| 0, redraw | 10 | 26.216 | 8,467,300 | 0 |
| 1, all hits | 1,000 | 0.02331 | 7,191,812 | 0 |

The smaller footprint here comes from allocating exactly the initial cache size. The ordinary scratch buffer grows in powers of two. Multiple cached plots or switching back and forth between modes can require more memory than the shared scratch path. Timings represent the best case of a stationary view. Rotation, resizing, changing the data and hovering over different legend entries trigger fresh work.

The [standalone test](../tests/scene_cache.c) also checks camera changes, clipping, mutable palettes, legend hover and visibility, independent plot IDs, picking on retained depth, allocation failure and cleanup.
