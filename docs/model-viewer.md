# Inspecting a 3D assembly

`w95_model_viewer` takes one layout slot and displays a borrowed array of `s_w95_object3` descriptors. With a default camera and a zero-initialized viewer it presents geometry on the plot background. Enable axes, a reference grid, object labels or a [navigation gizmo](gizmo.md) independently. The [spindle demo](../demos/demo_model.h) combines indexed solids, a textured decal, multiple selection, dimensions and a movable cutting plane.

The viewer and [scientific scene plots](plots3d.md) share their projection, clipping, rasterizer, depth and picking buffers, revision checks and presentation path. Use the same camera and geometry with either interface. Define `W95_NO_SCENE3` consistently to omit both.

## First frame and retained state

Keep the camera and model at stable addresses. Initialize once before entering the frame loop.

```c
s_w95_view3 camera = w95_view3_default();
s_w95_model3 model = {
    .scene = {.view = &camera, .fit = true, .revision = 1}
};
```

Inside a frame, submit the viewer in any layout client. The call consumes its data synchronously. A successful return indicates presentation. Check `model.changed` for a selection change.

```c
const s_w95_point3 centers[] = {{-3, 0, 0}, {3, 0, 0}};
const s_w95_object3 parts[] = {
    {.id = 10, .series = {.label = "Mount", .color = 0x4488ccffu},
     .data = {.kind = W95_3D_VOXELS, .points = centers, .count = 1, .size = {4, 5, 2}}},
    {.id = 20, .series = {.label = "Guide", .color = 0xcf903effu},
     .data = {.kind = W95_3D_VOXELS, .points = centers + 1, .count = 1, .size = {3, 2, 4}}}
};

w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});

if(w95_model_viewer(ctx, "Fixture", &model, parts, 2) && model.changed){
    printf("Active part %llu\n", (unsigned long long)model.selected_id);
}
```

The function returns false outside a frame, inside a plot, for an invalid camera, invalid geometry descriptors, an empty or oversized layout slot, or a failed allocation or upload. Layout measurement can leave a newly added slot empty for one frame. Submit it again on subsequent frames. A null array is accepted when the count is zero. Keep descriptors, arrays, strings, callbacks, transforms, color scales and related state valid and unchanged through the call. Defer source mutations until the call returns. No geometry arrays are retained or modified.

## Navigation and selection

