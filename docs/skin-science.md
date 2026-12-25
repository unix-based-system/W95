# Styling scientific and engineering views

Use `w95_visual_style_push(ctx, &style)` to change the presentation of a set of views without changing the controls around them. Pair each successful call with `w95_style_pop(ctx)`. This uses the normal context style stack and is safe to nest.

```c
s_w95_style inspection = *w95_style(ctx);
inspection.canvas_background = 0xfffdf5ffu;
inspection.canvas_axis = 0x684d27ffu;
inspection.canvas_grid = 0x684d2748u;
inspection.canvas_selection = 0xbe380dffu;
inspection.type[W95_TYPE_ANNOTATION].line_height = 19;

if(w95_visual_style_push(ctx, &inspection)){
    if(w95_canvas_begin(ctx, "Fixture", &canvas)){
        w95_canvas_draw(ctx, &canvas, NULL, shapes, count);
        w95_canvas_end(ctx, &canvas);
    }

    w95_style_pop(ctx);
}
```

The scope copies plot and engineering colors, node colors, plot geometry and series defaults, scene ambient light, plot and annotation typefaces, and the canvas and plot skin callbacks. It leaves the surrounding UI palette, dark mode flag and general control dimensions alone. Zero color fields continue to resolve against the active UI or plot style. Set explicit colors to keep a view independent of those fallbacks. An explicit plot style or a pinned `w95_plot_style` takes precedence over inherited plot defaults.

## Which setting controls each view?

| View | Presentation settings |
| --- | --- |
| [Canvas](canvas.md) | `canvas_background`, `canvas_axis`, `canvas_grid`, `canvas_selection`. The minor grid uses one third of the major grid opacity. Explicit canvas backgrounds and highlights override the defaults. |
| [Image viewer](scientific-image.md) | `image_background` fills empty space. `image_highlight` supplies the default overlay ink. Set `viewer.ink` for a fixed overlay color. |
| [3D viewer](model-viewer.md) | `scene_background`, `scene_selection`, `scene_box` and `scene_plane` style the viewport, selection, bounding boxes and plane outlines. Explicit object and model settings take precedence. |
| Lighting | `scene_ambient` sets the ambient fraction for lit scene faces. Zero uses the classic value of 0.25. A positive value up to 1 changes the lighting calculation and invalidates the cached raster. Unlit faces retain their supplied colors. |
| 3D axes | The plot style supplies `axis`, `grid`, `minor`, `tick`, `label` and `annotation`. The view's explicit grid, origin and box colors take priority. Changes to font metrics invalidate cached axis text widths. |
| Navigation gizmo | `gizmo_x`, `gizmo_y` and `gizmo_z` replace the respective default triad colors. Nondefault `gizmo.colors` survive theme changes. |
| Layer stacks | `layer_below`, `layer_within` and `layer_above` supply status colors in the view and legend. Material, deviation and scalar modes continue to use the layer data and its chosen color scale. |
| Node editor | `node_background`, `node_minor`, `node_major`, `node_link`, `node_error` and `node_warning`. Explicit link colors still apply. The selected link uses the accent. |

The gizmo and layer constructors predate themes and return concrete default colors. W95 recognizes those exact values as inheriting the theme. A caller-supplied value equal to a constructor default also inherits. Use a scoped style to fix the effective colors explicitly. The context-free `w95_layer_color` query continues to report the original view color.

## Custom canvas paint

A `W95_SKIN_CANVAS` draw callback receives the clipped viewport, ID, label, action, read-only and selection state. The horizontal and vertical scales are in `value` and `high`, with zoom limits in `minimum` and `maximum`. Return true to supply the entire background, grid, rulers, axes and origin. Grid snapping, input handling, coordinate transforms, shape drawing, selection and focus still run. The same callback applies to the canvas inside layer views. A measure callback can adjust the preferred viewport dimensions.

Theme switching leaves camera matrices, linked selections, calibrated image samples and user-defined scientific color scales in application storage. A change to image background or crosshair color can reuse the existing mapped pixels. For role configuration and measurement details see [theme typography](theme-typography.md). [Regression tests](../tests/skin_science.c) cover these boundaries.
