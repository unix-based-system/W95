# Building visualization widgets

[Open the engineering demo](https://unix-based-system.github.io/W95/?engineering) · [API index](../API.md) · [Verification and design review](visualization-review.md)

The five widgets use the same frame, layout, clipping, focus and drawing API as the rest of W95. Start with the widget closest to the data. A custom widget can combine these parts without adding a window manager, input loop or rendering engine.

| Data or task | Starting point | State to keep between frames |
| --- | --- | --- |
| Drawing or geometry editor | [Canvas](canvas.md) | One `s_w95_canvas` per control, plus the application's geometry |
| Ordered sections | [Layers](layers.md) | `s_w95_layer_view`, layer data and visibility |
| Meshes and point samples | [Model viewer](model-viewer.md) | `s_w95_model3`, a camera, source buffers and their revisions |
| Camera commands | [Gizmo](gizmo.md) | One `s_w95_gizmo3` per control, with the camera it operates |
| Scalar or color pixels | [Scientific image](scientific-image.md) | An initialized `s_w95_image_viewer`, source descriptor and optional regions |
| Custom CPU raster | [Surface presentation](#surface-presentation) | A stable scoped ID and a complete top-down RGBA8 buffer |

## A custom probe widget

A canvas already supplies navigation, grid generation, focus, clipping, snapping and events. This example adds a screen-sized direction indicator to a selectable point. All coordinates passed to W95 drawing functions are logical pixels. The probe position can remain in double precision up to the final transform.

```c
/*========================================================================*/

static bool probe_widget(s_w95 *ctx, const char *label, s_w95_canvas *canvas, s_w95_point probe){
    if(!w95_canvas_begin(ctx, label, canvas)){
        return false;
    }

    s_w95_shape mark = {
        .id = 1, .kind = W95_SHAPE_POINT, .a = probe, .size = 5,
        .fill = W95_COLOR_ORANGE, .tooltip = "Probe"
    };
    w95_canvas_draw(ctx, canvas, NULL, &mark, 1);

    if(canvas->hovered == mark.id){
        s_w95_point tip = w95_view2_screen(canvas->view, canvas->viewport.bounds, probe);
        s_w95_point start = {tip.x + 32, tip.y - 22};
        w95_annotation_arrow(ctx, start, tip, w95_style(ctx)->text, 1, 7);
    }

    w95_canvas_end(ctx, canvas);

    return canvas->changed;
}
```

Initialize with `w95_canvas_default()` once. Submit the widget inside a window, tab or [layout container](layout.md). Pass a different label or push a distinct ID scope for every visible instance. A caller can retain descriptors, a spatial index and per-document edit history. Submit only the visible subset if the application maintains bounds for fitting. A custom tool can use `w95_path_hit`, `w95_polygon`, `w95_screen_segment`, `w95_dimension` and the ordinary W95 text and texture commands within the same clip.

### Lower-level views

Use `w95_viewport(ctx, label, take_wheel)` to take one slot with left-button capture. For an explicit subrectangle inside a slot, use `w95_viewport_input(ctx, id, rect, button, take_wheel)`. The latter performs no layout. Register one interactive owner for each area and avoid submitting a second overlapping input target for a passive overlay.

Use the returned `action.hovered`, `pressed`, `held`, `released`, `clicked` and `focused` to route gestures. The initially captured button stays active through the gesture. Opting into wheel input consumes it only on a hovered control. Gate shortcuts on focus and end an abandoned drag when capture disappears. The [focus manager](focus.md) handles modal and overlapping windows. A raw viewport leaves painting to the caller. Push its clip before drawing and pop only after a successful push.

```c
s_w95_viewport panel = w95_viewport(ctx, "Line scan", false);

if(w95_push_clip(ctx, panel.bounds)){
    w95_fill(ctx, panel.bounds, w95_style(ctx)->field);
    w95_surface_update(ctx, w95_last_widget_id(ctx), panel.bounds, rgba, dirty);
    w95_pop_clip(ctx);
}
```

Here `rgba` must match the current dimensions of the slot. Compute or resize the source before presentation. Use the same ID across frames and give simultaneous panels different IDs. Check the return value when upload failure must be shown to the user.

## Synchronization

The application decides what the views have in common. Share only the fields whose meaning agrees across views. For example, initialize this group once at stable addresses.

```c
uint64_t ids[32];
s_w95_selection parts = {.ids = ids, .capacity = 32};
s_w95_canvas drawing = w95_canvas_default();
s_w95_canvas detail = w95_canvas_default();
s_w95_view2 position = drawing.view;
s_w95_layer_view layers = w95_layer_defaults();
s_w95_view3 camera = w95_view3_default();
s_w95_model3 model = {.scene.view = &camera, .selection = &parts};
s_w95_scene3 plot = {.view = &camera};
s_w95_image_navigation scan = {0};
s_w95_image_viewer left = {.link = &scan};
s_w95_image_viewer right = {.link = &scan};

drawing.link = detail.link = &position;
drawing.selection = detail.selection = layers.canvas.selection = &parts;
```

- A shared `s_w95_view2` means the same world center and signed pixels per unit. Two different panel sizes show different extents. A layer diagram has its own display coordinates, so the example links only its selection.
- A shared `s_w95_view3` keeps camera changes synchronized. Share a world frame and choose which view fits or resets the camera. Each view retains independent projection, raster and input results.
- A shared `s_w95_image_navigation` uses source-pixel coordinates. For mismatched grids, transform coordinates in the host. A viewer sets `picked` and a native `crosshair` on a click. Map the position to plot axes using the `physical` field returned by `w95_image_pixel`, or use the source row to extract a profile. Update `marked` and `crosshair` to publish a position back to the image.
- Object IDs are nonzero 64-bit values, independent of array indices and widget IDs. Read with `w95_selection_has`. Call `w95_selection_set(&parts, id, false)` to replace, pass true to toggle or ID zero to clear. The function increments `revision` and returns true only for a change. A full array rejects an addition. Reconcile IDs when replacing a dataset. The application owns the array.
- Widgets submitted later observe changes immediately. Earlier widgets reflect them on their next submission. Schedule another frame in an event-driven host after a change or while a camera transition is active. The [linked demo](../demos/demo_engineering.h) maps a single synthetic layer ID across a model, drawing, stack, inspection image, table and profile.

## Surface presentation

`w95_surface_present(ctx, id, area, rgba, unchanged)` draws a complete raster during a frame. Pass false when the contents change. `w95_surface_update` accepts a dirty rectangle in **source pixels**. Empty means unchanged. The pointer always denotes the start of the complete, tightly packed top-down frame with four unpremultiplied bytes per pixel. The stride is `4 * area.w`. W95 consumes the data synchronously. A first upload, a resize or a retry after failure requests the full frame. Moving the destination alone leaves pixels unchanged.

The bundled OpenGL 3.3 and WebGL 2 renderer registers the callback automatically and updates existing textures. A scene's explicit `upload` callback still takes precedence if it returns a valid handle. That handle remains the application's responsibility. Without a surface callback the core emits clipped horizontal spans of equal color. This fallback works with ordinary W95 triangles. High-entropy images can produce many vertices, so prefer an upload callback for full-size views.

### Custom renderer contract

Register `w95_surface_renderer(ctx, callback, user)` between frames. The callback has type `w95_surface_fn`.

| Callback arguments | Backend action |
| --- | --- |
| `rgba != NULL`, `*texture == 0` | Create storage for the supplied width and height. Upload all pixels. Return a handle greater than `W95_FONT_TEXTURE` through the pointer. |
| `rgba != NULL`, existing handle | Upload the clipped dirty region with the whole image's stride. A full upload is also correct. Preserve the handle or replace it and release the old resource. |
| `rgba == NULL` | Release the handle, set it to zero and return true. Dimensions describe the old allocation. |

Return false on failure and leave either a releasable handle or zero. W95 skips that presentation and retries a full upload on the next use. Custom backends must preserve their host's texture bindings and pixel unpack state. Render the queued draw commands before retiring any texture they reference. See the [OpenGL integration test](../tests/gl.c) for partial uploads and state restoration.

## Ownership and cleanup

- W95 owns the context's temporary drawing storage, managed surface handles and scene caches. `w95_surface_drop(ctx, id)` retires a managed texture early. `w95_scene3_drop_cache(ctx, id)` also drops its scene buffers. Retire closed documents with transient IDs to bound memory.
- Replacing the surface callback releases previous surfaces through their original callback. Destroy the bundled renderer while its graphics context and the W95 context are live. Custom backends must keep their callback and user data valid through `w95_destroy` or unregister first.
- Canvas and layer state, cameras, selections, geometry, sample data, annotations and editable regions belong to the application. Keep borrowed inputs valid through the widget's use, including deferred plot replay. Keep referenced texture handles live through drawing. Use `w95_image_viewer_free` once per initialized image viewer. Do not copy a populated viewer's private cache into another live instance.
- Revisions are promises from the host. Increment them when borrowed data, custom getters or palette stops change in place. Zero disables input-dependent reuse where documented. A screen-space hover or annotation can change without altering scientific samples. Keep numerical operations on original coordinates and sample buffers. See [measurements and remaining limits](visualization-review.md).
