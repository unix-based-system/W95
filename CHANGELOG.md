# Changelog

## Unreleased

### Application framework and developer tools

- Added [typed inspector rows, bounded transactions, action routing, a command palette, drag payloads and keyed workspace records](docs/application.md). Existing callback-based controls stay available.
- Added locale and semantic callbacks, optional host services, allocation budgets, frame deadlines and input recording. Extended diagnostics with interaction snapshots, bounds overlays, frame percentiles, memory high-water marks and CSV export.
- Added the [high-contrast palette](docs/themes/high-contrast.ini) and a reduced-motion property in the existing theme format. Recompile callers of the extended style and diagnostic structs.
- Added [Framework Lab](README.md#framework-lab), direct page switches, desktop captures, browser checks and a multi-theme smoke test.

### Editors and analysis

- Added [Studio controls](docs/studio.md), transitions, wizard steps, a track timeline, editable plot curves, a provider-backed asset browser, a bounded ANSI log and two- or three-way source comparison.
- Added [process control and statistical functions](docs/analysis.md), rolling waterfall uploads, CPU volume projections and slices, cached marching tetrahedra, registration, calibrated dimensions, particle tracing and contour geometry.
- Added optional paired SSE2 interpolation with a portable fallback and exact channel comparisons. See the [benchmark review](docs/framework-review.md).

### Rendering and publication

- Added a [software renderer](docs/software.md) for memory targets, MiniFB and SDL3, plus an [optional GDI host](docs/win32.md). Added headless visual comparisons and split-region repaint tests.
- Added [transformed paths, convex clipping, drawing replay, SVG icons, reports and PDF and SVG export](docs/drawing.md). The guide describes the supported subsets and raster fallback.
- See [build switches and dependencies](docs/optional.md) before enabling adapters or omitting portable features.

### Detachable MDI windows

- Added opt-in [presentation surfaces](docs/presentations.md), caption and menu actions, focus routing, close policies and versioned window records. Applications keep their existing submission loop.
- The combined GLFW/OpenGL adapter creates shared-context desktop windows. The Emscripten adapter presents the same application in same-origin browser popups.
- Added **Window → Presentation surfaces**, `--surfaces`, `?surfaces`, native and browser tests and [performance measurements](docs/presentations.md#validation-and-costs).

### Rendering and diagnostics

- Reuse projected mesh vertices, reject invisible faces earlier and keep extreme line and triangle crossings within the raster. The gallery now reuses stationary scene textures for fixed datasets.
- Reduce work in full-resolution traces, image resampling and comparisons, layer hatching, label drawing, the code editor, trees and node links.
- Added optional [frame diagnostics](API.md#frame-diagnostics), `build/demo --stress`, `make bench-zoom` and expanded UI, image and plot measurements. See the [rendering review](docs/performance.md) for before-and-after results, costs and limits.

### Themes, typography and widget skins

- Added [five built-in themes](README.md#runtime-themes), named context-local presets, nested overrides, semantic colors and typed style properties. Windows 95 Classic remains the default.
- Shared painting, clipping and measurement now support custom skins, rounded and gradient boxes, font roles, per-axis spacing and fractional scaling down to 25% in the GLFW adapter. Added `w95_bitmap_tree` for tree node images.
- Added plot style pinning and [visualization scopes](docs/skin-science.md) for plots, scientific images, models, canvases, layers, gizmos and node editors. User-supplied scalar maps and data colors retain priority.
- Added **View → Theme** and a [live style editor](docs/theme-format.md) with undo, redo, searchable properties, custom controls, INI load/save and C export. Use `--styles`, `--theme 0..4` or `?styles&theme=3`.
- Recompile all translation units. Custom IDs now start at 5. Keep IDs returned by the registry and use `w95_theme_add` for complete styles. See [migration notes](docs/themes.md#migration), [performance and testing](docs/theme-review.md).

### Engineering and scientific visualization

- Added a [2D canvas](docs/canvas.md), [layer and cross-section viewer](docs/layers.md), [3D model viewer](docs/model-viewer.md), [navigation gizmo](docs/gizmo.md) and [scientific image viewer](docs/scientific-image.md) in `w95.h`. The new [demo](https://unix-based-system.github.io/W95/?engineering) includes six tabs with a linked inspection workspace.
- Exposed shared [viewport input, transforms, annotations, selection and surface presentation](docs/visualization.md) for custom controls. The desktop OpenGL and WebGL renderers handle RGBA texture creation, updates and retirement. Existing scene upload callbacks keep control of their textures.
- Extended 3D scenes with transforms, section outlines, optional caps on closed convex solids and independent camera controls. Added [bounded OBJ, STL and CSV import](docs/geometry-import.md) and [STL export](docs/geometry-export.md). Define `W95_NO_GEOMETRY_IMPORT` to omit the readers.
- Extended strided sampling to signed 16-bit and 32-bit data. Added native-sample inspection, calibrated overlays, ROI statistics, profiles, comparisons and distinct numerical and rendered exports.
- Rebuild all translation units for the extended scene and object descriptors and sample formats. Review [configuration switches](docs/optional.md), [test results and limitations](docs/visualization-review.md) and the [simulator migration assessment](docs/simulator-migration.md).

### Fonts, icons and image buttons

- Added on-demand [TrueType rendering](docs/fonts.md), scoped faces and sizes, kerning, range-based icon merging, glyph preloading, cache diagnostics, bounded atlas pages and fractional GLFW scaling. The embedded UI and editor bitmaps remain the defaults.
- Extended the [stock atlas and caption layout](docs/icons.md) to 39 icons, independent text and image scaling, alignment, filtering, overflow options and shared button, toggle, label and widget paths. Added custom editor cells and updated text metrics across widgets and plots.
- Added the **Fonts and Icons** gallery, `--fonts`, `--font PATH`, a small original W95 Symbols fixture and [benchmarks](docs/font-performance.md). Run `make test-fonts` for CPU, interaction, parser mutation and resource tests.
- Rebuild consumers for `s_w95_command.linear`, `s_w95_code_options` and the new icon atlas dimensions. Custom renderers using TrueType must handle [page uploads and retirement](docs/fonts.md#custom-renderers). The bundled renderers do this automatically.

### Focus and input routing

- Added [focus queries, requests, navigation options and events](README.md#focus-and-keyboard-navigation) with an interactive `--focus` gallery page. Added Ctrl+F6 window cycling, per-window and tab-page restoration, nested scrolling to newly focused controls and F10 / Shift+F10 menu access.
- Unified capture and keyboard routing for dialogs, editors, tables, graphs and plots. Added `W95_BUTTON_CANCEL`, default-button activation, explicit mnemonics, accelerator dispatch and keyboard camera and canvas navigation.
- Rebuild consumers for the new `s_w95_input.unfocused` field. Custom backends set it during host focus loss. The GLFW adapter now cancels capture on blur.

### Appearance and widgets

- Added [per-context themes](docs/themes.md) with built-in classic and dark colors, custom registration, runtime switching and nested style scopes. Classic remains the default. Appearance previews the built-ins and Spruce on desktop and WebAssembly. The View menu also toggles dark mode.
- Integrated editor tokens, links, focus and disabled ink, table selections, plot decorations, node grids and optional dark socket and link colors. Overflowing tab strips reveal a newly selected page.
- Added the [Node Editor](https://unix-based-system.github.io/W95/?nodes) to the Desktop Explorer toolbar and Window menu. Open the editable studio patch and read-only delivery graph with `--nodes` on desktop or `?nodes` in the browser.
- Documented the retained [node editor](API.md#node-editor) and its standalone two-canvas example, including typed connections, grouping, layout-only and read-only interaction, dependency tracing, minimap and selected diagram export. The standalone viewport raster supports depth testing and object IDs.

### 3D navigation and numerical axes

- Migrated all eleven older 3D gallery pages to the shared depth-tested camera, retaining the compact orthographic API and its demo fallback with `W95_NO_SCENE3`. Added [Axes and interaction](https://unix-based-system.github.io/W95/?axes), available with `--axes` on desktop.
- Added remappable drag buttons, modifier masks, gesture sensitivities, middle-drag zoom, wheel and reset locks, and `w95_view3_viewport`. Added immediate `w95_scene3_fit` and one-shot `scene.fit` using plot visibility. Fits account for mesh connectivity, baselines, arrow tips, box extents and constrained or constant ranges.
- Added [shared tick formatting](docs/ticks.md) with `W95_AXIS_DECIMAL` and `w95_plot_tick_label`. Improved interval selection, small spans at large offsets and log spacing. Added projection-aware XYZ label placement, cached values and widths, separate foreground annotations, configurable major and minor grids, individual edges and origin lines. Wireframes honor mapped scalar colors.
- Fixed 3D axes jumping to opposite sides during rotation and crowded numbers disappearing between frames. Scales stay on usable outside edges, and tick labels can move slightly to avoid collisions.
- Rebuild applications against the extended view and scene structures. Existing function signatures are unchanged. [Migration guide and verification](docs/axes3.md)

### Scientific plotting

- Reduced [zoomed 3D rendering cost](docs/scene-cache.md#zoom-and-redraw-cost) by skipping empty and hidden pixels and shading uniform faces once. The voxel and column examples skip hidden rear faces in solid orthographic views and reuse unchanged images after zooming.
- Added [interactive XYZ scenes](docs/plots3d.md) with independent legend keys, typed and strided data, paths, point clouds, regular and indexed surfaces, contours, independent triangles and quads, image planes, anchored text, bars, stems, vectors and voxels. Existing orthographic submissions remain available.
- Added [arcball cameras](docs/camera.md), orthographic and perspective lenses, preset and linked views, XYZ ticks and scales, physical aspect controls, projection and inverse conversion, visible object and face inspection, selection callbacks, distance and vector angle helpers.
- Added indexed solids of revolution, per-vertex and per-face styling, flat and smooth directional lighting, wire overlays, backface culling, a clip box and multiple planes. Opaque samples use a CPU depth test. Translucent samples use approximate stippled coverage.
- Expanded [scalar colors and legends](docs/colormaps.md) with 16 built-in palettes, custom ramps, reusable linear and log scales, invalid and out-of-range policies, interactive colorbars, marker outlines, directional symbols, outside legends, isolation and visibility menus.
- Added [PNG and JPEG plot capture](docs/images.md#save-an-individual-plot), arbitrary-size geometry rendering and [streaming CSV and OBJ export](docs/geometry-export.md). The gallery now includes 96 examples. Open [Surface survey](https://unix-based-system.github.io/W95/?scene) or run `build/demo --scene`.

### Performance, configuration and verification

- Reject offscreen scatter markers and surfaces before sorting eligible orthographic geometry. Reuse static color, depth and picking buffers with explicit scene revisions. [Measurements and trade-offs](docs/plot-performance.md)
- Reduced retained storage in callback table cells and setup allocations for unlabelled node links. The new port color option increases per-port storage. [UI benchmark](docs/ui-performance.md)
- Added independent `W95_NO_NODES`, `W95_NO_RESAMPLE` and `W95_NO_SCENE3` switches and C++11 caller checks. Recompile all translation units with the same configuration. Public style, plot and graph descriptors gained fields. Node canvas colors of zero inherit the active theme.
- Added public-header regressions, CPU benchmarks, dark and classic gallery captures and WebGL checks for switching, projection and decoding exported plots. [Verification and limitations](docs/verification.md)

### Earlier changes

- Added CPU resampling for linear scalar, RGB and RGBA data, with exact fractional area averages, selectable reconstruction filters and cursor-centered viewport transforms. [API](API.md#cpu-image-resampling) · [Example and benchmarks](docs/resampling.md)

- Open local PNG and JPEG files from the demo's File menu, toolbar or image gallery. Desktop builds use a W95 file dialog and WebAssembly uses the browser's file chooser. A new PNG sheet provides eight desktop icons in three sizes.

- Added native PNG and JPEG file and memory codecs, metadata probes, configurable limits, optional 16-bit PNG samples, texture upload and framebuffer capture. The [image gallery](https://unix-based-system.github.io/W95/?images) compares encoded previews and exports images and screenshots. [Guide](docs/images.md) · [Measurements](docs/image-benchmarks.md)
- C++ callers can include the public declarations and link the C99 implementation directly. Define `W95_NO_IMAGES` to remove the image subsystem, or select individual codec and file switches.

- Widget captions that fit their bounds can share draw commands with nearby controls. Focus rings generate only visible dots, translucent outlines blend once at each corner, and draw commands are grouped by layer in a stable counting pass.
- Grids reuse automatic cell positions across frames and handle spans that extend beyond the automatic columns. Controls replacing a panel no longer inherit its size.
- Dense line plots scan circular float and double buffers in contiguous sections. Zooming across skipped NaNs preserves connecting lines, independent segments stay separate, and downsampled markers respect the overhang option.
- Cropped tabs show the start of their captions. Projected grid labels stay inside the plot and skip positions that overlap earlier labels.

- Widget geometry now comes from hierarchical grid, horizontal box and vertical box layouts. Widget calls use intrinsic size hints, optional per-axis constraints and the active client. This is a breaking change for applications using the former positioning calls or passing widget frame dimensions. [Layout guide](docs/layout.md)

- Added an interactive WebAssembly build of Desktop Explorer, including both galleries, with a WebGL 2 renderer and automatic GitHub Pages deployment. [Live demo](https://unix-based-system.github.io/W95/) · [Local build](README.md#run-the-demo-in-a-browser)
- Bulk spreadsheet edits compact stored cells in batches. The sheet indexes formatting and visibility rules, and numeric cells can round-trip finite subnormal values.
- Long log messages stop painting at the clip edge. Wrapped labels use the same tab stops as text measurement and drawing.
- Local source edits reuse cached line layout. Zoomed heatmaps visit visible grid cells and derive automatic colors from the declared grid. Histograms reuse bin counts between fitting and drawing, and hidden statistical plots skip clearing unused result data.
- Updated tab close buttons and search clear buttons with beveled Windows 95 styling and pressed-state feedback.

- Added a multi-column project tree, a column browser, checklists and virtual lists. Tree nodes retain their IDs during sorting and filtering by expansion. Variable-height lists accept a cumulative-height callback. [Hierarchy and list API](docs/hierarchy.md)
- Added tabbed dock regions with drag previews, detachable MDI panels, and restorable layout state. Multi-pane splitters support nested layouts, size constraints, collapse and deferred resize. [Docking and splitters](docs/arrangement.md)
- Added a UTF-8 source editor with C/C++ highlighting, pluggable tokenization, folding, bookmarks, undo/redo and modeless find/replace. The shared font atlas now contains Liberation Mono and measures 256 × 512 pixels. Custom renderers should use the existing dimension macros when allocating and uploading it. [Editor API](docs/code-editor.md) · [Font license](docs/font-license.md)
- Extended editable combos to match substrings by default. Added search fields, reusable completion, bitmap combos, a standalone range calendar, standard input and progress dialogs, directory selection, dials, shortcut capture, collapsible panels, hyperlinks and activity indicators. [Controls reference](docs/extended-controls.md)
- Added seven widget-gallery families, a docked project workspace, public-header tests and a two-scale widget-gallery smoke target. [Gallery and verification](README.md)
