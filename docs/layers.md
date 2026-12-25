# Layers and cross-sections

`w95_layer_view` lays out one or more adjacent ordered stacks. It submits their contours through the [canvas](canvas.md). The application supplies thicknesses, limits, material descriptions and stable IDs. W95 does no material simulation.

## A stack and its key

Keep the layer array and viewer for the lifetime of the document. The stack descriptors can be rebuilt every frame.

```c
s_w95_layer_view section = w95_layer_defaults();
section.auto_metric = true;
section.coloring = W95_LAYER_STATUS;
s_w95_layer films[] = {
    {.id = 11, .name = "Skin", .thickness = .035, .color = 0xcb8244ffu,
     .has_limits = true, .lower = .030, .upper = .040},
    {.id = 12, .name = "Core", .thickness = .180, .color = 0x589ccaffu, .hatch = true}
};
s_w95_layer_stack stack = {.layers = films, .count = 2, .repeat = 2, .name = "Laminate"};
```

In a vertical layout, give the diagram the available space and reserve a short legend below it.

```c
w95_layout_next_hint(ctx, (s_w95_layout_hint){.y.policy = W95_SIZE_EXPANDING});
w95_layer_view(ctx, "Section", &section, &stack, 1);
w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 64, .policy = W95_SIZE_FIXED}});
w95_layer_legend(ctx, "Layers", &section, &stack);
```

A successful view call returns true. Invalid data, insufficient room or a drawing failure can return false. A successful legend interaction returns true. See the [PCB, coating, composite and linked examples](../demos/demo_engineering.h).

## Geometry and scale

- Supply an array of `s_w95_layer_stack` for adjacent cross-sections. All stacks use a common scale. Layers run from left to right, or top to bottom with `vertical`. `repeat` zero or one means a single sequence. Repetitions share IDs. Use separate records to select individual instances.
- `w95_stack_thickness(&stack, &total)` sums physical thicknesses and preceding physical `gap` values including repeats. A `missing` layer contributes only its gap. Zero thickness is valid. Negative or nonfinite dimensions and reversed limits fail validation. A hidden layer retains its physical position unless `compact` removes its displayed width. The reported total still includes hidden material.
- By default the stack axis is proportional. Set `schematic` for equal widths, `minimum` for an added visible width per layer, `spacing` for an exploded view or `group_spacing` for extra space at changes in the numeric `group`. These display distances are logical pixels at the initial zoom. `exaggeration` multiplies displayed widths. Positive minimums and spacing consume available space. The layout reserves at least a tenth of the initial length for proportional bands when fixed spacing would crowd them out. Pan, zoom or fit to examine sections extending beyond the viewport. The viewer sets `distorted` and labels nonproportional displays. Schematic mode omits physical gaps from the drawing.
- `perspective` adds a shallow offset face to rectangular strips. It is a visual cue. Use the [model viewer](model-viewer.md) for a true camera and occlusion.
- A custom `contour` is a borrowed simple polygon of 3 through 256 `vertices` in local fractions. X runs across the thickness from 0 to 1, Y across the breadth from 0 to 1, before the orientation change. For a wedge, set the four corners to `{{0, 0}, {1, 0}, {.75, 1}, {0, 1}}`. More points describe nonuniform interfaces. Use separate stacks or records for local material replacements. The caller supplies matching boundaries. The widget neither infers topology nor adjusts a physical total from a contour's area.

## Data, legends and input

Each layer can borrow `name`, `material`, `description` and an opaque `metadata` pointer. Set `color` and optional `opacity` using W95 conventions. Enable `hatch` for clipped diagonal lines. Set `has_nominal`, `has_measured` and `has_limits` explicitly. The measured value takes precedence over thickness when testing limits or computing a deviation. `w95_layer_status` returns −1 below the lower limit, +1 above the upper limit and zero otherwise. Check `has_limits` and `missing` to distinguish an untested layer. Equality is within tolerance.

`w95_layer_color` resolves `W95_LAYER_MATERIAL`, `W95_LAYER_STATUS`, `W95_LAYER_DEVIATION` or `W95_LAYER_SCALAR`. Configure `below`, `within` and `above` or use `scale` and the ordinary `w95_colorbar`. Deviation is the signed difference from nominal, in source units. Layers without nominal values use the scale's invalid color. The legend shows per-sequence cumulative thickness, nominal and measured values, deviations and limits. It scrolls by wheel, focused arrows and Page Up or Page Down. `dimensions` controls arrows and labels for the total and individual bands with enough room. `units` defaults to mm. With `auto_metric` and mm input, nonzero magnitudes below one mm display in µm and those below .001 mm display in nm. Set label `precision` to 0 through 15 decimal places.

Use the canvas gestures and read `section.canvas.hovered`, `selected` and `changed`. Attach an application-owned `section.canvas.selection` for Ctrl-click and box selection. Click the legend visibility box to toggle, Shift-click a row to isolate, or Ctrl+Shift-click to show all. Programmatic `w95_layer_isolate(&stack, id)` accepts zero for show all. Visibility changes update the borrowed layer descriptors. For immutable data omit the interactive legend or give it a writable presentation copy. When an `edit(user, layer)` callback is enabled, double-clicking invokes it and F still fits the stack. Set `W95_CANVAS_READ_ONLY` to suppress editing. Visibility, selection and navigation are presentation operations.

The view traverses the input once to establish scale and once in drawing order. The legend paints visible rows only. A stack is limited to one million displayed records including repetitions. The viewer has no heap-owned model and needs no destructor. The application should cap submitted complexity to its frame budget. At subpixel widths several physical layers can land on one screen pixel. Use a minimum width, the legend or a closer view for individual inspection.
