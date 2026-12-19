# Spatial plotting review

Baseline W95 `2749c56` against [ImPlot3D 0.6 WIP](https://github.com/brenocq/implot3d/tree/c54525f8d46cece384cc2618761a2c55016b06db) and [ImPlot](https://github.com/epezent/implot/tree/3823ae6fc7fe6822e3fbb5ef1bf85df68b37c193). Both reference projects are MIT licensed. W95 uses its own implementation. The status column tracks work following the baseline review.

| Feature | ImPlot3D | W95 at baseline | Difference and action | Status |
| --- | --- | --- | --- | --- |
| XYZ paths | Yes, strips, loops, segments, NaN options | Partial, connected line, patterns and breaks | Keep the existing paths, add depth-tested paths | Open |
| Scatter | Yes, per-point properties | Partial, ten shapes and point colors | Add fill and outline control, typed XYZ | Open |
| Sampled surfaces | Yes, rectangular grid | Full basic grid, plus indexed, wire and bands | Add interpolated colors, lighting and edge overlay | Open |
| Quads | Yes, four corners per face | None directly | Split consistently along 0–2, suppress internal edge | Open |
| Independent triangles | Yes | Partial, requires indices | Accept consecutive triples | Open |
| Indexed meshes | Yes, indexed triangles | Full basic mesh with 32-bit indices and shared edges | Add visibility-aware face picking, normals and clipping | Open |
| Text | Yes, rotated and offset | Partial, manual projection to 2D annotations | Attach labels to XYZ anchors | Open |
| Images | Yes, center and basis or corners, UVs and tint | None in 3D | Project RGBA planes with perspective correction | Open |
| Camera | Orthographic, quaternion, axis/plane pan and zoom, animated face snap | Partial, orthographic azimuth and elevation, 2D navigation | Add direct rotation, presets, shared views and perspective | Open |
| Axes | Scale callbacks, log, inversion, ticks, locks, fit, equal aspect | Partial, rich 2D axes but manual XYZ decoration | Reuse scales and tick formatting for XYZ | Open |
| Legend | Toggle, highlight, placement, orientation, options popup | Partial, scroll and toggle per series, one key per spatial scene | Share plot keys and allow separate datasets | Open |
| Palettes | 16 and application-defined | Partial, three presets, borrowed stops and static scale | Share additional maps, normalization and interactive scales | Open |
| Depth and clipping | CPU-sorted triangles, line clipping, GPU draw list | Partial, sorted primitives, axis partitions for columns, separate software raster | Connect depth testing to scene geometry, clip before projection | Open |
| Inspection | Pixel rays and plane conversions, demo picking | Partial, standalone pixel IDs | Return closest visible sample or face and data measurements | Open |
| Bars, stems, vectors, voxels, contours | No dedicated submission functions | Full via spatial layers | Retain these and combine with new meshes where useful | Existing |
| Trajectories, waterfall, streamlines, error segments | Paths can represent precomputed data | Partial, 3D paths and 2D flow integration | Accept sampled paths, leave simulation to the application | Existing |
| Volumes, isosurfaces, histogram heights, oriented boxes | Can supply mesh geometry | Partial, voxel centers, bar heights and indexed triangles | Prioritize section planes, image slices and precomputed geometry | Open |
| Export | No public plot encoder | Partial, framebuffer capture and native codecs | Expose plot bounds and a camera-only raster path | Open |

## Evidence and design consequences

* [Header](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d.h) and [internals](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d_internal.h) separate persistent plot, axis and item state from the next item's specification and temporary geometry. W95 already has scoped plot IDs, a replay arena, `s_w95_series` and typed strided values. ImPlot's getters, axis links and legend callbacks also inform the [2D comparison](implot-comparison.md).
* [Core](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d.cpp) builds an ordered index stream in `SortedMoveToImGuiDrawList`. [Item renderers](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d_items.cpp) emit colored and textured primitives. A triangle-wide sort can misorder intersecting faces. W95's separate `w95_raster3` already has per-pixel depth, picking IDs and stipple coverage. Reusing this format also avoids a 16-bit index bottleneck.
* [Demo](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d_demo.cpp), [online examples](https://pthom.github.io/imgui_explorer/?lib=implot3d) and [browser demo](https://traineq.org/implot_demo/src/implot_demo.html) cover item submission, real-time data, axis constraints and ray picking. [Optional meshes](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d_meshes.cpp) contain cube, sphere and credited duck assets. No assets are imported. See W95's [spatial gallery](../demo_plot_spatial.h), [spatial tests](../tests/plot_spatial.c) and [API](../API.md#plotting).
* [Recent history](https://github.com/brenocq/implot3d/commits/c54525f8d46cece384cc2618761a2c55016b06db/) includes nonfinite checks, degenerate locator and custom tick fixes. [Trackball](https://github.com/brenocq/implot3d/issues/115), [measurement](https://github.com/brenocq/implot3d/issues/158), [automatic reduction](https://github.com/brenocq/implot3d/issues/123), [triangle clipping](https://github.com/brenocq/implot3d/issues/100) and [separate GL backend](https://github.com/brenocq/implot3d/issues/172) are roadmap items at the reviewed revision. A scatter series can already display a cloud of points.
