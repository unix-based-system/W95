# 3D navigation gizmo

`s_w95_gizmo3` adds a clickable cube, XYZ indicator and optional commands to the existing [camera](camera.md). It works in a standalone layout slot, a [model viewer](model-viewer.md), a scientific scene plot or a custom camera viewport. Define `W95_NO_SCENE3` to omit the entire camera subsystem.

## A camera shared by two views

Initialize once and keep these values at stable addresses. The camera owns the current rotation, lens, zoom and pan. Each visible control has its own gizmo for hover, capture and animation. There is no gizmo allocation or cleanup.

```c
s_w95_view3 camera = w95_view3_default();
s_w95_gizmo3 cube = w95_gizmo3_default();
cube.duration = 0.3;
cube.negative = true;
cube.controls = W95_GIZMO3_CONTROLS;
s_w95_scene3 plot = {.view = &camera, .gizmo = &cube};
s_w95_model3 model = {.scene.view = &camera};
```

Inside a frame, submit both in expanding layout slots. Each widget consumes one slot. The camera change made in the first slot is available immediately to the second. Changes made in the second appear in the first on the next frame.

```c
static const s_w95_point3 triangle[] = {{-1, -1, 0}, {1, -1, 0}, {0, 1, 0.6}};
s_w95_object3 plate = {
    .id = 1, .series = {.label = "Plate", .color = 0x327bcaffu},
    .data = {.kind = W95_3D_TRIANGLES, .points = triangle, .count = 3}
};

if(w95_plot_begin(ctx, "Plate coordinates", W95_PLOT_NO_LEGEND)){
    w95_plot_scene3(ctx, &plot, &plate, 1);
    w95_plot_end(ctx);
}

w95_model_viewer(ctx, "Plate model", &model, &plate, 1);
```

To attach directly to the model, assign `model.scene.gizmo = &cube` and clear `plot.gizmo`, or initialize a second gizmo for the second widget. The attached gizmo replaces the small legacy `view.indicator` buttons. Leave `scene.gizmo` null to retain the original behavior. Legacy `w95_plot_spatial` accepts its own azimuth and elevation by value. For quaternion navigation use `w95_plot_scene3` with that plot's spatial layers in `s_w95_object3.data`.

## Standalone and custom controls

`w95_gizmo3(ctx, label, &camera, &cube)` consumes one layout slot. Its return value and `cube.action` report the command for this frame, including a press and release submitted together. For a detached control the application supplies the geometry for fit commands.

```c
cube.corner = W95_GIZMO3_CENTER;
e_w95_gizmo3_action action = w95_gizmo3(ctx, "Orientation", &camera, &cube);

if(action == W95_GIZMO3_FIT || action == W95_GIZMO3_FIT_SELECTED){
    w95_model3_fit(&model, &plate, 1, action == W95_GIZMO3_FIT_SELECTED);
}
```

For a custom viewport use the two phases below. The viewport determines whether this control can receive the pointer, including the current MDI surface, popup and clip. Process the **modified** viewport when testing for scene clicks or picking. This keeps a drag that began on the cube captured through release even if it leaves the control.

```c
s_w95_viewport area = w95_view3_viewport(ctx, "Custom inspection", &camera);
w95_gizmo3_input(ctx, &camera, &cube, &area);
w95_view3_input(&camera, ctx, area);
s_w95_projection3 projection;

if(w95_view3_prepare(&projection, &camera, area.bounds)){
    w95_view3_axes(ctx, &projection);
}

w95_gizmo3_draw(ctx, &camera, &cube);
```

The standalone control and attached viewport share the camera keyboard controls, including arrows and Home. The cube acts on left press. The center of a face selects that normal, a border strip selects an edge and the corners select the eight isometric directions. Click a colored XYZ endpoint for a principal view. Hover highlights the target. The highlighted patch on the cube shows alignment with a principal, edge or corner direction. `hovered` contains the command under the pointer. For `W95_GIZMO3_ORIENT`, `direction` contains its signed data-axis components. `bounds`, `dial` and `triad` are logical screen rectangles for the whole gizmo, cube and XYZ indicator.

## Appearance and commands

| Field | Meaning |
| --- | --- |
| `cube`, `axes`, `negative` | Toggle the cube, XYZ indicator and dotted negative arms. Positive arms are labeled X, Y, Z. |
| `size`, `margin` | Logical pixels, initially 116 and 6. With both components visible, the XYZ indicator occupies an additional two thirds of the cube width. The control shrinks to fit. Panels under 36 pixels can omit the cube or indicator. |
| `corner` | `W95_GIZMO3_TOP_LEFT` by default, or `TOP_RIGHT`, `BOTTOM_LEFT`, `BOTTOM_RIGHT`, `CENTER` with the same prefix. |
| `colors[3]`, `opacity` | XYZ inks in order and overall opacity in [0, 1]. Zero hides the gizmo. The other colors come from the active theme. |
| `labels[6]` | Borrowed face strings in +X, −X, +Y, −Y, +Z, −Z order. The defaults are Right, Left, Back, Front, Top, Bottom. Use short strings. Foreshortened faces may omit text. |
| `up_axis` | Signed data axis for screen up. Use ±1 for X, ±2 for Y and ±3 for Z. The default +3 matches the camera presets. At the poles a perpendicular axis fixes the roll. Inverted axes are respected. Adjust the face strings when changing conventions. |
| `controls` | Zero by default. Combine the flags below or choose `W95_GIZMO3_CONTROLS` for all. |

The buttons use stock icons where available, with letter fallbacks and tooltips.

| Command | Behavior |
| --- | --- |
| `W95_GIZMO3_FIT` | Fit eligible visible objects in the attached widget. |
| `W95_GIZMO3_FIT_SELECTED` | Fit selected model objects or the current plot object. The view stays unchanged without a selection. |
| `W95_GIZMO3_RESET` | Restore the camera's home rotation, unit zoom and zero pan, subject to input locks. |
| `W95_GIZMO3_PROJECTION` | Toggle orthographic and perspective projection. |
| `W95_GIZMO3_AXES` | Toggle the scene's numerical axes. |
| `W95_GIZMO3_GRID` | Toggle the grid planes. The axes and grid switches set all three bits or clear them. For custom masks apply your own values after the event. |
| `W95_GIZMO3_RESTORE` | Ctrl-click saves the current orientation in `saved`. Click to restore it, falling back to `camera.home`. |

A standalone control edits the shared view. An attached model control also updates `model.axes` and `model.grid`. A standalone application's own decoration flags can follow the same command events.

## Animation and cost

The default is instant rotation. Set a positive finite `duration` in seconds and supply a monotonic `s_w95_input.time`. Keep submitting frames while `animating` is true. The default easing uses smoothstep. Set `linear = true` for constant progress. For a programmatic preset, call `w95_gizmo3_orient(&camera, &cube, (s_w95_point3){1, -1, 1}, w95_input(ctx)->time)` once. The vector points from the orbit center toward the eye. A zero or nonfinite vector fails. The transition uses the existing shortest-arc quaternion turn from the saved starting pose at absolute elapsed time. Manual input or changes to the linked rotation, pan or zoom cancel it. A disabled viewport cancels animation.

The cube always uses an orthographic orientation projection, including when inspecting a perspective scene. It shares the camera's rotation matrix and the existing plot face, stroke, marker, font and icon renderers. Only the visible cube faces are submitted, at most 27 patches. Hit testing intersects a cursor ray with a unit cube and does not read the scene raster. Moving the pointer alone has no effect on a cached scene's geometry. See the [interactive showcase](../demos/demo_gizmo.h) and [frame tests](../tests/gizmo.c).
