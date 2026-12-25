# Technical drawings on a 2D canvas

The canvas consumes an expanding layout slot, captures input through W95 and clips everything between a successful begin and its matching end. The application owns the drawing. You can generate shapes immediately, keep arrays for repeated submission or mix the two. The widget retains no geometry or textures. See the [interactive drilling jig](../demos/demo_engineering.h) and [frame-by-frame tests](../tests/engineering.c).

## Getting started

Initialize once. These values must outlive the frame loop. Keep gesture state separate for each canvas.

```c
s_w95_canvas canvas = w95_canvas_default();
canvas.view.scale = (s_w95_point){4, -4};
canvas.home = canvas.view;
canvas.flags = W95_CANVAS_GRID | W95_CANVAS_RULERS | W95_CANVAS_READOUT;
canvas.units = "mm";
uint64_t ids[32];
s_w95_selection selection = {.ids = ids, .capacity = 32};
canvas.selection = &selection;
s_w95_point center = {0};
```

Submit inside a frame. The example uses a layer for two drawing items. A stable ID identifies the movable part. The dimension has no ID and remains passive.

```c
if(w95_canvas_begin(ctx, "Fixture", &canvas)){
    s_w95_canvas_layer layer = {.id = 1, .name = "Plate"};
    s_w95_shape shapes[] = {
        {.kind = W95_SHAPE_RECT, .id = 42, .a = {-30, -15}, .b = {30, 15}, .offset = center,
         .radius = 3, .fill = 0x529bbcffu, .draggable = true, .tooltip = "Guide plate"},
        {.kind = W95_SHAPE_DISTANCE, .a = {-30, -15}, .b = {30, -15}, .offset = center, .dimension_offset = 20}
    };
    w95_canvas_draw(ctx, &canvas, &layer, shapes, 2);
    w95_canvas_end(ctx, &canvas);

    if(canvas.committed && canvas.dragged == 42){
        center.x += canvas.drag_delta.x;
        center.y += canvas.drag_delta.y;
    }
}
```

Use the release event for one undoable change. For a live preview, save the position at press, then add the current `drag_delta` to that fixed position each frame. If capture is lost, discard any uncommitted preview. After end, `hovered`, `selected`, `changed`, `dragged`, `committed`, `cursor` and `snapped` describe this submission. All IDs are 64-bit. Zero means no object. A change made after drawing is visible on the next frame.

## Coordinates and navigation

`s_w95_view2.center` holds the world point at the viewport center. `scale` holds signed logical pixels per world unit. Negative Y gives a conventional upward Y axis. The default has positive X and Y. Screen coordinates include the client offset. Use `w95_view2_local(area, screen)` to subtract the top-left corner and add `area.x`, `area.y` to reverse it. Set an arbitrary world origin by adjusting the center. For calibrated readouts, `unit_origin` is the world point that displays as zero. `units_per_world` is positive and defaults to one. It multiplies distances and its square multiplies areas.

```c
s_w95_rect area = canvas.viewport.bounds;
s_w95_point world = w95_view2_world(canvas.view, area, (s_w95_point){100, 120});
s_w95_point calibrated = w95_canvas_units(&canvas, world);
s_w95_point original = w95_canvas_world(&canvas, calibrated);
s_w95_point pixel = w95_view2_screen(canvas.view, area, original);
```

The functions use doubles and subtract the world center before scaling. Make sure a chosen world increment is representable near that center. Screen vertices ultimately narrow to floats. Invalid transforms can return NaNs. Set `canvas.link` to a shared, initialized `s_w95_view2` to synchronize live views. Modify that shared value for programmatic changes. Each widget takes its own snapshot at begin.

