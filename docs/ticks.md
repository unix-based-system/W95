# Numerical ticks in 2D and 3D

The two plot types share `s_w95_axis`, data transforms, major tick generation and numerical formatting. The 3D view chooses the target density from projected geometry. Rotation can change the number of labels that fit on a screen without changing the values attached to the tick marks. [3D camera and axes](camera.md) · [Plot API](../API.md#plotting) · [Numerical tests](../tests/ticks.c)

## Generate and format values

Both functions work outside a frame, without a context or renderer. They borrow the axis and its referenced data for the duration of each call and write to caller-owned buffers. Neither allocates W95 storage.

```c
s_w95_axis distance = {
    .label = "Distance (mm)",
    .range = {0, 100},
    .flags = W95_AXIS_DECIMAL,
    .precision = 1
};
double ticks[16];
size_t count = w95_plot_ticks(distance, distance.range, 5, ticks, 16);

for(size_t i = 0; i < count; ++i){
    char label[64];

    if(w95_plot_tick_label(&distance, distance.range, ticks[i], label, sizeof(label))){
        puts(label);
    }
}
```

This example uses `<stdio.h>` and prints 0.0, 20.0, 40.0, 60.0, 80.0 and 100.0 on separate lines.

`w95_plot_ticks(axis, range, target, values, capacity)` returns the number of double values written, at most `capacity`. Supply the current data limits in increasing order, including for inverted axes. Invalid ranges, a missing buffer or zero capacity yield zero. Automatic ticks use an approximate target of 2 to 100 intervals, with the caller's target clamped to that range. The output positions are in original data units.

- Linear steps use 1, 2, 2.5 or 5 times a power of ten. Integer categories and UTC time use their own interval constraints.
- Positive logarithmic axes use base-10 coordinates. For spans of at least one decade, the generator can include factors of two and five when there is space for three intervals per decade. It prefers whole decades for lower densities and tries the intermediate factors if fewer than two ticks would remain. Shorter spans use fractional decades. Other transformed scales also locate ticks in transformed coordinates and map them back to data values.
- A nonzero `axis.tick_count` selects explicit data coordinates from `axis.ticks`, or indices starting at zero if that pointer is null. The function filters out-of-range and invalid values in input order. For 3D views, a positive `view.tick_step[i]` instead requests a regular step in transformed units when no explicit array is set. For example, a step of one on a log axis gives powers of ten.
- Use `W95_AXIS_INVERT` for descending screen order. The generator still returns automatic values in ascending numerical order. If a desired spacing falls below the local distance between doubles, distinct values are limited by the source precision.

`w95_plot_tick_label(&axis, range, value, out, capacity)` formats one data value using the same routine as the plots. Pass the displayed data range for automatic precision and UTC time formatting. The value can be outside the displayed limits, but must be finite and valid for the scale. The call returns false for invalid input, no writable buffer or truncation by a built-in formatter. If `out` and its byte capacity are valid, the result is null terminated. A custom formatter receives the buffer and is responsible for preventing truncation.

## Formatting options

| Mode | Meaning of `precision` |
| --- | --- |
| Default | Positive values request significant digits. Zero starts with six and increases precision for small spans near large offsets. |
| `W95_AXIS_DECIMAL` | Fixed digits after the decimal separator, including zero for whole numbers. Magnitudes at or above 10⁴⁰ switch to exponential notation to fit the plot's label buffer. |
| `W95_AXIS_SCIENTIFIC` | Positive values request digits after the decimal separator in exponential notation. Zero uses adaptive precision. |
| `W95_AXIS_ENGINEERING` | Same precision control with an exponent divisible by three. For example, 0.000123 at precision two becomes `123.00e-06`. |

Use one numeric flag at a time. Built-in precision is capped at 17 digits. Put physical units in the axis title or provide `axis.format` for a suffix on every tick. A callback takes precedence over built-in formatting, including UTC time. Explicit `axis.tick_labels[i]` override the formatter at the corresponding tick during plotting. The single-value helper has no source index and always uses the formatter.

```c
static const double positions[] = {0, 0.0005, 0.001};
static const char *const names[] = {"Start", "0.5 mm", "End"};
s_w95_axis travel = {
    .label = "Travel (m)",
    .range = {0, 0.001},
    .flags = W95_AXIS_MANUAL,
    .ticks = positions,
    .tick_labels = names,
    .tick_count = sizeof(positions) / sizeof(positions[0])
};
```

Use `w95_plot_axis(ctx, false, 0, travel)` inside a 2D plot or set `view.axes[0] = travel` before submitting a 3D scene. Keep arrays, label strings and callback state alive as long as a view refers to them and through the last plot end that uses them. If a low fixed precision maps several physical positions to the same text, increase precision or use automatic formatting. Once an offset and a tiny increment have rounded to the same input double, formatting cannot recover the difference. Subtract an origin in the source precision before conversion when necessary.