* Drag to orbit, Shift-drag to pan and use the wheel to zoom around the cursor. Middle-drag zooms around the press position. Double-click or Home restores the home orientation, pan and zoom. Focused arrow keys rotate, Shift-arrows pan and the focused camera accepts keyboard zoom. See [camera settings and bindings](camera.md) for projection, orbit center, lens, near and far planes, inversion and locks.
* Set `model.scene.fit` or `model.fit_selected` to fit once on the next submission. For an immediate fit, use `w95_model3_fit(&model, parts, 2, true)` for selected parts or pass false for all. The camera keeps its orientation. Hidden objects and `W95_SERIES_NO_FIT` are skipped. A failed fit leaves the camera unchanged.
* Each positive `object.id` identifies an object across reordering. Zero defaults to one plus its array index. Choose unique nonzero IDs when sharing a selection. Zero in `model.hovered_id` and `model.selected_id` means no hit or selection. For a single selection an application can write `model.selected_id` directly.
* For multiple selection supply `model.selection` with a persistent `s_w95_selection` and ID storage. A click replaces, Ctrl-click toggles and a click on background clears. The last ID remaining in the set becomes `selected_id`. An unselectable object still occludes the geometry behind it and can report hover. Set `object.unselectable` to ignore clicks on that object. Set `object.tooltip` for a custom caption or `model.scene.hide_tooltip` to suppress readouts.
* `model.scene.hovered` contains the frontmost covered fragment under the pointer. `model.scene.selected` and the optional `scene.select(scene.user, hit)` callback report click snapshots. A deselected hit or background click reports an invalid hit. The ID set is authoritative after programmatic changes or a data reorder. A new highlight appears on the next submission. See [inspection conventions](plots3d.md#inspection-and-selection) for triangle indices, line endpoints and raster precision. The standalone viewer additionally unprojects the visible face of bars and voxels. Its element index still identifies the source sample.
* Give each viewer a distinct label and a separate model. Link cameras by assigning the same `scene.view` pointer. Link object selection to another viewer, a layer display, canvas or property table by sharing the selection. Controls submitted earlier in the frame see changes on the next frame.

```c
uint64_t ids[16];
s_w95_selection selected = {.ids = ids, .capacity = 16};
s_w95_gizmo3 gizmo = w95_gizmo3_default();
gizmo.corner = W95_GIZMO3_TOP_RIGHT;
gizmo.controls = W95_GIZMO3_CONTROLS;
model.scene.gizmo = &gizmo;
model.selection = &selected;
```

Keep these values alive across frames. The widget uses the current clip, keyboard focus, active window, modal and button capture rules. The gizmo shares the viewport gesture and consumes its own input first.

## Geometry, placement and materials

Use [scene object layouts](plots3d.md#geometry-and-data-layout) for clouds, paths, arrows, independent triangles or convex quads, grids, indexed meshes, boxes, image planes, text, contour data and bands. Triangulate arbitrary surfaces before submission. `w95_revolve3` builds sphere, cylinder, cone, truncated cone and disc meshes in caller storage. `W95_3D_IMAGE` uses four corners, RGBA8 and optional UV coordinates. A series name, scalar scale, face colors, optional vertex normals and light describe presentation. Set `series.flags |= W95_SERIES_HIDDEN` to suppress an object.

For assemblies, build transforms once per pose change. Use a null parent for a root transform. Translation follows rotation and component scale. A child composes the parent's transform with the local pose, so multiple objects can share a parent. Rotation is an XYZW quaternion. Scales must be finite and nonzero. A failed construction leaves the destination unchanged.

```c
s_w95_transform3 parent, child;
s_w95_quat3 identity = {0, 0, 0, 1};
s_w95_point3 unit = {1, 1, 1};

if(w95_transform3(&parent, NULL, (s_w95_point3){8, 0, 0}, identity, unit) &&
   w95_transform3(&child, &parent, (s_w95_point3){0, 0, 4}, identity, unit)){
    s_w95_object3 mounted = parts[0];
    mounted.transform = &child;
    s_w95_point3 world = w95_transform3_point(&child, centers[0]);
    (void)world;
    w95_model_viewer(ctx, "Mounted", &model, &mounted, 1);
}
```

The object borrows the resulting matrix. Recompose children when a parent moves. Position, arrow direction, generated box geometry and inverse-transpose normal transforms are applied during rendering. Reflections can change winding with culling enabled. Explicit scalar values remain attached to vertices. The default Z scalar uses transformed coordinates. [Geometry exchange](geometry-export.md) writes the original local coordinates.

Use `w95_object3_bounds(&object, bounds)` to compute three world-space `s_w95_range` intervals from source geometry, including generated box corners and arrow endpoints. This scan ignores visibility and clipping. For large static objects, retain these intervals and supply `object.bounds = bounds` to avoid rescanning for decorations and enable conservative offscreen rejection. Refresh the bounds whenever geometry or transforms change. They must enclose all visible geometry. Custom axis transforms, arrowheads and corners crossing a depth boundary bypass this rejection.

## Appearance

| Field | Effect |
| --- | --- |
| `mode` | `W95_MODEL_SOLID` preserves per-object styling. `W95_MODEL_WIRE`, `W95_MODEL_EDGES`, `W95_MODEL_TRANSPARENT` and `W95_MODEL_POINTS` request outlines, overlaid edges, half coverage or all source positions as markers. Point mode changes picking to source vertices. |
| `mode` and `light` | `W95_MODEL_FLAT` uses face normals. `W95_MODEL_SMOOTH` interpolates lighting from supplied normals, falling back to flat faces. Both accept a world light direction. `W95_MODEL_UNLIT` removes lighting. |
| Debug modes | `W95_MODEL_NORMALS` encodes surface normal XYZ components as RGB. `W95_MODEL_DEPTH` maps the range of covered raster depths to gray. Perspective depth is reciprocal eye distance. |
| `axes`, `grid`, `ground`, `background` | Enable numerical axes and rear grids separately. A nonzero ground color draws the projected lower-Z face behind the geometry. Zero background uses the current plot style. |
| `labels`, `legend`, `boxes`, `dimensions` | Optional name annotations, a compact read-only swatch key, axis-aligned world bounds and dimensions in `units`. Labels use the existing axis collision checks. Crowded labels may be omitted and the legend stops at the viewport bottom. |
| `highlight`, `edges`, `hide_highlight` | Override selected and ordinary edge colors, or suppress the selection highlight. |
| `scene.gizmo`, `scene.hide_text` | Attach a separate gizmo state or suppress text objects. For a clean viewport leave the decorations disabled and set `scene.hide_text`, `scene.hide_tooltip` and `hide_highlight`. The normal keyboard focus indicator remains available. |

For a scalar map supply `object.scalar` and `object.series.scale`. Draw a matching interactive colorbar with `w95_colorbar(ctx, "Field", &scale, "K")` in another slot. Transparency uses a deterministic 4 × 4 screen-door mask. Covered pixels have opaque color, depth and picking IDs. Holes retain the farther geometry. This is a coverage approximation. There is no sorted or order-independent alpha blending.

## Sections and measurements

`scene.clip_box` clips to the three axis intervals. Supply up to six additional planes, keeping the side where the dot product plus offset is nonnegative. Planes are in world coordinates after object transforms. For example, use an ordinary slider to move the upper X boundary.

```c
w95_slider(ctx, "Cut X", &cut_x, -10, 10);
s_w95_plane3 plane = {{-1, 0, 0}, cut_x};
model.scene.planes = &plane;
model.scene.plane_count = 1;
model.scene.section_color = 0xf64b18ffu;
model.show_planes = true;
w95_model_viewer(ctx, "Section", &model, parts, 2);
model.scene.planes = NULL;
model.scene.plane_count = 0;
```

Here `cut_x` is a retained float. The dashed plane outline follows the fitted axis box. `section_color` highlights triangle cuts in the depth buffer. Set `object.cap` to a nonzero fill color for a **single closed convex mesh** of triangles, quads or an indexed surface, or a dataset of independent boxes. A fan from a boundary point fills each cut and the remaining planes clip that fan. Generated mesh caps return `hit.element == SIZE_MAX`, world XYZ and a NaN scalar. Box caps retain the box index. The caller guarantees convexity and closure. Separate disconnected parts into separate objects. Leave caps off for open, concave or nonmanifold surfaces. Their cross-sections require application triangulation. Wireframe omits caps.

Supply `model.measurements` and `measurement_count` with a borrowed array of `s_w95_measure3`. Give each annotation world points `a` and `b`, a label precision of 0–15 decimal places, optional units, color and pixel offset. `w95_measure3_value(&m)` returns Euclidean distance or the distance projected to XY, XZ or YZ for the corresponding `W95_MEASURE3_*` kind. `W95_MEASURE3_ANGLE` uses the rays from `b` toward `a` and `c` and returns radians. Invalid inputs give NaN. `w95_measure3_draw(ctx, &projection, &m)` draws an overlay using the same measurements, with angles labeled in degrees. Values use world coordinates before projection. For precision metrology use the original vertices. A raster hit is sampled at a pixel center.

## Storage and cost

Each context keeps descriptor scratch space plus one growable raster per viewer ID. A raster uses 16 bytes per logical pixel on a platform with 8-byte doubles, plus a small key. `max_pixels` defaults to 8,388,608 logical pixels. Set a smaller limit before submission for a constrained device. The [scene cache](scene-cache.md) compares size, camera, cuts, transforms, bounds, styling and resolved highlight. Increment `scene.revision` for changed borrowed contents. Zero forces fresh rendering while retaining the allocated viewer buffers. Viewport clipping and zoom never alter source arrays.

The shared surface renderer caches textures. A custom `scene.upload` can override presentation and then owns its returned texture. With no renderer the context emits equal-color spans. Highly varied rasters can require large draw buffers in this fallback. Call `w95_scene3_drop_cache(ctx, id)` between frames to retire a viewer early, using the ID saved from `w95_last_widget_id(ctx)` just after submitting a focusable viewer. Otherwise context destruction releases its storage. Destroy the rendering adapter while its context and graphics device are still valid.

Run `build/test-model_viewer --bench` after building the [standalone test](../tests/model_viewer.c). The benchmark times a 320 × 240 slot with a mock surface callback and 1,024 warm presentations. It includes the GUI frame and CPU rasterizer, excluding GPU transfer and display synchronization. The point case includes the initial fit. The mesh case reuses the fitted camera. Measurements are specific to the machine and compiler.

One Linux x86-64 run used an Intel Core i7-7700K and GCC 15.2 at `-O2`. The table gives the median of three runs of the benchmark. The warm values are best-case CPU timings for an unchanged camera and data.

| Geometry | First presentation | Warm mean per frame | Total context bytes |
| --- | ---: | ---: | ---: |
| 65,536 points | 36.056 ms | 0.00092 ms | 1,524,664 |
| 130,050 triangles | 27.287 ms | 0.00100 ms | 1,524,664 |
