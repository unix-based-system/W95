# Scientific cameras and axes

The optional 3D view maps XYZ data to W95 logical pixels. It uses the same scale functions, formatters, tick generator and stroke renderer as the 2D plot engine. The original `w95_project3`, `w95_plot_spatial` and raster calls are unchanged. Define `W95_NO_SCENE3` consistently in all translation units to omit the new views.

## A camera in a viewport

Create a view once. Keep it in application state or in a typed block obtained from `w95_state` for the plot's lifetime. Each view is a plain value. Sharing its address links the cameras of different widgets. Apply the input of the active widget before preparing both projections when they must update in the same frame.

```c
s_w95_view3 view = w95_view3_default();
view.axes[0].label = "Length (mm)";
view.axes[1].label = "Width (mm)";
view.axes[2].label = "Height (mm)";
view.indicator = true;
view.minor_ticks[0] = 4;
view.perspective = true;
w95_view3_fit(&view, points, count);
```

Inside a frame, pass logical pixels directly to W95 drawing functions. To draw into a local image, prepare the projection with an origin of `{0, 0}` and the image dimensions instead. Use the same origin when unprojecting.

```c
s_w95_viewport canvas = w95_view3_viewport(ctx, "Inspection", &view);
w95_view3_input(&view, ctx, canvas);
s_w95_projection3 projection;
s_w95_point3 pixel;

if(w95_view3_prepare(&projection, &view, canvas.bounds)){
    w95_fill(ctx, canvas.bounds, w95_plot_style(ctx)->background);
    w95_view3_axes(ctx, &projection);

    if(w95_view3_project(&projection, point, &pixel)){
        s_w95_point3 recovered;
        bool valid = w95_view3_unproject(&projection, pixel, &recovered);
        (void)valid;
    }
}
```

The projection borrows the view, including its axis strings, tick arrays and callback state. Keep them alive and unchanged from successful preparation through the last use of the projection. Reprepare after resizing or changing camera or axis settings. None of the math functions allocate memory. Drawing uses the context's ordinary clip stack and draw buffers.

## Camera reference

