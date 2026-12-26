# Vector drawing

Define `W95_VECTOR` before including the header to add transformed paths and replay of indexed draw lists on any renderer. The existing polygon, triangle, marker and antialiased plot stroke primitives do the tessellation. Coordinates are logical pixels.

```c
static const s_w95_path_part path[] = {
    {.verb = W95_PATH_MOVE, .end = {0, 0}},
    {.verb = W95_PATH_CUBIC, .end = {80, 0}, .first = {20, 50}, .second = {60, -50}}
};
s_w95_brush pen = {.stroke = w95_style(ctx)->accent, .width = 3, .cap = W95_CAP_ROUND};
w95_path_draw(ctx, path, 2, w95_affine_translate(16, 48), pen);
```

- A path begins with a move. Subsequent lines, quadratic and cubic Béziers use absolute endpoints and controls. Close ends the contour. Start another contour with a move. Each simple contour fills independently and its fill is implicitly closed. Self intersections, compound holes and winding-rule changes are unsupported. Curves subdivide in screen space to a quarter-pixel control tolerance with a depth cap of 12 and a 4,096-point contour budget. Calls can fail after submitting earlier contours.
- Fill and stroke are independent RGBA colors. Set distinct local `start` and `finish` points for an interpolated fill from `fill` to `end`. The clamped ramp is sampled at tessellation vertices, so put its endpoints at the shape extents. Stroke width scales by the square root of the absolute determinant, bounded to 0.5–256 pixels. Round joins and caps use the shared eight-sided disk. Miters beyond four radii bevel. Dash and dot patterns restart per segment. Translucent strokes can overlap at joins.
- Zero-initialize `s_w95_transforms`. `w95_affine_push` composes parent × local, with 32 levels. Pop only successful pushes. `w95_affine_current` defaults to identity. Rotation is in radians, positive clockwise for a downward Y axis.
- Use a separate context to prepare a reusable drawing. Finish the source frame, keep its buffers and textures alive, and call `w95_draw_replay` in the destination frame. This reuses the tessellation, applies each original scissor before the transform, then clips against up to 64 convex destination points, interpolating UVs and vertex colors. Pass `NULL, 0` for no extra clip or use `w95_rounded_clip` to populate 32 points. Source vertices, indices and commands must not alias destination buffers. Texture handles must mean the same thing on both renderers. Solid shapes and the embedded font work across contexts. Dynamic font pages generally require the same font storage. Rebuild the source frame when its data, fonts, styling or resolution requirements change.
