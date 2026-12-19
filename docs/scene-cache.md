# Reusing a static 3D scene

For a fixed point cloud, mesh or other dataset, set `s_w95_scene3.revision` to a nonzero data version. The next `w95_plot_scene3` rendering pass saves color, depth and object IDs under the current context and plot ID. An unchanged frame can reuse these pixels without projecting the data or rasterizing its geometry. A moving camera still requires a repaint.

```c
s_w95_view3 camera = w95_view3_default();
s_w95_scene3 scene = {.view = &camera, .revision = 1};
```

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
- **Presentation.** `scene.cache_hit` is an output. It becomes true when the previous raster is reused, before the upload callback, and can be read after plot end. The upload callback runs on every presentation. Its raster is read-only and borrowed for that call. A host may return an existing texture on a hit if that texture still represents this exact plot and context. If the texture was repurposed or lost, upload the provided raster. The software span path still emits draw geometry on each frame. Direct `w95_scene3_render` calls always render into caller storage.
- **Cost.** Each opted-in plot retains one raster, typically 16 bytes per pixel, plus a small key proportional to the object count and palette sizes. The buffer grows to the largest required size and is reused when possible. The total is included in `w95_memory_used`. Separate plot IDs retain separate buffers. To release one, replay that plot with `revision = 0`. The ordinary shared scratch buffer can then grow as needed. Context destruction releases all buffers. Check `w95_error` after the frame for allocation failures.
- **Metrics.** On a hit, the scene contributes zero newly processed primitives to `w95_plot_metrics` and preserves the visible count. Draw buffer metrics still reflect the work of presenting the scene.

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
| 0, redraw | 10 | 23.488 | 8,437,340 | 0 |
| 1, all hits | 1,000 | 0.00857 | 7,161,852 | 0 |

The smaller footprint here comes from allocating exactly the initial cache size. The ordinary scratch buffer grows in powers of two. Multiple cached plots or switching back and forth between modes can require more memory than the shared scratch path. Timings represent the best case of a stationary view. Rotation, resizing, changing the data and hovering over different legend entries trigger fresh work.

The [standalone test](../tests/scene_cache.c) also checks camera changes, clipping, mutable palettes, legend hover and visibility, independent plot IDs, picking on retained depth, allocation failure and cleanup.
