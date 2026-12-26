# Scientific analysis

Define `W95_NO_ANALYSIS` consistently in all translation units to omit the new analysis functions. They use caller-owned data and workspace. Do not overlap inputs and writable outputs. An unsuccessful calculation can leave partial results in output arrays. Use results only on success.

## Process control

```c
double means[25], ranges[25];
s_w95_spc chart;
s_w95_spc_config config = {.kind = W95_SPC_XBAR_R, .subgroup = 4, .baseline = 20};

if(w95_spc(w95_values(readings, 100), config, means, ranges, 25, &chart)){
    if(w95_plot_begin(ctx, "Bath temperature", W95_PLOT_NEAREST)){
        w95_plot_control(ctx, (s_w95_series){.label = "Mean"}, w95_xy(NULL, means, chart.count),
                         chart.location.center, chart.location.limits, (s_w95_range){NAN, NAN});
        w95_plot_end(ctx);
    }
}
```

Submit a second plot with `ranges` and `chart.spread` to check dispersion. The first 20 groups estimate control limits in this example. All 25 appear on the chart. Set `baseline` to zero to estimate from all groups. Require at least two complete baseline groups. Use more for reliable inference. All observations must be finite. Missing observations or incomplete groups reject the calculation so observations never silently shift into a different subgroup. Output capacity is measured in groups.

| Kind | Input and subgroup | Estimates |
| --- | --- | --- |
| `W95_SPC_INDIVIDUALS` | One value per group, subgroup 0 or 1 | X and absolute two-point moving range. The first range is NaN. Within-process sigma is mean moving range divided by 1.128. |
| `W95_SPC_XBAR_R` | Consecutive groups of 2–10 readings | Mean and range. Sigma uses mean range divided by d2. Dispersion limits use d3 times sigma. Normal range factors are rounded to three decimals. |
| `W95_SPC_XBAR_S` | Consecutive groups of at least two readings | Mean and sample standard deviation. Sigma uses mean deviation divided by c4, calculated from the gamma ratio with an asymptotic expansion above 1001 readings. |
| `W95_SPC_P`, `W95_SPC_NP` | One nonnegative integer count of defective units per group of `subgroup` units | Fraction defective or count defective, using binomial variation. Counts cannot exceed group size. |
| `W95_SPC_C`, `W95_SPC_U` | One nonnegative integer count of defects per equal exposure. For C set subgroup to 0 or 1. For U supply units per group. | Count or count per unit, using Poisson variation. |

For attributes, pass NULL for spread. Varying exposure is unsupported. Subgroup and exposure are limited to one billion. The default `multiplier` is three standard errors on each side of the center. Attribute and dispersion limits respect their physical lower bound of zero. Binomial upper limits respect the group size or fraction bound. Attribute limits use a normal approximation that can be poor with rare events or small groups. Verify independence, rational subgrouping and an appropriate distribution. Check dispersion and special causes before fixing the baseline. Control limits estimate routine variation. Supply engineering specification limits separately to the plot when they apply to the statistic shown.

`w95_spc_signals` accepts calculated or manual limits and fills one byte per value. Bits identify a value strictly outside limits, a run strictly on one side of center, and a strictly increasing or decreasing trend. Lengths count observations. Zero disables a run or trend test. A nonfinite value resets sequences and cannot signal. The bit marks each observation completing a rule. Combining rules increases the false alarm rate.

`w95_spc_capability` requires a variable chart with at least 50 baseline observations, positive finite within and overall standard deviations, ordered two-sided specifications, and explicit caller confirmation that stability, independence, subgroup selection, sample size and normality are appropriate. The library cannot establish those assumptions. Cp and Cpk use within-process sigma. Pp and Ppk use overall baseline sample deviation. Cp and Pp compare specification width with six standard deviations. Cpk and Ppk use the nearer signed margin divided by three standard deviations. Negative values indicate a mean outside specification.