| Gesture or field | Behavior |
| --- | --- |
| Wheel over viewport | Zoom about the cursor by `zoom_step` per notch, limited by `min_zoom` and `max_zoom`. The default factor is 1.2. |
| Drag empty space | Pan. Choose `pan_button` and the exact `pan_mod` combination from `W95_PLOT_SHIFT`, `W95_PLOT_CTRL` and `W95_PLOT_ALT`. |
| Shift-drag | Rectangle zoom. Configure `zoom_mod`. Zero disables it. |
| Click, Ctrl-click | Replace or toggle a selection. Attach an [ID set](visualization.md#synchronization) for multiple objects. A background click clears. |
| Ctrl+Shift-drag | Add fully enclosed object bounds to the ID set. Configure `select_mod`. Zero disables it. |
| Arrow keys, Page Up and Page Down | Pan by 10% or zoom around the center when focused. |
| Home, F, double-click | Home restores `home`. F or double-click fits all submitted geometry. |
| `reset`, `fit`, `fit_selected` | One-shot requests evaluated at begin. Fit uses the preceding submission's bounds, with 18 logical pixels of padding. A first-frame fit waits for bounds. Use `w95_view2_fit` directly for a known box. |
| `W95_CANVAS_STRETCH` | Fit axes independently. The default fit preserves equal world units on both axes and retains axis signs. |
| `W95_CANVAS_LOCK_VIEW` | Suppress user pan, zoom and reset. The wheel remains available to a parent scroll panel. |
| `W95_CANVAS_READ_ONLY` | Keep navigation and inspection, suppress object drag events. Use `w95_set_disabled` to suppress input entirely. |

`w95_view2_zoom` and `w95_view2_fit` also work outside a frame. Pass a positive viewport, finite limits and nonnegative padding. They return false on invalid requests. Fit stretches a zero-width or zero-height box according to its other axis, with unit scale for a single point.

## Shape descriptors

Submit arrays using `w95_canvas_draw(ctx, &canvas, layer, shapes, count)`. The draw call returns false for invalid shape descriptors or a failed path allocation. Other valid shapes may already be visible. Check `w95_error` for context errors. Input arrays, icons, strings and image descriptors are borrowed during submission. Keep texture handles alive through rendering.

| `kind` | Geometry |
| --- | --- |
| `W95_SHAPE_POINT` | `a` is the center. Use the existing plot marker constants and `size` as radius. |
| `W95_SHAPE_LINE`, `W95_SHAPE_ARROW` | `a` and `b` are endpoints. An arrow points at `b`. |
| `W95_SHAPE_RECT` | Opposite corners `a` and `b`. Optional `radius` rounds the corners in world units. |
| `W95_SHAPE_ELLIPSE`, `W95_SHAPE_ARC` | Opposite corners of the enclosing box. Use a square for a circle with equal axis scales. Arc angles `start` and `sweep` are radians. |
| `W95_SHAPE_POLYLINE`, `W95_SHAPE_POLYGON` | Borrow `points` and `count`. Use three points for triangles. A filled polygon must be simple, with no holes. Concave polygons use the plot ear-clipping algorithm. |
| `W95_SHAPE_BEZIER` | Four cubic control points, including endpoints. |
| `W95_SHAPE_IMAGE` | `image` supplies texture and UVs, including those from `w95_stock_icon`. Corners `a` and `b` define the extent and `fill` supplies an optional tint. |
| `W95_SHAPE_TEXT` | Single-line `text` at `a`. Set `align` to left, center or right. Size defaults to the current font line. |
| `W95_SHAPE_DISTANCE`, `W95_SHAPE_HORIZONTAL`, `W95_SHAPE_VERTICAL` | Dimension and extension lines between endpoints. `dimension_offset` is a signed distance in logical pixels along the screen normal. |
| `W95_SHAPE_AREA`, `W95_SHAPE_ANGLE` | A simple polygon or three points with the middle point as vertex. Use `text` to override a generated label. |

Use `stroke`, `fill`, `thickness`, `pattern` and alpha in the normal W95 format. If both colors are zero the active text color supplies the outline. A fill by itself suppresses an outline. Positive `rotation` is in radians about `a` before adding the world `offset`. Text rotation is applied in screen space. Set `world_size` or `world_stroke` for a size or thickness proportional to the smaller absolute axis scale. Marker radii and strokes are limited to 256 logical pixels by the shared plot primitives. Dimensions stay at UI text size. Set `precision` from 0 to 15. `w95_path_measure` returns the open length or unsigned enclosed area. `w95_angle2` returns radians. Measurements use the supplied geometry, including the original polygon vertices.

## Layers, grid and cost

Each call uses the optional `s_w95_canvas_layer`. Draw in back-to-front order. Array order within a layer and call order across layers determine painting and topmost picking. Reorder layer descriptors without moving the underlying geometry. Layer IDs and names belong to the application. `hidden` skips submission, `opacity` scales alpha (zero uses the W95 default of full opacity), `no_select` and `locked` exclude a layer from picking. Set `clip` and a world `bounds` to intersect the current scissor. Set `filter_layer` on the canvas to a nonzero layer ID to restrict interaction. A locked shape is passive.

Enable `W95_CANVAS_GRID`, `W95_CANVAS_MINOR`, `W95_CANVAS_AXES`, `W95_CANVAS_ORIGIN`, `W95_CANVAS_RULERS` and `W95_CANVAS_READOUT` independently. The plot tick generator chooses major spacing. The minor interval is one fifth of a major step. `W95_CANVAS_SNAP_GRID` uses that interval or the positive world step `grid`. Enable `W95_CANVAS_SNAP_POINT` and `W95_CANVAS_SNAP_EDGE` to include vertices and edges of pickable paths. `snap_tolerance` and hit `tolerance` are logical pixels.

The canvas rejects offscreen bounding boxes and tests candidate paths in submission order. Fit and box selection use shape geometry bounds, without stroke widths or text extents. Ellipses use 96 segments and cubics use 64. Curves are hit-tested on those segments. Paths accept up to 4,096 points per descriptor. Split long polylines at a shared endpoint. Supply a spatial index in the host for very large scenes and submit visible groups, using explicit global bounds for fit. The canvas keeps no persistent geometry index. The layer viewer uses the same navigation, clipping and selection implementation.
