# Spatial plotting review

This review compares W95 at `2749c56` with [ImPlot3D 0.6 WIP](https://github.com/brenocq/implot3d/tree/c54525f8d46cece384cc2618761a2c55016b06db) and uses [ImPlot](https://github.com/epezent/implot/tree/3823ae6fc7fe6822e3fbb5ef1bf85df68b37c193) as a reference for shared controls. Both reference projects are MIT licensed. W95 implements the features in C99 without linking either library.

The baseline column records the original assessment. **Full** means the named capability is available directly. **Partial** identifies the missing controls or work left to the application. **None** means the capability needs a new implementation. The last column reports current W95 coverage against the proposed action. The component APIs differ even where both libraries cover a feature.

## Mouse and axis placement review

The first eleven gallery pages at `3ffc04b` used an orthographic camera supplied by value. The other six used the scene camera. The [migration](axes3.md) puts them on the same interaction and axis path in a full build.

- [ImPlot3D input](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d.cpp#L2388-L2840) separates left-button pan, right-button rotation and middle-button or wheel zoom, with axis and plane targeting. W95 keeps the existing left-button trackball and Shift-drag navigation. It adds middle-drag zoom, capture through release, remapping and independent speed controls. [These settings](camera.md#mouse-controls) reproduce the three-button arrangement. W95 pans in screen space. It does not restrict drags to hovered planes.
- [ImPlot3D axis placement](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d.cpp#L1286-L1395) derives active faces and corner pairs from the view and treats face-on views specially. [Matplotlib's 3D axes](https://github.com/matplotlib/matplotlib/blob/main/lib/mpl_toolkits/mplot3d/axis3d.py) compare the projected depths of opposing planes. [VTK's cube axes](https://vtk.org/doc/nightly/html/classvtkCubeAxesActor.html) offer inertia to limit changes during motion.
- W95 picks the rear grid faces using the signed camera direction and tests candidate axis lines against the projected box. It keeps the current edge while it remains on the outline with enough visible length and room for the scale. When the edge turns inward, W95 favors an outside edge with a similar outward direction. Visible length, free space and orientation determine the choice among comparable candidates. In a face-on view the remaining two axes keep their ticks. The third can show a range key. W95 uses its own horizontal bitmap text and layout in both projection modes.

## Choosing the plotting path

* Keep `w95_plot_spatial` for orthographic layers with a shared legend entry, projected into a conventional 2D plot. It sorts primitives and can misorder intersecting geometry.
* Use [interactive scenes](plots3d.md) for a shared camera, independent datasets and pixel-level occlusion. Submit one array of `s_w95_object3` to `w95_plot_scene3` as the first submission after plot begin. The scene, objects and referenced arrays must remain valid through plot end. Each object has its own `s_w95_series` and uses the existing plot ID, style and legend machinery.
* Use `w95_scene3_render` for a standalone geometry image and `w95_scene3_pick` for queries against its depth and ID buffers. The caller supplies the storage. Define [`W95_NO_SCENE3`](optional.md) to omit interactive scenes while retaining the original spatial plot and low-level raster functions.

## Plot types

| Feature | ImPlot3D at review | W95 at baseline | Proposed action | Current W95 status and limits |
| --- | --- | --- | --- | --- |
| XYZ paths | Strips, loops, segments, optional NaN skipping | Partial. Connected paths, patterns and breaks | Depth-test connected paths | Full. Solid, dashed and dotted strokes with adjustable width. For loops repeat the first point. Nonfinite coordinates break the path. |
| Scatter and point clouds | Scatter with per-point colors and sizes | Partial. Ten marker shapes and point colors | Add fill, outline and typed XYZ sources | Full. Twelve shapes, automatic cycling, per-point colors and scalar mapping. Size and outline are per series. |
| Sampled and parametric surfaces | Rectangular XYZ grids | Full. Grid, wireframe and bands | Interpolate scalars and colors across faces | Full. Row-major grids use a fixed diagonal. Several surfaces can share a depth buffer. Supply sampled coordinates for parametric surfaces. |
| Independent quads | Four consecutive vertices per face | None directly | Split predictably and hide the internal edge | Full. Four ordered corners per face, split along 0–2. Triangulate concave polygons in the application. |
| Independent triangles | Consecutive vertex triples | Partial. Needed explicit indices | Accept triples directly | Full. Triangle groups support flat face colors and interpolated vertex colors. |
| Indexed meshes and irregular surfaces | Indexed triangles, unsigned indices and per-index colors | Full. Indexed triangles and shared wire edges | Add normals, clipping and visible face IDs | Full. The surface and wireframe modes accept 32-bit triangle indices. Supply connectivity and transformed positions. |
| XYZ text | Rotation and pixel offset | Partial. Manually projected 2D annotations | Attach labels to depth-tested anchors | Partial. One horizontal string per object, repeatable at multiple anchors. Visibility tests the anchor alone. Rotation and offset controls are absent. |
| Images on planes | Texture reference, center and basis or corners, UVs and tint | None in 3D | Project RGBA images on arbitrary quads | Full. Four corners, optional UVs and perspective-correct interpolation. Sampling uses nearest clamped RGBA8 pixels. Prepare any tint in the source image. |

## Scientific and engineering data

| Feature | ImPlot3D at review | W95 at baseline | Proposed action | Current W95 status and limits |
| --- | --- | --- | --- | --- |
| Bars, stems and histogram heights | No dedicated 3D calls | Full for bars and stems | Reuse the baseline and box descriptors | Full for supplied samples. Bars and stems now participate in depth tests. Bin the observations before supplying histogram heights. |
| Vector fields and quiver | Paths can depict arrows | Full. XYZ origins and vectors | Reuse arrows in mixed scenes | Full. Direction and length come from each vector. Head size depends on marker size and projected length. |
| Contours and filled bands | No dedicated 3D calls | Full. Height contours and bands | Share the triangle slicing code | Full for Z levels on grids and indexed triangles. Projections onto other planes require application-generated geometry. |
| Parametric curves, trajectories, streamlines and waterfalls | Sampled paths | Partial. 3D paths and 2D flow integration | Accept multiple sampled paths | Partial. Supply the curves or offset traces. The application integrates 3D fields. |
| Error bars and uncertainty | Segments or surfaces | Partial. Path and surface primitives | Compose existing geometry | Partial. Use path breaks for separate intervals or two surfaces for bounds. Cap geometry and uncertainty calculations remain application work. |
| Voxels, volume slices and isosurfaces | Meshes and image planes | Partial. Voxels and indexed surfaces | Combine voxels, textured sections and precomputed meshes | Partial. Supply voxel centers, sampled planes or extracted isosurfaces. W95 has no volume ray marcher or isosurface extractor. |
| Solids and bounding boxes | Optional sample meshes | Partial. Axis-aligned boxes and indexed triangles | Generate reusable solid geometry | Full for boxes, spheres, discs, cones, cylinders and frustums. `w95_revolve3` fills caller buffers. Supply rotated corners for oriented boxes. |
| Clipping and cross-sections | Line clipping. Triangle clipping on roadmap | Partial. Raster bounds and height cuts | Clip primitives before perspective division | Full for clipping. Combine the XYZ limits box with up to six arbitrary half-spaces and camera near/far planes. Cuts leave open faces. Supply slice data and share the cut position with any 2D view. |

## Camera, inspection and shared controls

| Feature | ImPlot3D at review | W95 at baseline | Proposed action | Current W95 status and limits |
| --- | --- | --- | --- | --- |
| Camera and linking | Orthographic, quaternion rotation, axis and plane navigation, animated face snap | Partial. Azimuth, elevation and 2D navigation | Add direct rotation, presets and a perspective lens | Full. Trackball, orbit target, pan, cursor zoom, input locks, configurable field of view, distance and clips. Share a view to link plots. The application drives smooth turns. |
| Orientation | Initial rotation and face alignment | Partial. Caller-supplied angles | Provide standard views and shortcuts | Full. Isometric and six cardinal views, XY/XZ/YZ aliases, home reset and optional clickable axis buttons. |
| XYZ axes and fit | Log, symmetric log, callbacks, inversion, ticks, locks, auto-fit and equal scale | Partial. Rich 2D axes, manual XYZ decoration | Reuse scales, formatting and ticks | Full for one-shot fit and manual ranges. Major and minor ticks and grids, custom positions, units, decimal and exponent formats. Set `scene.fit` or call `w95_scene3_fit` when data changes. Camera motion leaves the limits intact. |
| Physical proportions | Equal units and per-axis box scale | Partial. Depends on projected plot scales | Separate data aspect from widget dimensions | Full. Equal transformed units by default, independent normalization and three scale multipliers. Use linear axes and orthographic projection for physical comparisons. |
| Legend and visibility | Toggle, hover, placement, orientation and options popup | Partial. Scroll and toggle per series, one key per spatial submission | Register each scene object separately | Full. Inside or outside, horizontal or vertical, scroll, hover, isolate and context menu. Stable keys retain visibility and permit programmatic changes. |
| Palettes and scalar ranges | Sixteen built-ins, custom maps and surface limits | Partial. Three presets, borrowed stops and passive scale | Share scientific maps and interactive ranges | Full. Sixteen W95 maps with a different catalog, user stops, discrete or continuous interpolation, reversing, linear or log normalization, exception colors and a labeled colorbar. |
| Data inspection and selection | Pixel rays, plane conversions and demo picking | Partial. Standalone pixel IDs | Return the visible object, element, XYZ and scalar | Partial. Hover, tooltip, click callback and selection marker use the visible pixel. Paths choose the nearer endpoint when both project. Surface hits use unprojected depth. Overlay vertices as scatter for direct picks. Exact ray queries and nearest vertex searches need application code. |
| Measurements | Measurement tools on roadmap | None dedicated | Compute in data coordinates | Full for distance, signed XYZ deltas and vector angles. Use normals for oriented face angles. The gallery measures two selections. Surface coordinates retain raster sampling precision. |

See the [camera and axes reference](camera.md), [scalar scales, markers and legends](colormaps.md) and [themes](themes.md). The [2D comparison](implot-comparison.md) covers shared interaction and styling in more detail.

## Rendering, performance and export

| Feature | ImPlot3D at review | W95 at baseline | Proposed action | Current W95 status and limits |
| --- | --- | --- | --- | --- |
| Depth and transparency | CPU depth ordering, alpha in the ImGui draw list | Partial. Sorted primitives and separate software depth buffer | Connect the rasterizer to all scene geometry | Full for opaque occlusion. Transparency uses approximate stippled coverage. The scene raster has hard pixel edges. |
| Surface appearance | Fill, edge and marker styling | Partial. Flat colors and separate wireframes | Allow optional shading and edges | Full. Unlit by default. Optional directional lighting uses face or vertex normals. Wire-only, solid, edge overlay and backface culling share triangle submission. |
| Data access | Typed arrays, offset and stride | Partial. XYZ structs, typed 2D views | Borrow typed views for XYZ and scalars | Full. Separate or interleaved views, getters and ordinary XYZ arrays. Keep descriptors and samples stable during replay. |
| Large scenes | Dynamic draw buffers. Automatic reduction on roadmap | Partial. Scratch storage and 2D line reduction | Avoid repeated work on static scenes | Partial. Optional [revision cache](scene-cache.md) reuses the color, depth and ID buffers. Changing data requires a new revision. Dynamic scenes still process submitted primitives. The renderer leaves 3D simplification to the application. |
| Backend integration | ImGui draw list. Dedicated GL renderer on roadmap | Full. Backend-neutral drawing | Present depth-tested results through the existing interface | Full. CPU rendering with an optional texture upload callback. The fallback draws equal-color spans and can be costly for detailed images. |
| Plot and camera export | No public plot encoder | Partial. Frame capture and native codecs | Expose plot bounds and arbitrary-size geometry rendering | Full. `w95_plot_encode` crops the captured RGBA8 frame for PNG or JPEG. For a custom resolution or a transparent background, render geometry separately and [encode PNG](images.md). Axes, legends and annotations require a decorated frame. |
| Numerical and mesh export | No dedicated exporter | None for scene objects | Stream original data and connectivity | Full for [XYZ and scalar CSV and triangle OBJ](geometry-export.md). OBJ omits materials and normals. |

## Evidence and design consequences

* [Header](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d.h) and [internals](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d_internal.h) separate persistent plot, axis and item state from the next item's specification and temporary geometry. W95 already has scoped plot IDs, a replay arena, `s_w95_series` and typed strided values. ImPlot's getters, axis links and legend callbacks also inform the [2D comparison](implot-comparison.md).
* [Core](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d.cpp) builds an ordered index stream in `SortedMoveToImGuiDrawList`. [Item renderers](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d_items.cpp) emit colored and textured primitives. A triangle-wide sort can misorder intersecting faces. W95 renders scene geometry into the existing `s_w95_raster3` with per-pixel depth, picking IDs and stipple coverage. Both mesh indices and element IDs are 32-bit. A scene can address at most `UINT32_MAX` elements, including two triangles per grid cell or quad.
* [Demo](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d_demo.cpp), [online examples](https://pthom.github.io/imgui_explorer/?lib=implot3d) and [browser demo](https://traineq.org/implot_demo/src/implot_demo.html) cover item submission, real-time data, axis constraints and ray picking. [Optional meshes](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d_meshes.cpp) contain cube, sphere and credited duck assets. No assets are imported. See W95's [spatial gallery](../demos/plots/demo_plot_spatial.h), [spatial tests](../tests/plot_spatial.c) and [API](../API.md#plotting).
* [Recent history](https://github.com/brenocq/implot3d/commits/c54525f8d46cece384cc2618761a2c55016b06db/) includes nonfinite checks, degenerate locator and custom tick fixes. [Trackball](https://github.com/brenocq/implot3d/issues/115), [measurement](https://github.com/brenocq/implot3d/issues/158), [automatic reduction](https://github.com/brenocq/implot3d/issues/123), [triangle clipping](https://github.com/brenocq/implot3d/issues/100) and [separate GL backend](https://github.com/brenocq/implot3d/issues/172) are roadmap items at the reviewed revision.

## Checking the comparison

Open **Plot Gallery → 3D → Surface survey** to compare paths, measurements and mesh occlusion in one view. Switch to **Linked cameras** to compare the solid and wireframe views. **100,000 samples** exercises raster reuse. See the [interactive gallery source](../demos/plots/demo_plot_scene.h).

The [camera tests](../tests/camera.c) cover projection and inverse conversion. The [scene tests](../tests/scene3.c) and [boundary cases](../tests/scene_edges.c) cover visible picks, clipping, interpolation and approximate transparency. The [cache tests](../tests/scene_cache.c) and [export tests](../tests/geometry_export.c) exercise invalidation and original-data output.