See the NIST engineering handbook on [subgroup charts](https://www.itl.nist.gov/div898/handbook/pmc/section3/pmc321.htm), [individuals](https://www.itl.nist.gov/div898/handbook/pmc/section3/pmc322.htm), [attributes](https://www.itl.nist.gov/div898/handbook/pmc/section3/pmc33.htm) and [capability](https://www.itl.nist.gov/div898/handbook/pmc/section1/pmc16.htm).

## Distributions and association

- `w95_summarize` skips nonfinite values. `w95_mean_interval` takes its result with at least two observations and a caller-supplied positive critical value. Use the Student t quantile at 1 − α/2 with n − 1 degrees of freedom for independent normal observations. The half-width is critical value times sample standard deviation divided by √n.
- `w95_quantile` interpolates sorted data at fraction × (n − 1), including the median at 0.5. As with ROI percentiles the caller guarantees sorted finite input.
- `w95_qq` checks ascending finite arrays and writes XY pairs for `W95_SCATTER`. Equal-sized inputs use order statistics directly when the point count matches. Otherwise the fractions are (i + 0.5) / points. Pass NULL and zero for the reference to generate normal probability coordinates by bisection of the standard normal CDF.
- `w95_regression` uses centered online sums for ordinary least squares with intercept and Pearson correlation. At least two finite pairs with nonconstant X are required. Constant Y gives a constant line and undefined correlation (NaN). Use the correlation for each column pair in a heatmap. A linear fit does not establish a causal relationship.

## Rolling plots

Initialize an `s_w95_history_buffer` with `data` pointing to rows × channels doubles, and set `rows` and `channels` to their capacities. Each successful `w95_history_append` copies one complete row, overwriting the oldest when full. A paused buffer rejects appends. A channel from `w95_history_view` is an ordinary chronological numeric view, usable with time-series reduction and statistics. `w95_plot_waterfall` uses the ring directly as a heatmap with oldest samples at the top. Pass time and frequency bounds as the low and high corners and format axes with the usual plot API. Supply an explicit color range for predictable scale or zero for a fresh scan. Keep the ring unchanged through plot end. The application handles synchronization and acquisition timing.

For an append-only ring, set `history.revision = 1` before the first append. Appending advances that revision. Set `history.surface` to a unique, stable, nonzero surface ID per plotted history to request incremental upload. A plot with a single history can use `w95_plot_id(ctx)` between plot begin and end. Provide fixed color limits or a series color scale. With linear axes and a surface renderer, the context retains four bytes per sample slot plus the palette and cache metadata. Only newly appended rows are remapped and uploaded, in at most two rectangles when the ring wraps. Up to two nearest-filtered image quads display the chronological ranges. The raw ring remains authoritative for inspection or analysis. Mutated palettes, changed color limits or a complete buffer turnover rebuild the color image. A failed transfer falls back to heatmap drawing and requests a complete upload on recovery.

Set the revision to zero for direct edits or externally mutable storage. This remaps all live rows every frame. Before resetting or replacing an append-only history using its old surface ID, call `w95_surface_drop(ctx, history.surface)` after rendering all pending commands. Dropping also releases the cache when a chart closes. A renderer change or context destruction releases retained surfaces automatically. Without a surface ID, a surface renderer or fixed limits, or with nonlinear axes, the existing heatmap draws visible cells.

Run `make bench-history` to time append operations independently and compare complete versus incremental texture updates. The second benchmark times 512 headless UI frames with one new row each. Its mock upload callback copies dirty rows and checks the final physical texture against a full rebuild. Times include plot submission and CPU copies and exclude GPU work and presentation.

## Scalar volumes

Requires scene support. A volume borrows a normal `s_w95_values` view including typed arrays, strides, circular offsets and callbacks. Store at least nx × ny × nz nodes, X fastest, with each dimension in 2…UINT32_MAX. Set the origin of the first **node** and positive spacing in all three world coordinates. Use `w95_volume_sample` for direct measurements. It accepts a world coordinate and returns a nearest-node or trilinear value. Missing support produces NaN for nonfinite and out-of-volume samples. Ray sampling tolerates rounding at the boundary up to 1e-8 lattice steps.

```c
s_w95_volume_layer layer = {
    .volume = {.samples = {.data = voxels, .type = W95_F32, .count = 64 * 64 * 32},
               .nx = 64, .ny = 64, .nz = 32, .spacing = {1, 1, 2}, .revision = source_revision},
    .scale = {.map = w95_colormap(W95_MAP_INFERNO), .range = {0, 100}},
    .mode = W95_VOLUME_MAXIMUM
};
w95_volume_viewer(ctx, "Density", &model, &layer);
```

Initialize a persistent `s_w95_model3` with `scene.view` pointing at a persistent `w95_view3_default()` camera, `scene.fit = true` on first use and `axes = true`. The usual camera gestures, perspective switch, clip box and clipping planes, bounding dimensions, gizmo, tooltip, selection and surface uploads work here. The virtual volume object has ID 1. Its hit returns the continuous sample position and scalar, with element index zero. Mesh modes do not change the transfer function. `W95_MODEL_DEPTH` displays the picked depth. The layer and its palette are borrowed during the call. For raster reuse give the scene and volume nonzero revisions, advancing them when their borrowed inputs change. The camera, clip planes, shape, spacing, transfer scale and sampling settings also participate in the cache key. With either revision zero the next frame is rendered afresh.

`w95_volume_render` writes into caller-sized `s_w95_raster3` arrays without UI or GPU dependencies. Both paths use CPU ray casting. Only linear axes are supported. Rays clip against the node bounds and scene planes before sampling. The default step is half the smallest spacing. Set `step` in physical units or use `nearest` for categorical data. Each ray has at most 4096 intervals, so very narrow structures can be missed. Never estimate an exact maximum from a display projection. Render cost grows with pixels intersecting the volume and samples per ray.

| Mode | Transfer and inspection |
| --- | --- |
| `W95_VOLUME_MAXIMUM` | Take the maximum finite sample, including ray endpoints, before mapping. Depth records the nearest maximum. |
| `W95_VOLUME_COMPOSITE` | Map each finite interval midpoint to RGBA. Alpha is opacity across one smallest lattice spacing. Correct opacity for the actual step and accumulate RGB front to back until opacity reaches 0.999. Pick the first contributing sample. Supply a custom color scale with translucent entries to see the interior. |
| `W95_VOLUME_SLICE` | Intersect the ray with `slice.normal · world + slice.offset = 0` and map that sample. Parallel rays are empty. Use e.g. a Z unit normal and offset −5 for the XY section at Z = 5. |

### Isosurfaces

Initialize an `s_w95_isosurface` to zero, optionally supplying its allocator. After `w95_isosurface(&surface, &layer.volume, threshold)` succeeds, copy `surface.data` and `surface.normals` into an `s_w95_object3` and set series styling. Use one surface per threshold. The ordinary scene, model viewer and geometry writers handle clipping, lighting, scalar mapping, stippled transparency, picking and OBJ/STL export. An empty extraction is valid. The generated triangle triples and normals are borrowed until the next extraction or `w95_isosurface_free`. Call free on all exit paths, including after allocation failure. Avoid copying a live surface handle.

Marching tetrahedra splits each lattice cell into six tetrahedra sharing its low-to-high diagonal. Linear edge interpolation and consistent face diagonals avoid different partitions on neighboring cells. Nodes equal to the threshold belong to the high side. Tetrahedra containing nonfinite samples and degenerate triangles are skipped. Flat normals point toward lower values. Expect more vertices than an indexed mesh and possible artifacts at exact plateaus. This piecewise linear interpolation differs from trilinear ray sampling inside a cell. Cached geometry is reused when the threshold, source view, bounds, spacing and nonzero revision match. Revision zero requests fresh computation while retaining allocated capacity. Advance the source revision on edits. Keep source storage valid while referring to the cache.

## Registered image comparisons

The existing viewer handles linked panels, overlays, curtains, ratios and differences when calibration and dimensions match. `W95_IMAGE_RELATIVE` adds (A − B) / |B|. A zero denominator or a missing sample gives NaN. Arithmetic occurs before display resampling.

For mismatched dimensions, use `w95_image_register` with the fixed image A as output grid and moving image B as input. Supply a separate writable array of at least A.width × A.height doubles. The returned scientific image borrows this array and A's units. With `W95_IMAGE_SINGLE` the output is registered B, ready to use as the reference in any viewer comparison. Difference, absolute difference, ratio and relative modes produce a scalar analysis image directly. Use that result with `w95_roi_statistics`, `w95_image_profile`, CSV export or a standalone viewer. The output revision starts at zero. Assign a nonzero revision for cache reuse only while the data are unchanged. Recompute only when sources or alignment change.

Alignment operates on physical pixel centers. Unit strings must match, although native spacing, origins and sizes can differ. The forward transform is uniform scale about world zero, rotation in radians (positive from +X toward +Y), then translation. A zero scale field defaults to one. Either specify it manually or use `w95_image_alignment_fit` with at least two distinct corresponding landmarks in each physical frame. This minimizes squared landmark errors without allowing reflections. Degenerate configurations fail. No automatic feature matching, nonrigid warp or outlier rejection is performed.

Each fixed center maps through the inverse transform to the moving image. Outside the half-open pixel rectangle samples are NaN. Inside, bilinear interpolation extends border centers to the edges. Set `nearest` for discrete labels. Channel zero uses the first component for multichannel input. The output is F64 regardless of source format. Registration performs no antialias prefilter for large reductions. It reads a complete output grid synchronously and may revisit arbitrary rows. Worker scheduling and data synchronization remain application responsibilities. Requires resampling support.

## Measurements

`w95_shape_measure(&shape, units_per_world)` measures original canvas geometry with positive isotropic calibration. `W95_SHAPE_PERIMETER` closes the path. Area is in squared units. Radius and diameter use a center in `a` and rim point in `b`. The latter draws across the full diameter. Other canvas dimensions keep their original definitions. Use `w95_view2_world` or `w95_image_from_screen` to remove display transforms first. Convert anisotropic image pixels to physical coordinates using both components of image spacing before measuring. Do not mix logical screen pixels and physical units.

`w95_measure3_value` also supports individual X/Y/Z components, radius and diameter, and `W95_MEASURE3_THICKNESS` from point `a` to the plane through `b` with normal `c - b`. A zero normal is invalid. The same geometry drives model-viewer dimension lines. `w95_canvas_measure_csv` and `w95_measure3_csv` stream index, numeric kind, value, unit power and quoted unit label in the C numeric locale. Canvas export skips ordinary drawing shapes. Invalid measurements and rejected writes return false with possible partial output. Calculations and CSV report angles in radians, overlays in degrees. Canvas measurements are part of the canvas core. Model measurements require scene support.

## Contour geometry and field integration

`w95_contour_geometry` accepts an `s_w95_contours` descriptor containing either a field grid or indexed triangular mesh, node values, ascending finite levels and a filled flag. The callback receives two points and identical limits for a line segment, or a clipped polygon and the corresponding band interval for a fill. Copy points during the callback if needed. Returning false stops export. These are per-face fragments in original coordinates, with no stitching, viewport clipping or display reduction. The algorithm shares the plotter's linear triangle interpolation, bilinear saddle split and rejection of missing nodes. `w95_plot_contour_ex` accepts the same descriptor plus `s_w95_value_labels`. For line plots a format callback enables a nonoverlapping label per level near the screen center where space permits. Pass empty labels for fills and optionally overlay labeled lines.

`w95_plot_quiver_ex` adds a positive origin stride and optional unit-length normalization before scaling. Set the series color scale to map original magnitude. Ordinary quiver calls use the same mapping if supplied a color scale. For 3D arrows, pass vector lengths through the scene object's scalar view and use the existing series scale. Use a normalized vector buffer to decouple arrow length and color.

`w95_flow_trace` samples a callback using classical four-stage Runge–Kutta integration with fixed signed step. It returns the number of positions written, including the seed when valid. Supply an optional parallel speed buffer for magnitude coloring. Set Z velocity to zero for planar data. In particle mode each step advances time, so callbacks may supply transient fields. In streamline mode time stays fixed and the velocity is normalized at every stage, making the step approximately an arc length. Run once per seed and direction. A callback returning false, an invalid sample, a stagnant streamline or full output ends the trace. There is no adaptive error estimate or boundary root finder. Reduce the step and check convergence for stiff, discontinuous or rapidly changing fields. A step can cross a thin excluded region between evaluations. The original grid streamline plot continues to use normalized midpoint integration with bilinear spatial sampling.

The interactive study selector includes control signals, regression and normal Q-Q plots, a rolling spectrum, volume rendering and threshold meshes, calibrated registration, and flow with automatic labels and contour lengths. Run `make test-analysis` for deterministic calculations, cache invalidation, picking, output buffers and plot submission.