| Call | Behavior and result |
| --- | --- |
| `w95_view3_default()` | Returns a new isometric, orthographic view with equal units, ranges from −1 to 1, all rear grids and the bounding box enabled. The optional corner buttons are off. Initialize with this function because a zero-filled view has no valid rotation, ranges or lens. |
| `w95_view3_preset(&view, W95_VIEW3_TOP)` | Sets only the rotation. The presets are `W95_VIEW3_ISOMETRIC`, `FRONT`, `REAR`, `LEFT`, `RIGHT`, `TOP`, `BOTTOM` with that prefix. `XY`, `XZ`, `YZ` alias top, front and right. Front looks along +Y with Z up. Returns void. |
| `w95_view3_orbit(&view, azimuth, elevation)` | Sets the orientation in radians with the same Z-up convention as `w95_project3`. Nonfinite angles are ignored. Returns void. |
| `w95_view3_turn(&view, goal.rotation, 0.1)` | Moves a fraction of the remaining shortest arc toward a quaternion. Pass a preset view's rotation or an application quaternion in XYZW order. Returns false for a fraction outside [0,1] or invalid rotation. For time-based easing, use `1.0 - exp(-speed * elapsed)` with nonnegative speed and elapsed seconds. |
| `w95_view3_reset(&view)` | Restores `home`, zero pan and unit zoom. To customize the initial orientation, save `view.home = view.rotation` after choosing a preset. Axis ranges, lens, aspect and target remain unchanged. Returns void. |
| `w95_view3_fit(&view, points, count)` | Reads an array of `count` XYZ values during the call. Fits unlocked axes to jointly valid samples, expands constant ranges, recenters on the fitted box, clears pan and sets unit zoom or a smaller value to accommodate a narrow perspective lens. Retains rotation and lens. Returns false without changing the view when there is no usable data or the resulting ranges are invalid. Fit once on load or repeat after changing data. A camera inside the box or custom clip distances can still exclude part of the box. |
| `w95_view3_viewport(ctx, label, &view)` | Takes one layout slot during a frame and returns an `s_w95_viewport` with the configured button capture and eligible wheel input. Borrows the label and view for the call. Returns an empty viewport for null arguments or outside a frame. Pass the result to `w95_view3_input`. |
| `w95_view3_input(&view, ctx, canvas)` | Consumes the supplied viewport action and wheel value with the current frame's mouse state. Returns true when it handles a rotation, pan, reset, view switch or zoom change. Drag to rotate a virtual trackball, Shift-drag to pan and use the wheel to zoom around the cursor. Double-click to reset. With `indicator` enabled, click X/Y/Z for a perpendicular view and Shift-click for the opposite side. Buttons require 150 × 98 logical pixels. |
| `w95_view3_prepare(&projection, &view, area)` | Caches the rotation matrix, transformed axis intervals, scale and viewport center. Returns false for empty bounds, invalid rotation, lens or range, and unrepresentable scale. Only use the output on success. |
| `w95_view3_project(&projection, world, &pixel)` | Projects one data point, returning false for invalid transforms, nonfinite results or clipping in depth. XY can lie outside the viewport. Pixel Z is negative eye distance for orthographic projection and reciprocal eye distance for perspective. Larger means closer. |
| `w95_view3_unproject(&projection, pixel, &world)` | Returns XYZ in original data units using pixel XY and the depth returned by projection or the rasterizer. Returns false for nonfinite or clipped coordinates. Use pixel centers for a sampled depth buffer, for example `{x + 0.5, y + 0.5, depth}`. XY alone describes a ray and cannot determine a unique point. |
| `w95_view3_axes(ctx, &projection)` | Draws a clipped box, selected grids, axes, ticks, labels and optional corner buttons during an active frame. Returns void. Draw before the data when grids should appear behind it. The overlay uses the current plot style and has no depth buffer. Labels outside the clip or colliding with earlier labels can be omitted. |
| `w95_distance3(a, b, &delta)` | Returns Euclidean length in data units and optionally writes the signed components of `b - a`. Pass `NULL` to skip the components. Use the original points for measurements. Nonfinite coordinates or an unrepresentably large distance can yield NaN or infinity. |
| `w95_angle3(u, v)` | Returns the unsigned angle in radians between two direction vectors, or NaN for nonfinite or zero vectors. Pass face normals for the angle between oriented surfaces. Use `w95_distance3(origin, end, &u)` to construct a direction by subtraction. |

## Navigation cube

For clickable faces, edges, corners and XYZ endpoints, attach a [navigation gizmo](gizmo.md) to a scene or model. Initialize `s_w95_gizmo3 cube = w95_gizmo3_default();` once and set `scene.gizmo = &cube;` or `model.scene.gizmo = &cube;`. The gizmo shares the view's rotation, pan and zoom. Each attached control keeps its own hover and animation state. It replaces the legacy indicator buttons in that viewport. A standalone `w95_gizmo3` can also drive the same camera from a separate layout slot.

## Physical proportions and navigation

The default `equal = true` gives identical units the same length along X, Y and Z before rotation and projection. With nonlinear transforms, equality refers to transformed units. For measured geometry use linear axes, unit aspect and orthographic projection. Set `equal = false` for independent normalization to a cube. The three positive `aspect` values multiply the resulting side lengths in either mode. A wider widget adds horizontal space without stretching the image.

The half-diagonal of the scaled box is one camera unit. By default the target is its center. Set `use_target = true` and `target` to orbit a particular data point. The normalized quaternion `rotation` maps scaled data to camera right, up and toward the eye. Pan is in fractions of the shorter viewport side, positive right and down. Zoom multiplies the projected scale. The default eye distance is 3.2 and the near/far distances are 0.01 and 100. Use positive `distance`, `near_clip` and `far_clip` with near less than far. Perspective `fov` covers the shorter viewport dimension in radians and defaults to π/4. Use a value strictly between zero and π.

## Mouse controls

