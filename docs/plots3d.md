# Scientific 3D plots

[Axes and interaction](https://unix-based-system.github.io/W95/?axes) is a working [example of numerical axis controls](../demos/plots/demo_plot_axes.h). All 18 pages in the full 3D gallery share this camera. Each example retains its own view. **Linked cameras** deliberately shares one view between its two plots. The [migration guide](axes3.md) explains the original paths and how to move an application to the interactive API.

Open **Plot Gallery → 3D → Surface survey** to orbit terrain, inspect a sampled path and pick points on an indexed sphere. **Image and section planes** combines a texture, a quad and a triangle. **Solid geometry**, **Linked cameras**, **100,000 samples** and **Elevation study** demonstrate generated meshes, two views of one dataset, a cached cloud and contour bands. The [interactive examples](../demos/plots/demo_plot_scene.h) use the same public header as applications.

## Choose a rendering path

| Entry point | Best fit | State and rendering |
| --- | --- | --- |
| [`w95_plot_spatial`](../API.md#spatial-plots) | Compact orthographic layers inside an ordinary 2D plot | Supply `s_w95_camera3` by value. One submission shares a legend key and CPU depth ordering. Intersecting surfaces can be misordered. |
| [`w95_model_viewer`](model-viewer.md) | Standalone engineering viewport without required plot decorations | Use the same camera and geometry with a retained model and optional shared ID selection. |
| `w95_plot_scene3` | Interactive datasets with separate legend entries, XYZ axes, selection and clipping | Retain a camera and scene. All objects share a per-pixel depth buffer. W95 presents the result through ordinary draw commands or an application texture. |
| `w95_scene3_render` | A geometry-only view at a chosen resolution, with optional pixel queries | Supply a context, scene, objects and raster arrays. Runs synchronously, including outside a GUI frame. |
| [`w95_raster3_triangle` and `w95_raster3_line`](../API.md#per-pixel-depth-and-picking) | Custom projected geometry | Supply screen coordinates, depth, packed RGBA ink and an integer ID. The caller owns the buffers and projection. |

Define `W95_NO_SCENE3` before including the header to omit the interactive scene, camera, solid generation and geometry export APIs. The original spatial plot and low-level raster functions remain available. Neither scene path requires a graphics API or an external plotting library.

## Submit a mixed scene

Initialize one `s_w95_view3` and one zero-initialized `s_w95_scene3` per plot. Store them at stable addresses in the application and set `scene.view = &view`. Use `w95_view3_default()` once so user navigation survives subsequent frames. The following function runs inside a frame. The two objects have separate legend keys and share a single depth test.

```c
/*========================================================================*/

static bool draw_survey(s_w95 *ctx, s_w95_scene3 *scene){
    const s_w95_point3 terrain[] = {{-1, -1, 0}, {1, -1, 0.3}, {-1, 1, -0.5}, {1, 1, 0.4}};
    const s_w95_point3 stations[] = {{-0.6, -0.4, 0.5}, {0.4, 0.6, 0.7}};
    const double temperatures[] = {286, 297, 292, 301};
    s_w95_color_scale scale = {.range = {285, 305}, .map = w95_colormap(W95_MAP_VIRIDIS)};
    const s_w95_object3 objects[] = {
        {
            .series = {.label = "Temperature", .scale = &scale},
            .data = {.kind = W95_3D_SURFACE, .points = terrain, .count = 4, .rows = 2, .cols = 2},
            .scalar = w95_values(temperatures, 4)
        },
        {
            .series = {.label = "Stations", .marker = W95_MARKER_DIAMOND, .marker_size = 4},
            .data = {.kind = W95_3D_SCATTER, .points = stations, .count = 2}
        }
    };

    if(!w95_plot_begin(ctx, "Survey", 0)){
        return false;
    }

    bool submitted = w95_plot_scene3(ctx, scene, objects, 2);
    w95_plot_end(ctx);

    return submitted;
}
```

`w95_plot_scene3(ctx, scene, objects, count)` must be the first item in a successful plot scope. Submit the whole scene in one call. Supply a writable scene and camera, and an array of `count` objects. A null array is valid for zero objects. Each object needs a non-null `series.label` for registration. Set `series.key` for persistent identity when labels change. Leave the 2D axis selectors at zero.

The function returns false on invalid scope, malformed descriptors, excessive counts or registration failure. Always match a successful `w95_plot_begin` with `w95_plot_end`, even after a rejected submission. True means the scene was queued. Projection, allocation, input, rendering and callbacks run during plot end. Invalid camera parameters can leave the viewport empty. Check `w95_error(ctx)` for allocation failures after the frame.

Keep the scene, camera, object descriptors and every referenced array, label, callback, user pointer and color scale valid through plot end. Source data is read-only. W95 writes navigation state to the camera and records `area`, `hovered`, `selected` and `cache_hit` on the scene. The sample's local arrays remain alive until replay completes.

## Geometry and data layout

Set `object.data.kind` and `object.data.count`. Count is the number of source positions. Supply either `data.points[count]` as double-precision XYZ triples or leave it null and populate `object.x`, `object.y` and `object.z` with [typed numeric views](../API.md#plotting). Each view must cover the requested count. Separate arrays, byte strides into interleaved records, circular offsets and getters all use the existing `w95_value_at` rules. Getters can be called several times per sample, including during inspection.

| Kind | Inputs and interpretation |
| --- | --- |
| `W95_3D_LINE` | Consecutive pairs form a path. A nonfinite position breaks the path. Separate objects allow independently styled trajectories. |
| `W95_3D_SCATTER` | One screen-space symbol per valid position. Use for observations or point clouds. |
| `W95_3D_STEMS`, `W95_3D_BARS` | Each point is a tip above or below `data.baseline` on Z. Stems carry tip markers. Bars use positive full footprint widths `data.size.x` and `.y`. Supply precomputed bin heights for a histogram. |
| `W95_3D_ARROWS` | `data.vectors[count]` contains XYZ displacements from the source positions. Arrowhead size depends on projected length and marker size. |
| `W95_3D_VOXELS` | Each position is an occupied box center. Supply all three positive full side lengths in `data.size`. |
| `W95_3D_SURFACE`, `W95_3D_WIREFRAME` | Row-major grid or indexed triangles. A grid needs at least two rows and columns with `rows * cols == count`. An indexed mesh needs `data.triangles` and three zero-based `uint32_t` indices per triangle in `data.indices`. |
| `W95_3D_CONTOUR`, `W95_3D_BANDS` | Same grid or mesh plus `data.levels`, an increasing array of `data.level_count` finite Z thresholds. Lines follow level crossings. Bands include the intervals below and above the end thresholds. |
| `W95_3D_TRIANGLES`, `W95_3D_QUADS` | Consecutive groups of three or four positions define individual faces. Supply convex quads in perimeter order. W95 splits each along the first-to-third diagonal and suppresses that internal edge. |
| `W95_3D_IMAGE` | Four corners per plane, tightly packed top-down RGBA8 bytes in `object.rgba`, positive `width` and `height`. Default UVs are (0,0), (1,0), (1,1), (0,1). Optional `uv[count]` supplies normalized coordinates. Sampling is nearest-neighbor, clamped to texture edges and perspective-correct. |
| `W95_3D_TEXT` | One borrowed string in `object.text` repeated at each position. The plot tests visibility at the anchor and draws upright bitmap text over the scene. Glyphs carry no picking IDs. |

Grid cells split from upper left to lower right. A missing vertex leaves holes in incident faces. Rendering skips faces with out-of-range indices and skips zero-area fills. Structural errors such as an incomplete triple reject the submission. The total number of addressable elements including generated cap IDs must fit `UINT32_MAX`. Count each line segment, source triangle or sample once and each grid cell, quad or image twice. Hidden objects retain their ID ranges.

To generate reusable meshes, call `w95_revolve3` with null arrays to query vertex and triangle counts. Supply caller-owned positions, optional normals and three indices per triangle on the second call. Assign the returned counts, positions and indices to a `W95_3D_SURFACE` object and set `object.normals` for smooth lighting. `W95_SOLID_SPHERE`, `W95_SOLID_DISC` and `W95_SOLID_FRUSTUM` cover spheres, discs, cones, cylinders and truncated cones. The [solid generation example](camera.md#indexed-solids-of-revolution) gives the size and orientation contracts.

## Styling, lighting and visibility

- Set `series.color`, `fill`, `thickness`, `pattern`, `marker`, `marker_size`, `marker_fill` and `marker_outline` as appropriate. The context supplies the default palette and sizes. Scene strokes support solid, dash and dot patterns. The software raster samples at pixel centers. The plot style's stroke antialiasing applies to the drawn axes.
- To map a field, borrow a [color scale](colormaps.md) through `series.scale`. Supply `object.scalar` with one sample per vertex or use the default Z values. Solid faces interpolate scalars before mapping. Line segments use the starting sample. Contours use Z crossings and bands use level intervals even when a separate scalar is available for inspection.
- For ordinary filled surfaces, `object.faces` overrides interpolated `data.colors[count]`, which overrides the scalar map. Supply one face color per indexed or independent triangle, grid cell or independent quad. Without these sources, fills use `data.color`, then `series.fill`, then series ink. Image planes use their RGBA samples.
- Set `object.edges` to a nonzero color for a mesh outline over solid faces. Set `wire` to omit the fill. Wire-only geometry writes depth along strokes, so back edges may show through openings. Enable `cull` for consistently wound faces. Counterclockwise faces in the camera's right/up plane face the viewer. Reversing an axis can change winding.
- A zero `light` vector leaves quantitative colors unchanged. A finite nonzero vector enables directional shading with an ambient component. Faces use the cross product of their data-space edges by default. Supply `normals[count]` to interpolate vertex illumination.
- Positive `series.opacity` multiplies alpha, capped at one. Zero selects the default full opacity multiplier. The raster uses a 4 × 4 stipple pattern. Uncovered pixels retain the object behind them, including its depth and ID. This is approximate transparency. Covered pixels are opaque and later submissions win exact depth ties.
- Click a legend entry to toggle visibility, Ctrl-click to isolate or right-click for visibility commands. Use `w95_plot_set_visible(ctx, key, visible)` after submission and before plot end for programmatic changes. The [legend reference](colormaps.md#markers-and-legends) covers placement, highlighting, scrolling and persistence.

Wireframe edges use the mean endpoint scalar for an active continuous map unless explicit edge ink, face colors or vertex colors take precedence.

## Camera, axes and sections

Drag to rotate, Shift-drag to pan, roll the wheel to zoom around the pointer, drag the middle button vertically to zoom around the press position and double-click to reset. [Customize the bindings and sensitivities](camera.md#mouse-controls). Set `view.indicator = true` for corner buttons. Click an axis to face its perpendicular plane or Shift-click for the opposite side. Select fixed views with `w95_view3_preset`. Share a camera pointer to link plots and retain separate scenes for their selections.

The default is an isometric orthographic camera with XYZ ranges of −1 to 1. Set each `view.axes[i].range` or call `w95_view3_fit` on a representative set of points. For complete objects set `scene.fit = true` before submission. Plot end consumes it once before applying input, using current legend visibility. For immediate fitting, including outside a GUI frame, call `w95_scene3_fit(&scene, objects, count)`. This uses descriptor visibility, as does `w95_scene3_render`. Direct rendering does not consume `scene.fit`.

Both scene fit paths scan the eligible source geometry, including arrow endpoints, column footprints, baselines and voxel corners. They skip hidden objects, `W95_SERIES_NO_FIT`, hidden text anchors and unused indexed vertices. Fit uses the source bounds before section cuts, occlusion or clipping to the previous view. It respects manual and locked ranges. An unusable fit leaves the camera unchanged. Refit on a data change or an explicit command so the user can navigate between updates.

Equal scaling preserves proportions before projection for linear axes with unit aspect. Set `view.equal = false` for independent normalization. Changing widget width alone leaves the data proportions intact. The [camera reference](camera.md) describes logarithmic and custom transforms, engineering formatting, physical units, locks, adjustable aspect, focal points, field of view, clipping distances and screen conversion.

Borrow an optional [object transform and conservative world bounds](model-viewer.md#geometry-placement-and-materials) to place meshes and accelerate whole-object rejection. Attach a [gizmo](gizmo.md) with `scene.gizmo` to navigate with a cube.

Set `scene.clip_box` to clip data at the axis limits. Independently, `scene.planes` can point to up to six finite planes with nonzero normals. W95 keeps the intersection of the half-spaces where `dot(normal, point) + offset >= 0`. It clips in data space before applying axis transforms, then clips against near and far eye distances before perspective division. For example, a slider can move the upper boundary of a slab.

```c
s_w95_plane3 slab[] = {
    {.normal = {1, 0, 0}, .offset = 0.5},
    {.normal = {-1, 0, 0}, .offset = upper_x}
};
scene.planes = slab;
scene.plane_count = 2;
draw_survey(ctx, &scene);
scene.planes = NULL;
scene.plane_count = 0;
```

This keeps −0.5 ≤ X ≤ `upper_x`. Clipping leaves the cut open by default. Set `scene.section_color` to outline cuts. Set `object.cap` to a nonzero color for [closed convex mesh or box fills](model-viewer.md#sections-and-measurements). Each cap-enabled mesh reserves an additional picking ID. Mesh cap hits report `element == SIZE_MAX` and a NaN scalar. To show a measured cross-section, submit a sampled image or colored grid on the cut plane. The application supplies slices, isosurfaces and integrated trajectories.

## Inspection and selection

Read the scene after plot end. A valid `s_w95_hit3` reports a zero-based `object` and `element`, a data-space `point` and a `scalar`. The hovered pixel selects the nearest covered fragment. A click within two logical pixels of the press updates `selected`. Clicking empty space clears it. An optional `void select(void *user, s_w95_hit3 selected)` callback receives the result by value, including cleared selections, during plot end. Both callbacks use `scene.user`. Defer dataset mutation until replay ends.

| Object | Meaning of a hit |
| --- | --- |
| Scatter, stems, bars, arrows, voxels | Original source index and position. A bar returns its tip, an arrow its tail and a voxel its center. |
| Lines | An original endpoint of the visible segment, chosen by projected distance when both endpoints project. If both endpoints lie beyond the near or far planes, the first endpoint is used. |
| Meshes, grids, triangles, quads, contours, bands and images | Source triangle index. Integer division by two recovers a quad or grid cell. The pixel center and stored depth recover XYZ. Scalar interpolation uses the transformed source triangle. On nonlinear Z axes, interpolated raw Z can differ from the unprojected coordinate. |

A selected hit is a snapshot. Clear or refresh it after replacing or reordering data. Use `w95_distance3(first.point, second.point, &delta)` for distance and signed XYZ components, and `w95_angle3(u, v)` for the angle between two vectors in radians. Filled face hits have raster resolution. Thick edges, contours and their depth bias can shift the recovered position slightly. For exact vertex measurements use original source positions, optionally overlaid as a scatter dataset.

`hide_axes`, `hide_text` and `hide_tooltip` suppress the respective decorations. `W95_VIEW3_NO_INPUT` locks camera movement while retaining inspection. `W95_PLOT_NO_INPUT` disables the plot's scene interaction.

## Direct rendering and presentation

`w95_scene3_render(ctx, scene, objects, count, raster, background)` validates the objects, prepares the camera for the raster dimensions, clears the destination to a packed RGBA background and draws geometry. It returns false for invalid descriptors, storage or projection. A successful empty scene clears the image. Direct rendering honors each object's `W95_SERIES_HIDDEN` flag. Copy interactive visibility to the descriptors when reproducing a widget view. Axes, text, legends, tooltips, selection and upload callbacks belong to widget presentation.

`w95_scene3_pick(scene, objects, count, raster, x, y, hit)` reads a top-left-origin pixel in that raster. Keep the camera, object ordering, source data and buffers unchanged between rendering and inspection. The function returns true and writes a valid hit on success. A miss, absent ID buffer, invalid input or failed conversion returns false and clears a supplied output.

```c
enum{
    WIDTH = 320,
    HEIGHT = 240,
    PIXELS = WIDTH * HEIGHT
};

static uint8_t rgba[4 * PIXELS];
static double depth[PIXELS];
static uint32_t ids[PIXELS];
s_w95_raster3 raster = {WIDTH, HEIGHT, rgba, depth, ids};
s_w95_hit3 hit = {0};

if(w95_scene3_render(ctx, &scene, objects, count, &raster, 0)){
    w95_scene3_pick(&scene, objects, count, &raster, WIDTH / 2, HEIGHT / 2, &hit);
}
```

Supply positive dimensions and nonoverlapping arrays large enough for every pixel. RGBA8 rows are tightly packed, followed logically by the next row down. Use a separate double depth array and optional 32-bit ID array. Zero ID denotes background. Transparent black is useful for PNG output. See [native image encoding](images.md) and [CSV, OBJ and STL export](geometry-export.md).

For custom raster work, call `w95_raster3_clear(&raster, background)` first. It returns false for invalid storage. Draw triangles and lines with screen-space `s_w95_point3` vertices, a color and a nonzero ID. Both draw functions return void. Larger Z wins, so use one projection and depth convention throughout a raster. `w95_raster3_pick(&raster, x, y)` returns the stored ID or zero for an unavailable pixel.

The widget uses a context-owned raster, typically 16 bytes per logical pixel. Its optional `s_w95_texture upload(void *user, const s_w95_raster3 *raster)` callback borrows read-only pixels for that call. Return a texture handle greater than `W95_FONT_TEXTURE` and keep it valid through backend consumption of the frame. The host manages texture replacement and deletion. An absent callback or reserved handle uses the context surface renderer. An unbound surface renderer falls back to ordinary filled spans. Highly varied images can generate many spans.

By default, `scene.revision = 0` uses reusable scratch space and redraws every frame. For static data, opt in with a nonzero revision and advance it whenever borrowed data changes. An unchanged scene can reuse color, depth and IDs. Camera motion still requires a redraw. See [cache ownership and invalidation](scene-cache.md) and [zoom costs for filled geometry](scene-cache.md#zoom-and-redraw-cost). Run `make test-science` for camera, geometry, picking, cache and export checks.
