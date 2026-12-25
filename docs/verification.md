# Runtime themes and scientific views

See the [engineering visualization review](visualization-review.md) for the later widget, renderer and application compatibility checks.

This record covers W95 `2749c56` through `3ffc04b`. See the [subsequent 3D migration and verification](axes3.md) for current gallery counts, camera controls and numerical axes. It distinguishes the integrated behavior from measurements made on intermediate commits. [Run Desktop Explorer](https://unix-based-system.github.io/W95/) · [Open the dark survey](https://unix-based-system.github.io/W95/?dark&scene) · [API index](../API.md) · [Changelog](../CHANGELOG.md)

## Delivered behavior

| Area | Result and verification |
| --- | --- |
| [Appearance](themes.md) | Classic is the default. Each context can copy, register and apply palettes and nest temporary styles. Tests exercise independent registries, failed allocations, delayed title painting, input across a switch, code selections, plot visibility and node colors. Compare the [desktop](widgets/themes.png), [order sheet](widgets/sheet-themes.png), [source editor](widgets/code-themes.png) and [node graph](widgets/node-themes.png). |
| [Comparison](implot3d-comparison.md) | The initial source and demo assessment preceded the plotting changes in commit `5cf6a47`. W95 already had paths, scatter, grids, indexed meshes, contours and an independent pixel raster. The matrix records what changed and distinguishes upstream proposals from available behavior. See also the [2D review](implot-comparison.md). |
| [Scene rendering](plots3d.md) | Submit surfaces, paths, samples, triangles, quads, textures and anchored text together. Clipped meshes support flat and interpolated illumination, outlines and optional culling. Opaque samples use a shared depth buffer. Tests cover reversed winding, degenerate geometry, clipped perspective images, multiple cut planes, scalar interpolation, overlapping objects in both orders and allocation recovery. |
| [Camera and inspection](camera.md) | Persistent or shared arcball views, lens parameters, axis transforms, locks and equal scaling. Tests cover projection round trips, presets, fitting, restricted input, large offsets, small ranges, rotation stability, distance and angles. Selection uses visible pixel IDs. Generated indexed solids are checked for orientation and normals. |
| [Plot styling](colormaps.md) | Shared series controls include marker fill, outline and shape, legend position, scrolling, isolation and visibility. Numerical checks exercise compact and user-supplied maps, linear and logarithmic ranges, constant fields, invalid values and interactive colorbars. |
| [Export](images.md#save-an-individual-plot) | The existing image codecs encode a plot rectangle without a second crop allocation. Native and browser checks decoded both PNG and JPEG outputs. [CSV and OBJ](geometry-export.md) use the original coordinates and a caller-provided writer. Tests check rejected records, malformed indices, strides, getters, winding and writer cancellation. |

## Architecture and review

The implementation remains in `w95.h`. No new renderer dependency or C++ implementation is required. The camera reuses axis scaling, tick generation and formatting. The scene uses existing plot IDs, legend registration, visibility, replay, colormaps, contour subdivision and pixel storage. Only projection, clipping, rasterization and picking need the 3D-specific geometry. The application can present the output as a texture or use normal W95 spans. The latter can create a high vertex count for rapidly varying colors.

| Reviewed path | Decision and cost |
| --- | --- |
| Layout, fonts, drawing and input | Retain automatic grid placement, the shared atlas, batched triangles, clip stacks, scrolling and input capture. Scope palette changes around complete widgets. Titles queued earlier retain their own colors. Overflow tabs reveal the selected page. In a short gallery window, compact controls and hidden statistics leave room for a plot. |
| Tables and sheets | Keep application callbacks independent of the sparse sheet. Start small for single-control table cells and grow on demand. The measured table retained 368,896 fewer bytes. Additional children can trigger growth. No new sheet representation was needed. |
| Node graphs | Avoid allocating blocks for wholly empty labels. The 4,032-link test made 4,032 fewer setup allocations. Optional port colors and theme fields increased retained graph workload memory by 41,536 bytes overall. |
| Signals, geometry and transfers | Keep existing sorted 2D range searches and envelopes. Reject clearly offscreen orthographic points and triangles before sorting. Opt-in scene revisions avoid repeated projection and rasterization. The demo retains the matching cloud texture on cache hits. Changing geometry, data interpretation or getter output requires a new revision. |
| Images and resampling | Keep the bounded native codecs, allocator and revisioned filter plans. The same RGBA capture supports plot encoding. Explicit checks cover missing output storage and component counts. Image interoperability and numerical filter tests ran again. |

See the [plot benchmark](plot-performance.md), [cache experiment](scene-cache.md) and [UI benchmark](ui-performance.md) for exact workloads, revisions, CPU times, allocation counts, draw commands and geometry. In the mostly clipped million-sample cloud workload, CPU time fell from 309.804 to 23.571 ms per frame and retained context bytes from 135,168,202 to 2,000,106. Indexed terrain at 100,000 inputs took 8.803 ms versus 58.291 ms. The 2D and general UI timings do not establish a speedup. Measurements exclude driver work and display synchronization.

## Verification environment and scope

Linux Mint x86-64 on an Intel Core i7-7700K. Strict native builds used `-std=c99 -Wall -Wextra -Wpedantic -Werror`. The table lists checks run for this update. Automated UI checks inspect frame state, rendered geometry or sampled pixels. They do not prove every possible theme, control state and input sequence.

| Check | Result |
| --- | --- |
| GCC 13.3.0 at `-O2` and Clang 22 development build at `-O0` | Passed core, layout, widget, sheet, graph, image, resampling, camera and plotting tests. Both built the main demo and passed the EGL/OpenGL checks with Mesa 25.2.8, OpenGL 4.6 core. |
| GCC AddressSanitizer and UndefinedBehaviorSanitizer | `make test` passed with leak detection, halt on error, debug symbols and frame pointers. These instrumented runs covered the backend-independent programs. |
| Valgrind Memcheck | No reported errors or lost blocks in the seven standalone theme, color, camera, scene, edge, cache and geometry export tests. No whole-browser or GPU leak claim. |
| Clang 18 static analyzer | A bounded run with `max-nodes=3000` on the implementation produced no diagnostics after making the clipping, grid, image and node preconditions explicit. This is a limited exploration. The unrestricted run was interrupted, GCC's analyzer reached a 4 GB process limit and Cppcheck 2.13 failed to parse a C99 compound literal. |
| C++11 caller with GCC and G++ | Passed 16 combinations of the [four feature switches](optional.md), including C++ scene rendering and picking when enabled, and 33 image configurations. |
| Image interoperability | Passed 15 generated Pillow fixtures including alpha, palette, 16-bit gray, progressive and CMYK cases. |
| Desktop | Classic and dark startup, both galleries at 1× and 2×, standalone node smoke runs and the CPU resampling example passed. An extra compact 960 × 652 launch at 2× caught a hidden survey. After the layout fix a capture harness saved 826 × 324 and 836 × 130 plot images at 1× and 2× respectively. Pillow decoded both formats at both sizes. |
| Windows x86-64 | MinGW-w64 GCC 13 compiled the core and all three demo programs to objects with strict warnings. No Windows linking or execution was verified. |
| Web | Emscripten 4.0.22 and Chrome for Testing 159 with SwiftShader passed [the browser test](../tests/web_smoke.py) locally. This includes resize, keyboard and pointer input, restart, image selection and previews, dark mode and a projection change. The test fetches the two download blobs and decodes each with the browser. Physical GPU performance and browser-specific download policies remain untested. |

Run the main checks from the repository root with the dependencies in the [build guide](../README.md#build-and-run-on-linux).

```sh
make BUILD=build/strict CFLAGS='-O2 -Werror' all test test-gl
make test-optional test-image-config test-image-interop
make smoke gallery-smoke widgets-smoke nodes-smoke demo-resample
build/demo --dark --gallery-smoke
build/demo --dark --widgets-smoke
build/demo-nodes --dark --smoke
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 \
    make BUILD=build/san CFLAGS='-O0 -g -Werror -fno-omit-frame-pointer -fno-pie -no-pie -fsanitize=address,undefined' test
make web
python3 tests/web_smoke.py build/web
```

The desktop smoke targets need a display. The browser check needs Selenium, Chrome and ChromeDriver. No runtime tests ran on macOS, Windows, 32-bit x86 or ARM. Native 32-bit headers were unavailable. Rebuild every translation unit against the same header and feature macros because public structs grew.

## Remaining limits

- Opaque depth works per sample. Translucent materials use ordered stipple coverage. The software scene has hard pixel edges. Text is upright with visibility checked at the anchor. Image sampling is nearest-neighbor. The original orthographic path can still misorder intersecting geometry.
- Picking uses the displayed pixel and inverse projection. Face and thick-edge readings have raster precision. For exact vertex distances, submit the original positions as points. An arbitrary ray query, a global nearest-vertex search and an automatic mesh-to-mesh angle tool are outside the current API.
- Supply data to fit axes and drive animated turns from the application. When linked plots are submitted sequentially, an earlier view can reflect input from the later plot on the next frame. Nested small windows can clip controls. Enlarge the view for full labels and statistics.
- Clipping leaves open boundaries. The application supplies sampled cuts, transformed positions, flow trajectories, histogram heights and extracted surface meshes. W95 does not compute volumetric ray integrals, extract isosurfaces or simplify a changing 3D mesh automatically.
- The gallery exports the last plot as seen, including overlaps. A separate geometry raster offers arbitrary resolution and background without widget decorations. CSV and OBJ are C API operations. The standalone node editor and resampling examples are separate from the Pages demo.

## Change map

- `w95.h` contains the public C99 additions and implementations. Representative commits include `eb0f5ae` for themes, `00f0675` and `2f68703` for scalar styles and legends, `6587b45` and `03a6bf7` for cameras and solids, `956b85a` for scenes, `0e461cf` for image export and `1771c87` for data export.
- `7e1fec4`, `aef61e2`, `4014b8e` and `201a567` cover clipping, table storage, graph allocations and the scene cache. `1942e61` adds independent compile-time switches. `511beaf` makes internal preconditions explicit.
- `demos/demo.c`, the gallery and widget headers, `demos/demo_nodes.c` and `web/index.html` expose the examples. `eed7d89` includes the compact survey regression. The Makefile and public-header tests cover numerical results, interactions and feature combinations. `1f38f57` expands the browser workflow's smoke test.
- The README lists all 95 plot examples and 26 widget families. `e1ef735` and `6d49289` contain desktop framebuffer captures. The [API guide](../API.md) and linked examples describe lifetimes, errors and optional facilities. The original widget and plotting reference sections remain available.