Scene plots handle camera input internally. For custom drawing use the viewport pair shown above. The generic `w95_viewport` captures only the left button. Give each independent plot a distinct ID and its own view. A drag stays with the plot where it began through release, even outside the plot.

| Gesture | Default | Settings on `s_w95_view3` |
| --- | --- | --- |
| Rotate the trackball | Left drag | `rotate_button`, `rotate_mod`, `rotate_sensitivity` |
| Pan in screen space | Shift + left drag | `pan_button`, `pan_mod`, `pan_sensitivity` |
| Zoom around the press position | Middle drag up to zoom in, down to zoom out | `zoom_button`, `zoom_mod`, `zoom_sensitivity` |
| Zoom around the cursor | Wheel | `wheel_mod`, `zoom_sensitivity` |

Choose `W95_MOUSE_LEFT`, `W95_MOUSE_MIDDLE` or `W95_MOUSE_RIGHT` for each drag, or `W95_MOUSE_COUNT` to disable it. Combine required modifiers with `|` using `W95_PLOT_SHIFT`, `W95_PLOT_CTRL` and `W95_PLOT_ALT`. Zero requires no modifiers. Extra modifiers are allowed. A binding requiring a superset of the keys takes precedence on the same button. Avoid identical combinations, which favor zoom, then pan, then rotation. Changing modifiers during a drag switches gestures.

Sensitivities multiply the incremental rotation angle, screen displacement or zoom steps. All default to 1, use 1 for nonpositive or nonfinite values, and cap at 16. One wheel step multiplies zoom by 1.15 at the default speed. Dragging the shorter viewport dimension corresponds to 12 steps. Interactive zoom stays between 0.00001 and 100000.

