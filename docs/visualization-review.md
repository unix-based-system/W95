# Engineering visualization implementation review

The update adds five widgets and six [demo tabs](https://unix-based-system.github.io/W95/?engineering). All library code lives in [w95.h](../w95.h). Existing applications can keep using W95 plots, image controls and graph editors. Recompile consumers with the same header and [feature switches](optional.md) because public descriptors grew.

## Architecture and reuse

| Existing facility | Work in this update |
| --- | --- |
| Layout, MDI, tabs, clipping, input and themes | Kept the shared slot, focus, capture, modal routing, logical coordinates, font atlas and style colors. An explicit-rectangle viewport now accepts a mouse button and wheel policy. The ordinary viewport uses that path. |
| Plots and drawing | Reused the plot stroke, marker, polygon triangulation, triangle clipping, adaptive ticks, numeric formatting, scalar maps and colorbar. Exposed screen primitives for custom widgets. Image profiles and histograms use ordinary plots. |
| Node editor and gesture handling | Reused common widget input and keyboard navigation. Graph topology, sockets and graph editing stay in the node editor. A CAD drawing can share viewport behavior without creating a graph. |
| Interactive 3D scenes | Extended the existing camera, scene replay, raster projection and unprojection, clipping, per-pixel depth, picking and revision cache. The model viewer and the scientific plot use one scene drawing path. Object placement, section geometry, selection and gizmo routing participate in it. |
| Image controls and sampling | Reused fit, zoom, pan, strided source access, callback sources, filter planning, scalar maps, codecs and framebuffer capture. Extended the sampler with signed 16-bit and 32-bit inputs. Kept calibrated values and statistics separate from RGBA8 presentation. |
| Tables and storage | The linked demo uses a callback table over five application records. The library stores no material database or simulation model. No spreadsheet allocation or worker thread is needed. |

### New shared infrastructure

The [custom widget guide](visualization.md) covers double-precision transforms with independent signed scales, path operations, annotations, caller-owned selection sets and CPU surfaces. Applications can share a view, camera, image navigation or a selection while keeping per-widget input and drawing state separate. Stable IDs identify objects across different array orders. Widgets read and write shared state in submission order.

The renderer interface adds a per-context surface callback. The bundled OpenGL and WebGL path creates textures lazily, updates clipped RGBA regions, restores unpack state and releases textures on resize or retirement. A cached raster is uploaded again if another view could have occupied its slot. Existing explicit scene uploads retain precedence. A host without texture support receives runs of equal-color pixels through ordinary drawing commands. The fallback can be expensive for photographs and noisy fields.

The context owns surface handles, model raster caches and drawing scratch space. Image viewer instances own their reusable CPU allocations and require `w95_image_viewer_free`. Geometry, original pixels, names, selection arrays, layer records and editable ROIs belong to the host. A nonzero revision must advance when corresponding borrowed data change. Retire closed documents with `w95_scene3_drop_cache` or `w95_surface_drop` after rendering. See [scene cache rules](scene-cache.md) for early release and invalidation.

## Widgets and examples

- [2D canvas](canvas.md) — world drawing primitives, layered submission, fit, pan, zoom, grid, rulers, snapping, dimensions, hit tests, selection and drag events. The [drilling jig](../demos/demo_engineering.h) keeps positions in the application.
- [3D model viewer](model-viewer.md) — scene objects, parent transforms, rendering modes, camera controls, frontmost picks, sections and world-space measurements. The [spindle](../demos/demo_model.h) uses an indexed mesh and texture. [Geometry exchange](geometry-import.md) accepts bounded memory spans and streams [output](geometry-export.md) through callbacks.
- [Layer viewer](layers.md) — repeats, adjacent stacks, gaps, simple contours, groups, exploded views, visibility, measurements and tolerance colors. The [demo](../demos/demo_engineering.h) includes boards, coatings and composites. Nonproportional displays show a warning.
- [Scientific image viewer](scientific-image.md) — native inspection, calibrated overlays, comparisons, display mapping, ROI tools, statistics, profiles and exports. The [image demo](../demos/demo_scientific.h) generates fine patterns at multiple sample depths.
- [Navigation gizmo](gizmo.md) — standalone or attached cube and axis indicator with camera commands, elapsed-time orientation transitions and manual cancellation. The [navigation example](../demos/demo_gizmo.h) links a surface and a cloud.
- [Linked views](../demos/demo_engineering.h) — the model, technical drawing, layer stack, scan and table update a shared selection. The chart follows the selected layer. All data are synthetic.

![A layer selected across six linked views](engineering.png)

## Public API additions

The [API reference](../API.md#engineering-and-scientific-visualization) documents the 64 added public function declarations relative to `dc87f1c`, including one existing stroke helper made public. The [model viewer](../API.md#interactive-3d-scenes) and [geometry exchange](../API.md#plot-and-geometry-export) entries also describe extensions to existing calls.

| Area | Added entry points |
| --- | --- |
| Viewports and shared state | `w95_viewport_input`, `w95_selection_has`, `w95_selection_set`, `w95_surface_renderer`, `w95_surface_present`, `w95_surface_update`, `w95_surface_drop` |
| Geometry and drawing | `w95_view2_screen`, `w95_view2_world`, `w95_view2_local`, `w95_view2_zoom`, `w95_view2_fit`, `w95_path_hit`, `w95_path_measure`, `w95_angle2`, `w95_screen_segment`, `w95_polygon`, `w95_dimension`, `w95_annotation_arrow` |
| Drawing canvas | `w95_canvas_default`, `w95_canvas_begin`, `w95_canvas_draw`, `w95_canvas_end`, `w95_canvas_units`, `w95_canvas_world` |
| Model, sections and exchange | `w95_model_viewer`, `w95_model3_fit`, `w95_transform3`, `w95_transform3_point`, `w95_object3_bounds`, `w95_measure3_value`, `w95_measure3_draw`, `w95_geometry_import` |
| Layers | `w95_layer_defaults`, `w95_layer_view`, `w95_layer_legend`, `w95_layer_status`, `w95_layer_color`, `w95_layer_isolate`, `w95_stack_thickness` |
| Image view and analysis | `w95_image_viewer`, `w95_image_viewer_free`, `w95_image_render`, `w95_image_pixel`, `w95_image_to_screen`, `w95_image_from_screen`, `w95_image_window`, `w95_image_percentiles`, `w95_image_compatible`, `w95_image_profile`, `w95_roi_statistics`, `w95_roi_percentile` |
| Image and data export | `w95_image_original_png`, `w95_image_viewer_encode`, `w95_image_csv`, `w95_roi_csv`, `w95_roi_outline_csv`, `w95_annotations_csv`, `w95_profile_csv` |
| Camera controls | `w95_gizmo3_default`, `w95_gizmo3`, `w95_gizmo3_input`, `w95_gizmo3_draw`, `w95_gizmo3_orient` |

## Validation

| Check | Coverage |
| --- | --- |
| `make test` with GCC 15.2, C99, warnings as errors | Existing core, widget, table, layout, font, codec, resampling, node and scientific suites plus all five new test binaries. |
| [Canvas and layer tests](../tests/engineering.c) | Coordinate round trips including large offsets, snapping, rectangle zoom and selection, offscreen drag release, focus, capture, overlapping MDI windows, shared state, crowded stacks, editing and legend visibility. Repeated surface resizes, failed uploads, retry and context cleanup. |
| [Model](../tests/model_viewer.c), [gizmo](../tests/gizmo.c) and [import](../tests/geometry_import.c) | Transforms, geometry bounds, clipping, picking, measured values, camera directions and elapsed-time transitions, plot capture, shared cameras, multiple contexts, texture replacement and malformed data. Existing camera tests exercise projection round trips. |
| [Scientific images](../tests/scientific_image.c) | Original sample precision, missing data, orientation, filter comparisons, ROI statistics, calibrated profiles, exports, incompatible grids, side-by-side gutter, extreme pan recovery, allocation failures and cache reuse. |
| GCC sanitizers | Full CPU suite with AddressSanitizer, UndefinedBehaviorSanitizer and float-cast overflow checks. Allocation accounting also checks early retirement and retry. |
| Desktop OpenGL and GLFW | `make test-gl test-glfw-focus` under Xvfb with Mesa. [Framebuffer comparisons](../tests/gl.c) use generated reference bytes for full and dirty uploads, resize and texture reuse. The tests also check retained OpenGL state and focus loss. |
| Native examples | `make smoke gallery-smoke widgets-smoke nodes-smoke engineering-smoke`. Engineering smoke visits all six tabs at 1× and 2× in classic and dark themes. Reviewed captures of the logical layouts. |
| WebGL 2 | Emscripten 4.0.22 and the [browser smoke test](../tests/web_smoke.py) in headless Chrome. Existing input, rendering and download checks plus tab clicks and pixel checks for the new examples. A table click must move the selection highlights in the model, drawing and stack. |
| Portability | 21 C99 implementation / C++11 caller configurations and 33 image configurations. PNG and JPEG interoperability checks against Pillow. GCC MinGW-w64 syntax checks on 32-bit and 64-bit Windows targets. C examples from the new widget guides checked against public declarations with the host variables supplied. |
| Existing application | Rebuilt the unmodified simulator against the header in an isolated W95 build directory. Its views, wizard preview and full application smoke checks passed. |

The tests exercise Linux desktop and browser paths. The Windows checks are compile-time only. Physical high-DPI monitors, native macOS and Windows graphics drivers, other browsers and third-party renderer implementations were outside this run.

## Performance

Run `make bench-engineering` in a fresh build directory with `CFLAGS="-O2 -Werror"`. These are medians from three runs on Linux x86-64, Intel Core i7-7700K, GCC 15.2, after the compiler jobs finished. Times use process CPU time. They exclude GPU transfer, display synchronization and browser overhead. They describe specific workloads and make no speedup claim.

| Workload | CPU time | Memory |
| --- | --- | --- |
| 100,000 square markers and a repeated 5,000-layer stack in two slots, 800 × 600 | 14.239 ms per frame, average over 19 frames per run | 50,364,936 context bytes after warmup and at the end |
| 65,536 points at 320 × 240, including fit | 36.056 ms first frame, 0.00092 ms per cached frame | 1,524,664 context bytes |
| 130,050 triangles at 320 × 240 using the fitted camera | 27.287 ms first frame, 0.00100 ms per cached frame | 1,524,664 context bytes |
| 4,096 × 4,096 U16 input to 640 × 480 with automatic range | 118.665 ms first render, 0.098 ms **total** for 1,000 unchanged headless calls | 41,040 KiB median peak process RSS including the 32 MiB source |

The 2D test builds draw buffers each frame and culls offscreen markers. Context bytes come from `w95_memory_used` and exclude the caller's input arrays. The median peak process RSS measured with `/usr/bin/time` was 79,344 KiB for the 2D test and 11,296 KiB for the model test. The model tests use a mock texture callback and average 1,024 warm frames. The headless image cache skips sampling and packing on a hit. Changing the camera or source revision incurs fresh work. The initial viewport reduction and a moving 3D camera can exceed a 60 Hz frame budget on this machine.

## Limits and follow-up work

- **Geometry and scale.** Canvas and stack traversal are linear in submitted items. The canvas rejects offscreen bounding boxes before expensive painting and picking, with fixed tessellation for curves. Hosts can prefilter using their spatial index. Very dense stacks need zoom, a minimum width or the legend. A retained index and adaptive curve tessellation would help large editing workloads.
- **3D.** The solid renderer uses a Z buffer. Transparent mode is screen-door coverage with depth and picking at covered pixels. True composited 3D alpha would need another rendering strategy. Caps require independent boxes or caller-certified closed convex meshes. Triangulate arbitrary surfaces before submission. There is no general mesh repair, automatic level of detail or acceleration tree.
- **Exchange.** OBJ input is a triangle-only subset, CSV uses a fixed XYZ/scalar schema and binary STL stores float coordinates. PLY, material libraries and texture exchange remain future work. The bounded readers validate syntax and capacities. Topology and units belong to the caller.
- **Image analysis.** Rotation uses quarter turns and flips. Display pixels are square while physical measurements support distinct axis pitches. Polygon vertices and exact percentile workspaces are application-owned. Automatic ranging scans the source. ROI statistics run on demand. The image viewer resamples a changed viewport as a whole. Dirty uploads are exposed for custom rasters. Tile pyramids and incremental statistics remain candidates for very large data.
- **Export and synchronization.** Native lossless PNG is limited to the supported integer formats. Numeric CSV preserves signed and floating samples. A rendered overlay export requires framebuffer capture. Views submitted before a selection change update on the next frame. The host resolves application-specific relationships and decides when to redraw.

The [simulator migration assessment](simulator-migration.md) maps source files to replacements and estimates 340–650 lines of potential net simplification. That range is a planning estimate. Domain calculations, specialized sampling, validation and application editing remain outside W95. No simulator files were changed.
