# Moving existing plots to the shared 3D camera

[Open Axes and interaction](https://unix-based-system.github.io/W95/?axes) · [Mouse bindings](camera.md#mouse-controls) · [Tick formats](ticks.md) · [Classic and dark screenshots](../README.md#xyz-trajectory) · [Comparison with ImPlot3D](implot3d-comparison.md#mouse-and-axis-placement-review)

## What changed in the gallery

At `3ffc04b`, the first eleven examples shared the compact orthographic renderer. Their azimuth and elevation sliders populated an `s_w95_camera3` by value. Ordinary navigation acted on the projected 2D coordinates. The demo disabled rectangular gridlines, ticks and labels and drew three line segments with X, Y and Z annotations. Turning on rectangular tick labels would have shown the projected plane's coordinates. The underlying XYZ values need the scene axes.

The six later examples already used `s_w95_view3`, including numerical ticks by default. Some labels were lost to clipping, collisions, a short-window setting or the subsequent drawing of the data. The full gallery now draws the grid behind the geometry and the numerical axes in front. All examples use the same fitting, projection, input and placement code.

| Examples | Previous controls | Current handling |
| --- | --- | --- |
| XYZ trajectory, Point cloud, 3D columns, 3D stems, Vector field | Orthographic sliders | A scene per example. Fits include baselines, footprints and arrow tips. |
| Wireframe mesh, Surface mesh, Contour lines, Filled contour bands, Voxels, Triangulated terrain | Orthographic sliders and an indexed mesh mode selector | The same layer data now feeds scene objects. All four terrain modes remain available. |
| Surface survey, Image and section planes, Solid geometry, 100,000 samples, Elevation study | Scene trackball | Each retains an independent camera, with common Fit, Reset, projection and axis controls. |
| Linked cameras | Two scene plots sharing one view | The two panels still share rotation, lens and ranges. Selection and rendering state remain separate. |
| Axes and interaction | New | Inspect all five linear datasets and a positive log dataset. Control rotation speed, planes, bounds, scales, tick density, marks and number formats. |

## Adapt a layer

Every supported spatial layer kind can be stored in `s_w95_object3.data`. Initialize a view and scene once at stable addresses. The first replay fits to the visible sources. Configure axis units to match your data.

```c
s_w95_view3 view = w95_view3_default();
s_w95_scene3 scene = {.view = &view, .fit = true};
view.axes[0].label = "Length (mm)";
view.axes[1].label = "Width (mm)";
view.axes[2].label = "Height (mm)";
view.indicator = true;
view.minor_ticks[0] = 3;
view.minor_grid = 1u;
```

On each frame submit the existing `s_w95_spatial_layer layer` as an object. For several layers, give each object a stable series label or key and submit one array. Keep all borrowed data alive until plot end.

```c
s_w95_object3 object = {.series = {.label = "Profile"}, .data = layer};

if(w95_plot_begin(ctx, "Fixture", 0)){
    w95_plot_scene3(ctx, &scene, &object, 1);
    w95_plot_end(ctx);
}
```

Use a fresh view and a distinct plot ID per independent camera. To synchronize plots, set each scene's `view` to the same address. Set a data-space `target` and enable `use_target` after fitting to orbit a particular feature. A subsequent fit recenters on the data. To retain a fixed range on one axis, set `W95_AXIS_MANUAL` and an ascending range. Set `clip_box` if data outside it should be clipped.

The low-level `w95_project3` and `w95_plot_spatial` calls retain the original value-based orthographic contract, projected 2D annotations and sorted drawing. They have no persistent camera to mutate. They remain useful for small builds. Defining `W95_NO_SCENE3` removes the scene implementation and its gallery pages. The eleven spatial examples then use their slider fallback. Standalone raster primitives accept already projected pixels. Use [the viewport API](camera.md#a-camera-in-a-viewport) when supplying a custom renderer.

## Numerical behavior

The 2D and 3D paths use `s_w95_axis`, `w95_axis_forward`, `w95_axis_inverse`, `w95_axis_steps`, `w95_plot_ticks`, `w95_axis_format`, `w95_text_width`, plot style and the embedded font. The public `w95_plot_tick_label` exposes the same formatter. The 2D collision check follows a single axis. XYZ placement checks projected text rectangles against all prior labels and controls. The camera transform uses doubles. Internal box normalization never supplies tick text.

| X | Y | Z | Suggested check in the demo |
| --- | --- | --- | --- |
| 0–100 | 0–100 | 0–100 | Look for a 20-unit step at the default gallery size. |
| −10–10 | −10–10 | −10–10 | Toggle major and minor marks separately and reverse one scale. |
| 0–0.001 | 0–0.001 | 0–0.001 | Compare general and engineering notation. Fixed decimals need sufficient places to distinguish micrometers. |
| 0–1000 | 0–100 | 0–0.01 | Compare equal physical units with independent normalization. |
| −1000–1000 | 0–10 | −0.5–0.5 | Change one axis's aspect and fit the others. |
| 1–1000 | 1–100 | 1–10 | Inspect log spacing and change projection. |

With equal physical units an extremely short axis can be smaller than a pixel. An end-on or offscreen axis can show a range key. Enlarging the plot or using independent scaling can reveal additional values. Coincident doubles and numerically identical transformed values cannot be separated by the renderer. A fit that would collapse an extent to zero fails and preserves the previous camera. User-specified precision can produce repeated strings. The renderer may omit colliding labels, and explicit manual steps are bounded to 64 generated positions per axis. Explicit arrays remain available for other placements.

## Verification

- `make test` exercises the existing 2D plots and the [shared tick](../tests/ticks.c), [camera](../tests/camera.c), [fitting](../tests/fit_edges.c), [axis layout](../tests/axes3.c), [scene interaction](../tests/scene3.c) and [cache](../tests/scene_cache.c) regressions. The layout tests check 120 combinations of angles, projections, sizes, zoom and pan. The columns test checks two full 1,440-step rolls at different zoom levels. It checks every generated number and the tick density, covers coincident axis directions, crosses face boundaries in both directions with both lenses, and verifies that Reset restores the initial label positions. The paired scene test drags between independently controlled point and quad plots.
- Strict GCC and Clang builds passed the native suite and OpenGL checks. The GCC AddressSanitizer and UndefinedBehaviorSanitizer suite passed. The optional and image configurations covered 16 and 33 C99/C++11 combinations respectively. MinGW compiled the desktop demo to a Windows object file. Windows execution was not tested.
- Valgrind passed the tick, camera, axis layout, fitting, scene and cache suites. Under emulation the computed value for 0.0002 differed by one adjacent double. The regression checks interior values to one representable step, exact endpoints and the exact displayed text. The tick, layout, fitting and scene-cache tests also passed when compiled to WebAssembly and run under Node.js.
- The full desktop plot and widget galleries rendered at both test scales. A separate 396-frame input run exercised rotation, Shift-pan, wheel zoom, Fit and Reset on all 18 pages. Classic and dark framebuffer captures cover every page. Additional inspections covered the six data ranges, oblique, face-on and below-plane views, perspective and zoom from 0.8× to 2.5×.
- The [WebGL smoke test](../tests/web_smoke.py) exercises labels, rotation, reset and the projection switch on `?axes`, as well as dark mode, resize, image decoding and PNG/JPEG export. See [CPU measurements and cache ownership](scene-cache.md#axis-layout).
