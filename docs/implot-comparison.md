# Plotting feature comparison

The reference is ImPlot **1.2 WIP**, commit `72de27832d1e6299bcc930ce01073d899d420392`. The review covered the public declarations and flags, the implementation of setup and interaction, the plot item implementations, and the examples in the demo. The w95 implementation is original C99 and ships in `w95.h`. [Reference header](https://github.com/epezent/implot/blob/72de27832d1e6299bcc930ce01073d899d420392/implot.h) · [Core](https://github.com/epezent/implot/blob/72de27832d1e6299bcc930ce01073d899d420392/implot.cpp) · [Items](https://github.com/epezent/implot/blob/72de27832d1e6299bcc930ce01073d899d420392/implot_items.cpp) · [Demo](https://github.com/epezent/implot/blob/72de27832d1e6299bcc930ce01073d899d420392/implot_demo.cpp) · [Upstream documentation](https://github.com/epezent/implot/blob/72de27832d1e6299bcc930ce01073d899d420392/README.md)

The marker, palette and legend comparison also covers [ImPlot's current declarations](https://github.com/epezent/implot/blob/3823ae6fc7fe6822e3fbb5ef1bf85df68b37c193/implot.h) at `3823ae6`. See the separate [ImPlot3D comparison](implot3d-comparison.md) for geometry, camera controls and depth.

## Plot item checklist

| Reference item family | w95 coverage | How to exercise it |
| --- | --- | --- |
| Line, scatter, stairs and shaded | Connected, paired-segment and looped paths, point markers, pre/post steps, filled steps, a baseline or two curves. Optional NaN skipping and marker overhang. | Standard → Mixed traces and Computed envelope |
| Bars and bar groups | Vertical, horizontal, grouped and stacked, including separate positive/negative stacks. | Standard → Grouped columns and Horizontal bars |
| Error bars, stems and infinite lines | Horizontal and vertical orientations, symmetric/asymmetric errors and finite-position references across the viewport. | Standard → Stems and error bars and Horizontal uncertainty |
| Bubbles and polygons | Plot-space radii, convex fills and ear clipping for simple concave polygons. Paths with holes or self-intersections require application triangulation. | Specialized tab |
| Pie | Normalized or fractional slices, optional slice labels and borders, hover explosion, optional redistribution when a slice is hidden, and configurable angle. An inner radius gives a donut. | Statistical tab |
| Heatmap | Row-major and column-major grids, configurable domains/ranges/colormaps and an optional cell label formatter. | Statistical tab |
| Histogram and histogram 2D | Explicit or statistical bin counts, full-data binning, density, cumulative 1D, horizontal 1D, outlier handling and two-dimensional count/density maps. The 2D API consumes paired observations and builds bin storage internally. | Statistical tab |
| Digital, image, text and dummy | Logic lanes, application textures with UV selection and tint, text including vertical orientation and pixel offsets, and legend-only items. Items can share any plot. | Specialized and Standard tabs |

## Engine and interaction checklist

| Reference capability | Coverage in w95 |
| --- | --- |
| Typed sources and item specification | Signed/unsigned integers and float/double, implicit or explicit X, byte stride, circular offset, active count/capacity and user getters. XY items can use a style callback. The engine supports draw order, per-item colors, fills, thickness, marker sizes, axes and legend visibility. All 12 marker shapes include automatic cycling. Filled shapes support independent outlines and fills. ImPlot’s C++ per-property array overloads have no direct equivalent. |
| Axes and transforms | Three X and three Y axes, inversion, top/bottom/left/right placement, linked limits, endpoint locking, constrained zoom, auto-fit including orthogonal range fitting, manual ranges and equal aspect. Linear, log, symmetric log, UTC time, categories and paired custom transforms are supported. Calendar-aware month/year tick alignment, local time zones and minor tick tiers on the 2D axes are outside this API. W95 provides standalone [calendar and date controls](extended-controls.md). |
| Tick text | Explicit ticks and labels, numeric precision, scientific and engineering notation, formatting callbacks and rotated Y-axis titles. Explicit tick lists replace automatically generated ticks. |
| Mouse and keyboard | Cursor-centered wheel zoom, pan, rectangular zoom, independent axis targeting, double-click/focused-key fit, crosshair, mouse coordinates and nearest-sample tooltips. The button/modifier mapping covers pan, menu, box selection and axis restriction. The fit and selection-cancel keys are configurable. Separate mouse buttons for starting and canceling a selection and a configurable wheel zoom rate have no direct equivalents. |
| Selection, tags, custom drawing and drag tools | Query ranges, coordinates and the latest selection, and register custom fit/draw callbacks. Points, X/Y lines and rectangles can be dragged. Plot annotations and axis tags use the existing bitmap font. Per-tool click/hover output flags, arbitrary annotation offsets/clamp modes, and ImGui drag-and-drop payload exchange are outside this interface. |
| Plot menus and legends | Native popup for fit, crosshair and tooltip controls. Click a legend entry to toggle visibility, Ctrl-click to isolate, right-click for visibility controls and scroll to reach additional series. Hover enlarges lines and markers. Legends support eight placements, horizontal or vertical layouts and an optional outside margin. Subplots can share a horizontal legend. Alphabetical/reversed legend layout options, separate external legend windows and per-axis context-menu editors are absent. |
| Subplots and alignment | Row and column grids with proportions, resize handles, common margins, shared primary axes, optional shared legend and crosshairs. Specify cell coordinates explicitly. Independent row/column linking patterns use application-owned axis ranges. Aligning unrelated plots through a named alignment group is unsupported. |
| Color and styling tools | Sixteen [built-in palettes](colormaps.md) cover categorical, sequential, cyclic and diverging use. Applications can supply stops, reverse or discretize a map, share a logarithmic or linear range, mark exceptions and interact with a labeled scale. Solid, dashed and dotted strokes use the triangle pipeline with antialiasing enabled by default. W95 uses a different palette catalog. Scoped style overrides and gallery controls are available. Standalone ImPlot-style map sliders, buttons and inline legend icon helpers are absent. |
| ImGui-specific integration and utilities | w95 provides context ownership, input routing, clipboard support in its ordinary editors, ID scopes, menus and draw buffers. There is no ImGui context bridge, ImPlot binary/API compatibility, legend payload drag/drop, or ImPlot tool/metrics window. The gallery has native plot metrics and style controls. |

## Additional w95 items

| Application | Items |
| --- | --- |
| Financial and statistical | OHLC candlesticks, volume, box-and-whisker summaries, violin densities, hexbins, exact empirical distributions, weighted histograms and confidence ellipses |
| Engineering and quality | Control and specification limits, Pareto bars and a cumulative curve |
| Compact and radial | Sparklines, polar curves, radar profiles, polar bars and nested donuts |
| Fields and meshes | Quiver, wind barbs, streamlines, quad and triangle meshes, contours and filled bands |
| Signals | Amplitude, angle and phase spectra, Welch power and cross spectra, coherence, spectrograms and correlation |
| Chart layouts | Stacked areas, streamgraphs, event rasters, interval bars, packed bubbles and Sankey diagrams |
| Projected coordinates | Six geographic projections, skew-T/log-pressure diagrams, custom curvilinear grids, orthographic spatial layers and optional depth-tested 3D scenes with orthographic or perspective projection |
| Large and live datasets | Ring-buffer streaming, binary search on ascending X, and optional first/minimum/maximum/last line envelopes per pixel column |

For repeatable checks, run `make test`, `make test-gl` and `make gallery-smoke`. The gallery smoke test exercises examples at 960 × 652 with scale 1 and 1152 × 832 with scale 2. Use `build/demo --gallery` to try the controls. [API, lifetimes and examples](../API.md#plotting) · [Gallery source](../demos/demo_gallery.h)
