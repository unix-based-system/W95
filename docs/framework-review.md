# Application framework implementation review

This review covers the expansion from `f02dbc3` on `feature/application-framework`. [Framework Lab](../README.md#framework-lab) is the fastest way to explore the changes. The implementation and public interfaces remain in [w95.h](../w95.h). The optional native Windows adapter uses a separate platform header.

## What changed

| Area | Already in the baseline | Changes in this branch |
| --- | --- | --- |
| Application | Immediate-mode submission, measured layouts, focus, shortcuts, callback property rows, MDI, docking and window records | [Optional descriptors](application.md), multi-object validation, grouped undo, presets, action palette, drag targets, service discovery, locale formatting, scheduling, recording and replay |
| Appearance | Five themes, semantic roles, skins, fonts, editor, import/export, DPI scaling | High-contrast example, reduced motion, effective style capture, contrast checks, interruptible scalar and color transitions |
| Controls | Panels, checklist, toolbar, tabs, responsive layout, completion, file providers, logs, source editor and plots | [Studio](studio.md) composes cards, segments, multi-select, notices, wizard steps, asset views, console input, comparison, merge, timeline and curve editing from these controls |
| Data | Histograms, box and violin plots, spectra, scatter, Pareto, heatmaps and user-supplied limits | [Independent statistical functions](analysis.md), subgroup and attribute charts, rule flags, guarded capability estimates, regression, Q-Q data and circular waterfall uploads |
| Engineering | Transform and selection APIs, image ROI, overlays and differences, profile tools, fields, 3D model inspection, camera and geometry exports | Calibrated registration, relative comparison, dimensions and measurement CSV, contour labels and fragments, RK4 integration, volume sampling, slices, compositing, maximum intensity projection and cached isosurfaces |
| Rendering | Shared clipped draw list, font atlas, CPU depth raster, managed surfaces, OpenGL and browser presentation | [Paths, transforms, replay, page composition and document exports](drawing.md), [software framebuffer and two desktop integrations](software.md), [Win32 presentation](win32.md) |
| Development | Frame counters, performance window, image and model tests, galleries and benchmarks | Capture and overlay of interaction geometry, percentiles and CSV, input fixtures, visual references, optional build coverage, 16 Lab pages, six native screenshots and WebGL checks |

The changes reuse the existing context, input snapshot, widget identity scopes, popup list, focus ownership, clipping, table callbacks, source editor, plot registry, camera and texture update callbacks. Ordinary widgets require no registry, property tree, undo stack or document object. Application models and backend resources retain separate lifetimes. The native adapters are optional. No third-party code or library is required for portable drawing, calculation or export.

## Integration and compatibility

- Rebuild callers and implementation together. Public style, statistics and scientific descriptors grew. Use designated initializers or zero-initialized structs and the same [switches](optional.md) everywhere. Compile the implementation as C99 and link C++ callers to that object. The source header grew from 2,284,444 to 2,647,275 bytes.
- Existing callback tables still operate on external rows without allocating a sheet. The original property inspector still accepts custom row callbacks. The original text editor, menus, dock layouts and direct input loop remain available.
- Workspace records are opt-in. Preserve compatible IDs and store custom theme files separately. Application code controls named files and restores defaults on failed reads. A changed panel set requires a fresh dock layout. Version 1 stores values by type and size, so application-level migration may be needed after a schema change.
- Use explicit source revisions only for immutable intervals. A zero revision requests fresh data. Display sampling, screen reduction and caches do not alter the raw source. Use source-space queries or exports for measurements.
- The [application guide](application.md#scheduling-memory-and-diagnostics) explains the context memory ceiling, independent model allocations, callback lifetimes and how the host wakes an idle frame loop. The [backend table](../README.md#backend-choices) lists capabilities and dependencies.

## Performance

The previous [renderer investigation](performance.md) already introduced geometric rejection, projected data reuse, clipping and raster caching. Those gains predate this branch. Before changes, the 800 × 480 surface grew from 29,484 covered pixels at 1× to all 384,000 at 8×, with a constant 2,592 input faces and zero timed allocations. A separate GCC `-O2 -pg` run with eight measured frames per zoom case attributed 41.9% of self samples to `w95_raster3_face`, 15.6% to `w95_scene3_sample` and 8.4% to projected strokes. These samples indicate where the CPU spent time in that sweep. They are separate from the timings below.

The new color interpolation path processes channel pairs with SSE2 when the compiler target supports it. `W95_NO_SIMD` selects scalar arithmetic. The same per-channel rounding, clipped intersections, depth order, picking and cache validity rules apply. Dense line plots retain existing extrema-preserving reductions. Scientific images retain the resampler and explicit revision policy. This branch adds no automatic simplification of model geometry or new general-purpose image pyramid.

### Comparable workloads

Both checkouts used the same benchmark sources, input sizes, default rendering options, GCC 15.2.0, C99, `-O2 -UNDEBUG`, Linux x86-64 on a Core i7-7700K. The host ran each baseline target immediately before its new counterpart, pinned to logical CPU 2 after compilation. The paired run is a single sample of each benchmark invocation. Thermal conditions and scheduling vary. Interpret small differences cautiously.

Fresh CPU rasterization, 101 timed frames per case after two warmup frames. Times are milliseconds. The final column is the matching checksum for both runs.

| Case | Zoom | Mean before | Mean after | p95 before | p95 after | Pixels covered | Checksum |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| Surface 1 × 800x480 | 1× | 2.323 | 2.162 | 2.366 | 2.223 | 29,484 | `2a913265` |
| Surface 1 × 800x480 | 2× | 5.263 | 4.645 | 5.400 | 4.704 | 117,952 | `70428a03` |
| Surface 1 × 800x480 | 4× | 11.490 | 9.891 | 11.603 | 10.004 | 311,932 | `88803b93` |
| Surface 1 × 800x480 | 8× | 13.075 | 11.144 | 13.277 | 11.287 | 384,000 | `f7e9ab18` |
| Surface 1 × 800x480 | 32× | 12.801 | 10.485 | 16.059 | 10.669 | 384,000 | `e903c7e9` |
| Surface 1 × 800x480 | 1,024× | 12.793 | 10.742 | 13.427 | 10.862 | 384,000 | `98c51472` |
| Surface 1 × 800x480 | 100,000× | 12.521 | 10.561 | 13.116 | 10.873 | 384,000 | `93050675` |
| Mesh 1 × 800x480 | 1× | 31.623 | 31.860 | 32.066 | 32.184 | 30,334 | `fafe122b` |
| Mesh 1 × 800x480 | 32× | 22.759 | 21.059 | 23.162 | 21.345 | 384,000 | `80b4e9b8` |
| Orbit 1 × 1280x720 | 4× | 32.393 | 28.676 | 33.769 | 29.846 | 712,931 | `32d8adcb` |
| Orbit 4 × 480x320 | 4× | 34.304 | 31.890 | 35.006 | 32.509 | 130,098 | `1fc27d29` |

Coverage, checksums and zero timed allocations matched all 11 cases. Context memory in this fixture grew from 32,192 to 32,856 bytes. At 100,000× the mean fell by 15.7%. The 1× edged mesh took 0.237 ms longer. The 8× and 100,000× surfaces both filled the viewport. The extra cost relative to 1× came from shading more visible pixels, with no increase in raster dimensions or input triangle count.

| Other workload | Unit | Before | After |
| --- | --- | ---: | ---: |
| Table with one million rows | CPU µs/frame | 275.48 | 277.78 |
| Spreadsheet | CPU µs/frame | 219.89 | 219.80 |
| Grid | CPU µs/frame | 176.70 | 181.22 |
| Resizing grid | CPU µs/frame | 189.46 | 193.76 |
| 4,096 nodes | CPU µs/frame | 364.65 | 365.89 |
| 16 MDI windows | CPU µs/frame | 52.68 | 51.86 |
| Tree | CPU µs/frame | 119.96 | 86.45 |
| Tree table | CPU µs/frame | 10.39 | 10.34 |
| 100,000 source lines | CPU µs/frame | 37.26 | 39.26 |
| Idle controls | CPU µs/frame | 40.17 | 39.40 |
| Windows 95 classic | CPU µs/frame | 40.57 | 39.67 |
| Windows 95 dark | CPU µs/frame | 40.46 | 39.32 |
| Windows 2000 classic | CPU µs/frame | 39.88 | 39.23 |
| Modern dark | CPU µs/frame | 82.97 | 82.79 |
| Modern light | CPU µs/frame | 74.50 | 74.51 |
| Sorted 2D line, one million samples | CPU ms/frame | 5.035 | 4.991 |
| Orthographic 3D scatter, one million points | CPU ms/frame | 21.319 | 21.911 |
| Scene 784 × 567, fresh | ms/frame | 19.57540 | 17.50120 |
| Same scene, raster cache hit | ms/frame | 0.01219 | 0.01209 |
| 100,000 markers and 5,000 layers | ms/frame | 9.484 | 9.647 |
| 130,050 triangles, fresh model | ms | 22.802 | 22.805 |
| Same model, warm | ms/frame | 0.00094 | 0.00094 |
| 4,096² U16 image, refreshed range and 640 × 480 display | ms/frame | 60.460 | 59.072 |
| Same image, 1,000 cached calls combined | ms | 0.095 | 0.097 |
| 1,280 × 720 native pan | ms/frame | 22.766 | 17.360 |
| 1,280 × 720 U16 split comparison | ms/frame | 22.325 | 17.469 |
| 4,300² to 900², area resampling | median pan ms | 30.10 | 30.10 |
| Same dimensions, computed sample callback | median pan ms | 83.11 | 83.11 |
| Cached callback, 148,112,748 retained bytes | median pan ms | 25.21 | 25.24 |
| Theme switching, 100,000 changes | µs/change | 0.145 | 0.130 |

The UI runs had identical geometry counts, table cell counts and zero timed allocations across 15 workloads. The 19 plot workloads also matched batch and geometry counts with zero warm allocations. Table, editor, node and scatter measurements illustrate why the results do not imply a general speedup. The extra style property grew a style from 1,560 to 1,568 bytes on this ABI.

### Backend submission and presentation

GLFW 3.4 on Mesa Intel HD Graphics 630. Each row covers 100 frames. Numbers are milliseconds per frame, before → after. Every case reported zero warm allocations. Swap call time depends on the desktop and driver. No GPU timestamp queries were used.

| Presentation | UI work | GL submission | Buffer swaps | Total swaps in each run |
| --- | ---: | ---: | ---: | ---: |
| Attached, stationary | 0.389 → 0.227 | 0.118 → 0.059 | 0.132 → 0.103 | 100 |
| Attached, moving | 0.188 → 0.209 | 0.063 → 0.063 | 0.058 → 0.074 | 100 |
| Two detached, stationary | 0.630 → 0.394 | 0.085 → 0.058 | 0.058 → 0.054 | 100 |
| Two detached, moving | 0.625 → 0.376 | 0.253 → 0.158 | 0.184 → 0.130 | 300 |

### Added workloads

The baseline had no general-purpose software renderer or incremental waterfall texture. Compare two modes of the same new operation separately from the prior-header measurements.

- A 256-channel ring accepted 200,000 rows in 10.818 ms CPU. A separate 256 × 128 waterfall with one appended row per frame took 186.867 ms total for 512 full updates and 6.382 ms for incremental updates. The mock uploader copied 67,108,864 versus 524,288 bytes, a factor of 128. The final textures matched byte for byte and neither mode allocated after warmup. These times include CPU plot submission and copying. Actual driver upload and display costs are outside this fixture.
- Software drawing of a completed list took 1.896 ms/frame at 640 × 480 and 7.440 ms/frame at 1,440 × 1,040 with zero additional live bytes. This excludes UI generation, presentation and supersampling. See the [earlier paired implementation test](software.md#cpu-benchmark) for the effect of bounded row scans and constant texture-coordinate reuse.

### Reproducing the comparison

Use clean build directories at both revisions so a stale executable cannot affect the result. Prebuild before timing. Select a CPU available on the test machine. The graphics benchmark needs an active desktop with a window manager. The large resampling case requires about 1.2 GiB free memory.

```sh
for target in zoom ui plots engineering resample styles presentations resample-large
do
    taskset -c 2 make -C "$before" CFLAGS=-O2 "bench-$target"
    taskset -c 2 make -C "$after" CFLAGS=-O2 "bench-$target"
done
taskset -c 2 make -C "$after" CFLAGS=-O2 bench-history bench-drawing
```

## Verification

| Checks run | Result |
| --- | --- |
| GCC 15.2 and Clang 22, C99, `-Wall -Wextra -Wpedantic -Werror` | Both built the full demo and passed `make test`, GL, GLFW focus and presentation checks, Pillow image interop, standalone node smoke and the resampling example. Portable tests include the new public-header suites and all style tests. |
| Release and gallery | GCC `-O2 -DNDEBUG` release build and desktop and volume smoke passed. The desktop, plots, widgets, nodes, engineering, themes, detached presentations and Lab smoke targets passed. Lab covered 16 pages in five themes at 100% and 150%. The theme editor ran at six scales. |
| Optional configurations | 26 C99 implementations linked to C++11 callers, plus 33 image configurations. Additional C99 and C++11 syntax checks covered alternate vector, software, SVG, report, PDF and minimal builds. GCC accepted the demo with application, Studio, analysis, scene, resampling or images individually excluded. |
| Sanitizers | GCC AddressSanitizer, UndefinedBehaviorSanitizer and float-to-integer overflow checking passed for the core, application, Studio, drawing, vector, report, analysis, color and extreme scene suites. |
| Browser | Emscripten 4.0.22, WebGL 2 and headless Chrome with SwiftShader. Two synchronized runs passed font and image switching, new Lab pages, rendering, resizing, input, camera operations, plot downloads, engineering and node pages and popup windows. The harness centers font control clicks and separates press and release frames. |
| Platform | Mesa Intel HD Graphics 630, GLFW 3.4 and EGL checks passed. MiniFB on X11 and SDL3 dummy-driver tests passed. MinGW-w64 built 32-bit and 64-bit Win32 demo executables and checked the diagnostic and export header. A Wine64 memory-DC probe covered pixel output, resize, key mapping and Unicode input. |
| Output | Software references cover all five themes, two sizes and densities, hover, disabled and focus states, a table, plot, node editor and canvas. A coarse luminance tolerance of two levels complements byte-exact full versus split repaint checks. Poppler reported a two-page PDF 1.4 and extracted heading and table text. An XML parser accepted the exported SVG. |

## Limits and technical debt

- **Application integration.** Properties describe explicit preorder rows. Text and custom snapshots have a 512-byte ceiling. Matrices and vectors use up to 16 doubles. Paths use a text editor or a host-supplied browser. Drag targets expose the operation and data. A host must implement its own table, tree and graph mutation rules and coordinate drag transfer across native windows. The palette uses ordered character matching and recent commands, with no edit-distance ranking.
- **Accessibility and platform services.** Semantics are observational. No native screen-reader bridge is available. Formatting supports a dictionary, simple separators and date ordering. Built-in strings have no comprehensive translation catalog. There is no shaping or bidirectional layout engine. Native tray, operating system notifications and opening arbitrary files require host callbacks. SDL3 desktop dialogs and clipboard contents and a real Windows desktop remain unverified. MiniFB has no standard clipboard adapter.
- **Widgets.** Host code owns wizard drafts, file scanning, directory trees, preview workers and timeline playback. A timeline drag edits one selected item. Ordered nonoverlapping tracks benefit from indexed lookup. Hierarchical headers and unordered overlapping items still require scans. The console supports foreground SGR colors and whole-row selection without a shell or PTY. The diff matcher uses a bounded search and highlights one differing span per paired line. Repeated text or large insertions can produce coarse hunks. Review before applying.
- **Science.** Attribute charts require fixed exposure. Capability requires at least 50 baseline observations and caller-confirmed assumptions. A correlation matrix uses pairwise regression and the existing heatmap. Volume rendering is CPU-only on linear axes with at most 4,096 intervals per ray. Isosurfaces use flat normals and triangle triples. Contour exports contain per-face fragments. Particle integration uses a fixed step. Registration uses a physical similarity transform, manually specified or fitted to paired landmarks. There is no automatic feature detection. See [numerical assumptions](analysis.md).
- **Publication.** The document composer uses explicit pages and margins. Applications control pagination. The [SVG parser](drawing.md#svg-icon-reader) accepts trusted, bounded icon input. Independent simple contours have no compound holes. Exports retain compatible flat geometry and substitute printable ASCII text. Curves are tessellated. Font embedding, arbitrary vector gradients and fully transparent PDF image composition remain open. Raster fallback is explicit.
- **Performance and inspection.** Damage rectangles require application knowledge of changed backgrounds, stacking, shadows and transparency. The software renderer replays overlapping commands in order. Other adapters can repaint fully. The observer records interaction scopes. A complete retained widget or dock tree is unavailable. Capture has a fixed caller capacity and duplicate detection scans earlier records. Per-widget, per-layout, upload, GPU-completion and driver-memory costs are unavailable. The context budget excludes independent model, platform and stack allocations.
- **Additional backends.** Vulkan requires independent descriptor, pipeline, swapchain and synchronization lifetimes. D3D11 requires Windows device and presentation testing. Direct DRM/KMS requires display-device access, mode ownership, page flips and an input host. No implementations of those three are included. The indexed draw list and software framebuffer are the integration boundaries for future adapters.

## Commit guide

Use `git log --reverse --oneline f02dbc3..feature/application-framework` for the complete sequence. Representative commits are `dc7cc78` for transactions, `7ca040e` and `db636ea` for bindings, `a4a0612` for actions and drops, `b3e32fe` for persistence, `9167a9c` for the host APIs, `0e9dda0` for diagnostics, `a375bf3` and `0e1df2b` for Studio, `ac774e3`, `75ad9c7`, `82977d6`, `e730e19` and `6811562` for science, `0c5030c` and `2e1b469` for the CPU renderer, `4a52bc0`, `92b40bc` and `e624904` for vector output and SVG, `ebb3d94` and `26a9825` for desktop adapters and `fac1c6d` for interpolation. Use `git diff --histogram` when reviewing the large single-header diff to reduce spurious block moves.