The [ImPlot3D input handler](https://github.com/brenocq/implot3d/blob/c54525f8d46cece384cc2618761a2c55016b06db/implot3d.cpp#L2388-L2840) uses separate buttons for pan, rotation and zoom, and can constrain interaction to hovered axes or planes. W95 keeps its free quaternion trackball and screen-space pan. To use the same three buttons, slow rotation and reserve unmodified wheel scrolling for the parent, set these fields after initialization.

```c
view.rotate_button = W95_MOUSE_RIGHT;
view.pan_button = W95_MOUSE_LEFT;
view.pan_mod = 0;
view.rotate_sensitivity = 0.75;
view.wheel_mod = W95_PLOT_CTRL;
```

Combine `W95_VIEW3_NO_ROTATE`, `W95_VIEW3_NO_PAN`, `W95_VIEW3_NO_ZOOM`, `W95_VIEW3_NO_WHEEL` and `W95_VIEW3_NO_RESET` in `flags`. Locking pan fixes the projected target during zoom. Locking zoom disables both drag and wheel. Double-left-click resets only unlocked components. The indicator requires rotation to be enabled. Programmatic setters remain available.

Left clicks pick scene data. Indicator presses, resets and drags that move more than two logical pixels suppress picking. `W95_VIEW3_NO_INPUT` locks the camera while retaining scene picking. Use `W95_PLOT_NO_INPUT` on the plot to disable both.

## Axes

Each `axes[i]` is an ordinary `s_w95_axis`. Use indices 0, 1, 2 for X, Y, Z. Provide finite ascending ranges. Use `W95_AXIS_INVERT` for reversal. Logarithmic ranges require positive endpoints. Custom scales need increasing forward and inverse functions defined on the data. A shared `W95_AXIS_ENGINEERING` formatting flag uses exponents divisible by three for 2D and 3D labels. Precision specifies decimal places as for `W95_AXIS_SCIENTIFIC`. A formatting callback overrides both flags. Add units directly to the label.

```c
view.axes[2] = (s_w95_axis){
    .label = "Pressure (Pa)", .range = {1, 100000}, .scale = W95_SCALE_LOG,
    .flags = W95_AXIS_MANUAL | W95_AXIS_ENGINEERING, .precision = 1
};
view.tick_step[2] = 1.0;
view.minor_ticks[2] = 3;
view.planes = 4u;
```

Automatic ticks use the common tick generator. Positive `tick_step[i]` specifies spacing in transformed units, with up to 64 generated major ticks. Explicit `ticks`, `tick_count` and optional `tick_labels` override that spacing. Minor ticks subdivide consecutive major ticks evenly in transformed space, up to 16 per interval. Hide individual decorations with `W95_AXIS_NO_GRID`, `W95_AXIS_NO_LABELS` or `W95_AXIS_NO_TICKS`. Set bits 1, 2 and 4 in `hidden_axes` to suppress the X, Y and Z decorations. The same bits in `planes` show the YZ, XZ and XY rear grids, respectively. `box` selects the remaining outline edges. Zero `box_color` uses the style's grid ink.

Manual or locked axes retain their entire range on fit. Other axes use `min_span`, `max_span` and `limits` during fitting. `W95_AXIS_LOCK_MIN` and `W95_AXIS_LOCK_MAX` override the corresponding fitted endpoints. Panning and zooming move the camera without rewriting data limits. Use a shared view or copy axis ranges explicitly for synchronization. The 2D-specific `link`, opposite placement and orthogonal range fitting options do not control the camera.

### Grid and label controls

Numerical labels start enabled. Choose [intervals, precision and units](ticks.md) in data coordinates. A positive `tick_density[i]` multiplies the automatic interval target. Values above one ask for more ticks. Manual spacing and explicit positions override the density. A short projected axis can show fewer values than the generator returns. Reversing an axis changes its direction without changing tick values.

| Field | How to use it |
| --- | --- |
| `hidden_axes` | Set bits X = 1, Y = 2 or Z = 4 to suppress that axis's title, line, ticks, values and associated gridlines. The other masks below use the same bit order unless noted. |
| `hidden_major_ticks`, `hidden_minor_ticks`, `hidden_axis_lines` | Hide individual marks or the foreground line. An enabled box can still draw its own outline on the same edge. `W95_AXIS_NO_TICKS` suppresses both mark sizes. `W95_AXIS_NO_LABELS` leaves the title visible. |
| `planes` | Select rear planes by their normals. The mask for YZ is 1, XZ is 2 and XY is 4. Set zero for no planes. In `axes[i].flags`, `W95_AXIS_NO_GRID` hides the gridlines generated by one scale on all planes. |
| `minor_grid` | Enable subdivisions for the selected scales. Set `minor_ticks[i]` to the count between adjacent major positions. Minor gridlines can be visible even when the marks are hidden. |
| `grid_pattern`, `minor_grid_pattern` | Use `W95_PATTERN_SOLID`, `W95_PATTERN_DASH` or `W95_PATTERN_DOT`. The defaults are solid major and dotted minor lines. |
| `grid_color`, `minor_grid_color`, `grid_opacity`, `minor_grid_opacity` | Zero colors inherit plot grid ink. Opacities multiply alpha from 0 to 1 and default to 1 and 0.5. |
| `highlight_origin`, `origin_color` | Draw solid lines at zero within each enabled range, including when no automatic tick falls at zero. Zero ink selects the theme accent. |
| `box`, `box_color`, `hidden_box_edges` | Toggle the outline, override the grid color or hide particular edges. Bits 0–3 describe X-parallel edges, 4–7 Y-parallel, 8–11 Z-parallel. Within each group, order the other two dimensions by axis index. Add 1 for the first dimension at its maximum and 2 for the second at its maximum. Bit 9 is the Z edge at maximum X and minimum Y. |

For a lightly annotated measurement view, keep the XY plane, give X three minor marks per interval and hide the Y marks while keeping its numbers.

```c
view.planes = 4u;
view.minor_ticks[0] = 3;
view.minor_grid = 1u;
view.minor_grid_opacity = 0.35f;
view.hidden_major_ticks = 2u;
view.hidden_minor_ticks = 2u;
view.hidden_box_edges = 1u << 9;
view.highlight_origin = true;
view.axes[0].label = "Travel (mm)";
view.axes[0].flags |= W95_AXIS_DECIMAL;
view.axes[0].precision = 2;
```

Set `scene.hide_axes = true` to skip the axis decorations including the legacy preset buttons. A separately attached navigation gizmo remains visible. Clear `scene.gizmo` to hide it. Use `hide_text` for XYZ text objects and `hide_tooltip` for inspection. Use `w95_scene3_render` when you only need geometry.

### Placement and fitting

The scene draws rear gridlines and the outline before the data. Axis lines, tick marks, horizontal glyphs, bold titles and preset buttons follow the raster. During rotation each axis stays on its current outside edge while that edge remains visible and has room for a scale. When a face turns away, W95 prefers a replacement edge on the same side of the projected box. Reset restores the initial layout.

Tick marks stay at their projected data positions. If a number would overlap another label, the legend or a preset button, W95 tries moving the text a few pixels along the axis or farther out. It reuses the offset while it still fits. If the axis points into the screen, leaves the plot or lacks room for its title or any automatic numbers, a compact range key can appear in the corner. With custom positions the key shows just the title. Very small panels can omit annotations. Zooming never reinterprets screen coordinates as data values.

`w95_view3_axes` draws both passes together for custom drawing. Use distinct `w95_push_id` scopes for independent standalone views, matching each push with `w95_pop_id`. Scene plots already scope the [cached ticks and edge preference](scene-cache.md#axis-layout) by plot ID.

Set `scene.fit = true` at initialization or when requested. A plot consumes the flag once and fits the eligible objects using their current legend visibility. Call `w95_scene3_fit(&scene, objects, count)` to use object flags immediately and get a success result. Both paths use [source bounds](plots3d.md#camera-axes-and-sections) including box widths and arrow tips, clear pan and `use_target`, and keep the orientation. Use `w95_view3_reset` to restore the saved orientation without changing data limits.

## Indexed solids of revolution

`w95_revolve3(solid, points, normals, capacity, indices, triangle_capacity, &vertices, &triangles)` produces ordinary indexed geometry in data units. The function neither retains pointers nor allocates. Use distinct caller-owned output arrays. Keep them alive through every plot submission that references them. Reuse unchanged meshes across frames.

Start with a zero-initialized `s_w95_solid3`. Set a positive finite `radius`, a finite `a` and at least three angular `slices`. All shapes use outward-facing triangle winding. Normals are optional, unit length, and discontinuous at cap rims.

| Kind | Geometry and settings |
| --- | --- |
| `W95_SOLID_SPHERE` | Center `a`. Set `stacks` to at least two latitude intervals. Each pole uses a single vertex. |
| `W95_SOLID_FRUSTUM` | Closed solid from base center `a` to distinct top center `b`. Set `top_radius` to zero for a cone, equal to `radius` for a cylinder, or another positive value for a truncated cone. The tip has one normal per slice. |
| `W95_SOLID_DISC` | Disc centered on `a` with its positive normal pointing toward a distinct `b`. |

Pass all three array pointers as `NULL` for a size query. Both size outputs are required and distinct. For generation, supply `capacity` elements in `points` and in `normals` if present. Reserve **three** `uint32_t` elements per unit of `triangle_capacity`. Both calls return true on success. Invalid parameters, counts outside index or size limits, insufficient capacity or nonfinite generated geometry cause failure. Insufficient capacity leaves the arrays unchanged and reports the required counts. Discard partial geometry after any generation error. Construct small objects near the origin when large offsets would round neighboring coordinates together.

```c
s_w95_solid3 cone = {
    .kind = W95_SOLID_FRUSTUM, .a = {0, 0, 0}, .b = {0, 0, 2},
    .radius = 0.5, .slices = 16
};
s_w95_point3 points[49], normals[49];
uint32_t indices[3 * 32];
size_t vertices, triangles;

if(w95_revolve3(cone, points, normals, 49, indices, 32, &vertices, &triangles)){
    w95_view3_fit(&view, points, vertices);
}
```
