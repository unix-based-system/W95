# Rendering performance and zoom

This page describes the earlier renderer work already present in `f02dbc3`. See the [framework review](framework-review.md) for a separate comparison against that revision.

The largest 3D gain was on the edged mesh at 32×. A fresh CPU redraw fell from **70.786 to 25.837 ms**. On the lit surface at 100,000× it fell from **18.283 to 13.506 ms**. Both cases used the same viewport, triangles, color scale, lighting and depth precision as the baseline.

[Reproduce the measurements](#reproduction) · [3D](#fresh-3d-renders) · [2D](#plots-and-canvas) · [Images and layers](#images-and-layers) · [Widgets and themes](#widgets-and-themes) · [Validation](#validation-and-limits)

## Why zoom got slower

Two costs showed up independently. The 37 × 37 survey surface filled about 8% of the 800 × 480 raster at 1×. By 8× the whole raster needed shading. The denser 193 × 193 indexed mesh also paid to project shared vertices repeatedly and prepare lighting and strokes for faces wholly outside the viewport. At 32×, **71,904 of 73,728** mesh triangles missed the raster by their screen bounds.

The original rasterizer already limited line and triangle loops to the viewport. A separate instrumented baseline counted these operations on one fresh surface frame at each zoom. A candidate is a pixel visited after bounding-box and row limits, before depth and coverage tests. A shaded sample passed the depth test at the time it was drawn. More than one face can shade the same pixel.

| Zoom | Rejected boxes out of 2,592 | Pixel candidates | Shaded samples | Final covered pixels |
| ---: | ---: | ---: | ---: | ---: |
| 1× | 0 | 197,962 | 29,498 | 29,484 |
| 2× | 0 | 164,608 | 118,007 | 117,952 |
| 4× | 622 | 409,734 | 312,166 | 311,932 |
| 8× | 1,788 | 492,378 | 384,402 | 384,000 |
| 32× | 2,480 | 426,500 | 384,196 | 384,000 |
| 1,024× | 2,548 | 951,252 | 391,238 | 384,000 |
| 100,000× | 2,552 | 1,153,440 | 384,000 | 384,000 |

At 100,000×, the clipped bounding boxes alone summed to 10,370,880 pixel positions. Row limits already removed most of those. The remaining coverage and depth tests still cost time. The shaded counts show little repeated shading on this surface, although overlapping closed solids can incur substantial overdraw. The slowdown reproduced in `w95_scene3_render` with no tick generation, labels, GUI, texture upload, GPU or buffer swap. This path uses a depth buffer and preserves submission order.

A separate GCC `-pg` run with eight timed frames and two warm-ups per case put 29.2% of baseline self time in `w95_raster3_face`, 10.0% in `w95_scene3_sample`, 7.4% in `w95_scene3_stroke` and 5.4% each in clearing and scene triangle setup. For the same 2,065,600 input faces, calls to `w95_raster3_face` fell to 1,145,784 (44.5% fewer), calls to `w95_view3_eye` fell from 15,044,160 to 2,084,720 and shader calls stayed at 35,791,990. Instrumentation affects these shares. The timings below use ordinary optimized builds.

### Changes to the shared renderer

- A small per-object table reuses up to 17 projected vertices across adjacent faces and their mesh edges. Each box starts with fresh keys. The renderer rejects faces beyond a common screen edge before lighting and shading, allowing for stroke thickness. Crossing the near or far plane, using section planes, custom axes or unsupported data sources keeps the general path. This also serves the model viewer.
- Separate sequential clears handle RGBA, double depth and optional picking IDs. The fragment path checks depth before shading and bypasses the stipple lookup for opaque pixels. Nonopaque fragments retain the same coverage pattern and picking holes. A constant light level can be computed once per face away from rounding boundaries. Linear scalar maps use the same channel interpolation, including reversal and a fallback for exceptional values.
- Ordinary row spans retain the pixel-center test. At extreme coordinates the rasterizer rescales overflowing determinants and intersects original edges with visible rows when relative tolerances become too large. Lines use the visible part of their major axis. Compensated intersections preserve crossings when adjacent pixels would otherwise share an interpolation fraction. For strokes beyond representable dash precision, the visible interval supplies a local phase.
- Static gallery scenes use the existing [revision cache](scene-cache.md) and context surface renderer. The gallery releases a replaced plot's cache and lets the backend update or reuse the texture. Palette-baked image planes and geometry affected by editable axis ranges keep dynamic revisions. Applications still control revision, backface culling, edge drawing and clipping. A scene cache retains approximately 16 bytes per pixel plus its key. Change the revision when the source changes, or leave it at zero.

## Fresh 3D renders

[Zoom benchmark](../tests/zoom_bench.c) results use CPU milliseconds per frame. Each pair reads baseline → updated. FPS is 1,000 divided by mean CPU milliseconds, excluding presentation. The surface and edged mesh use 800 × 480. The moving perspective cases pan and orbit an 8,192-face surface at 4×, first at 1280 × 720, then in four successive 480 × 320 renders per frame. Coverage and checksum use the last view of the last frame.

| Case | Mean before | Mean after | Time change | Median | p95 | p99 | CPU FPS | Covered |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| surface 1× | 3.474 | 2.613 | -24.8% | 3.370 → 2.534 | 4.116 → 3.068 | 4.916 → 3.407 | 287.9 → 382.8 | 29484 |
| surface 2× | 7.720 | 5.788 | -25.0% | 7.188 → 5.733 | 12.460 → 6.366 | 12.726 → 6.546 | 129.5 → 172.8 | 117952 |
| surface 4× | 16.158 | 12.683 | -21.5% | 16.044 → 12.655 | 17.085 → 13.022 | 17.310 → 13.278 | 61.9 → 78.8 | 311932 |
| surface 8× | 18.509 | 14.266 | -22.9% | 18.561 → 14.219 | 19.369 → 14.587 | 20.063 → 14.917 | 54.0 → 70.1 | 384000 |
| surface 32× | 17.395 | 14.019 | -19.4% | 17.297 → 13.770 | 18.250 → 15.199 | 18.506 → 16.264 | 57.5 → 71.3 | 384000 |
| surface 1024× | 18.496 | 14.097 | -23.8% | 18.429 → 13.985 | 19.466 → 14.982 | 20.470 → 15.784 | 54.1 → 70.9 | 384000 |
| surface 100000× | 18.283 | 13.506 | -26.1% | 18.086 → 13.390 | 19.206 → 14.260 | 23.771 → 14.400 | 54.7 → 74.0 | 384000 |
| mesh 1× | 55.570 | 35.416 | -36.3% | 54.656 → 34.456 | 60.040 → 39.259 | 61.942 → 51.686 | 18.0 → 28.2 | 30334 |
| mesh 32× | 70.786 | 25.837 | -63.5% | 69.985 → 24.741 | 76.013 → 34.315 | 79.655 → 41.019 | 14.1 → 38.7 | 384000 |
| one orbit 4× | 42.203 | 35.220 | -16.5% | 42.106 → 35.190 | 45.944 → 37.944 | 46.528 → 38.359 | 23.7 → 28.4 | 712931 |
| four orbits 4× | 47.256 | 37.284 | -21.1% | 47.191 → 37.207 | 48.889 → 38.614 | 49.659 → 39.953 | 21.2 → 26.8 | 130098 |

The final RGBA, depth and ID checksums matched in all 11 pairs on this machine. Both builds used 27,696 context bytes and zero timed allocator calls in this benchmark. The caller separately owns the source, index and raster arrays. The 800 × 480 raster uses 6,144,000 bytes. Peak resident memory for the whole sweep was 20,000 → 20,012 KiB and user CPU time was 32.62 → 21.78 seconds. Both used about 99% of one logical CPU. The unstripped benchmark executable grew from 1,244,928 to 1,257,384 bytes. The desktop demo including diagnostics grew from 1,587,056 to 1,607,760 bytes.

The [scene cache benchmark](../tests/scene_cache.c) measured 21.526 → 21.150 ms for an uncached 100,000-point view and 0.01386 → 0.01363 ms for a stationary hit with a mock upload. For 150 voxels at 4×, rendering both sides took 16.256 → 15.942 ms. With explicit backface culling it took 10.226 → 9.583 ms. Culling is appropriate only where the missing faces are unnecessary.

## Plots and canvas

In a separate dense 2D profile, triangle submission, value access and axis projection accounted for 17.9%, 17.3% and 14.2% of baseline self time respectively. Shared 2D clip codes now accept inside geometry and reject geometry beyond a common edge early. Crossing segments and polygons still clip against the active nested rectangle, including public `w95_triangle` calls. Full-resolution series reuse projected endpoints and band coordinates and read packed float and double channels across independent ring offsets. Unrotated canvas shapes skip trigonometry and reuse their computed bounds.

[Plot benchmark](../tests/plot_bench.c) times include frame and draw-list construction. Kinds 0–3 use five timed frames and the others use 25, after one warm-up. The four-plot case uses a 1280 × 900 client with four stacked widgets. Other cases use 800 × 600. Commands, vertices, indices and context bytes matched, with zero timed allocations.

| Kind and workload | Inputs per plot | Before ms | After ms | Time change | Vertices |
| --- | ---: | ---: | ---: | ---: | ---: |
| 0 · line envelope | 100000 | 0.886 | 0.938 | +5.9% | 48688 |
| 0 · line envelope | 1000000 | 5.347 | 5.335 | -0.2% | 48960 |
| 1 · orthographic points | 100000 | 2.286 | 2.209 | -3.4% | 3456 |
| 1 · orthographic points | 1000000 | 23.228 | 23.992 | +3.3% | 29440 |
| 2 · orthographic indexed terrain | 100000 | 8.983 | 9.435 | +5.0% | 5562 |
| 3 · orthographic grid | 100000 | 8.688 | 8.895 | +2.4% | 5562 |
| 4 · full line | 100000 | 14.749 | 8.613 | -41.6% | 1200528 |
| 5 · cropped line without sorted hint | 100000 | 8.690 | 4.197 | -51.7% | 30772 |
| 6 · scatter | 100000 | 9.138 | 5.567 | -39.1% | 400540 |
| 7 · shaded band | 100000 | 25.795 | 10.546 | -59.1% | 600534 |
| 8 · four full lines | 10000 | 7.821 | 5.335 | -31.8% | 641592 |

The sorted line still scans visible input and retains first, minimum, maximum and last samples in source order. The million-point result was effectively flat. The 100,000-point envelope and several orthographic cases measured slower in these short runs. Use `W95_DATA_SORTED` only for finite ascending X and opt into `W95_DATA_LOD` where a column envelope is appropriate. Neither option changes stored values. No additional decimation or mesh simplification is enabled.

## Images and layers

A 4096² U16 profile spent about half its sampled time in the generic sample reader. Autorange now scans native data in 256-value blocks with format dispatch per run. Nearest sampling shares one unit weight, reads borrowed rows directly and reuses duplicate rows. Streaming sources keep their read and release ordering. Split comparisons map only the displayed side at each pixel. Layer hatching rejects wholly clipped polygons before walking diagonals and reuses projected contours for perspective faces.

The [image viewer](../tests/scientific_image.c) displays 4096² U16 at 640 × 480 for the initial and autoranged cases. Refresh times average ten frames. Pan and split output use 1280 × 720. [Resampling](../tests/resample.c) uses 4300² doubles to 900² and takes the median of seven pans. The [canvas and layer](../tests/engineering.c) cases use 800 × 600. Times are per frame except where the row specifies a total.

| Workload | Before ms | After ms | Time change |
| --- | ---: | ---: | ---: |
| 100,000 markers and 5,000 layers | 15.063 | 10.658 | -29.2% |
| 5,000 hatched layers at 100× | 15.399 | 1.242 | -91.9% |
| U16 first display | 118.916 | 64.602 | -45.7% |
| U16 cached, 1,000 calls total | 0.099 | 0.100 | +1.0% |
| U16 refresh with autorange | 117.682 | 63.522 | -46.0% |
| U16 native pan | 32.699 | 25.544 | -21.9% |
| U16 split comparison | 51.480 | 24.088 | -53.2% |
| F64 nearest | 5.960 | 4.870 | -18.3% |
| F64 auto area | 33.820 | 34.020 | +0.6% |
| F64 auto aligned copy | 5.220 | 1.450 | -72.2% |
| F64 auto bilinear | 3.230 | 3.400 | +5.3% |
| F64 Gaussian | 89.010 | 91.450 | +2.7% |

Nearest and aligned resampling retained **72,364 → 29,176 bytes** (59.7% less). Area, bilinear and Gaussian filters retained their original weighting and memory. Their timings increased by 0.6–5.3% in this run. The hatched view still emitted 18,360 vertices. The combined marker and layer case kept 50,367,392 context bytes. Temporary storage includes a 2 KiB scan block and a projected contour of up to 256 points (4 KiB on this build).

## Widgets and themes

[UI benchmark](../tests/ui_bench.c) cases use a 1280 × 720 client except for alternating widths in the resizing grid. Times are **microseconds**. Each run takes the median of seven batches of 100 frames after 16 warm-ups. Live bytes cover allocations through the benchmark allocator, including separate document models where used. All 15 cases shown here made zero calls to that allocator during the measured frames. Vertex and index totals matched.

| Case | Before µs | After µs | Time change | Commands | Vertices | Live bytes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| table | 340.70 | 292.25 | -14.2% | 1031 | 15064 | 1043600 |
| sheet | 242.36 | 232.71 | -4.0% | 78 | 14976 | 595952 |
| grid | 270.81 | 186.20 | -31.2% | 1024 → 16 | 16384 | 771840 → 724224 |
| resizing grid | 293.39 | 201.73 | -31.2% | 1024 → 16 | 16384 | 771840 → 724224 |
| nodes | 554.84 | 417.77 | -24.7% | 283 | 10128 | 2797800 |
| MDI | 59.86 | 56.21 | -6.1% | 64 → 48 | 7488 | 293414 |
| tree | 200.19 | 132.41 | -33.9% | 6 | 1214 | 607620 → 83332 |
| tree table | 12.39 | 10.94 | -11.7% | 41 | 1430 | 4893236 |
| code | 60.86 | 38.45 | -36.8% | 11 | 5916 | 13665272 |
| idle controls | 46.05 | 41.74 | -9.4% | 64 → 49 | 5536 | 292736 |
| Windows 95 Classic | 46.00 | 41.76 | -9.2% | 64 → 49 | 5592 | 292736 |
| Windows 95 Dark | 45.88 | 41.63 | -9.3% | 64 → 49 | 5592 | 292736 |
| Windows 2000 Classic | 44.98 | 41.07 | -8.7% | 64 → 49 | 5492 | 292736 |
| Modern Dark | 94.39 | 86.72 | -8.1% | 64 → 49 | 21248 | 849792 |
| Modern Light | 81.86 | 77.30 | -5.6% | 64 → 49 | 19680 | 849792 |

- The million-row, 32-column callback table invoked 544 cell callbacks on the last frame. The separate sheet had 2,048 populated cells. Both retain viewport virtualization. The 1,024-label grid now batches contained text with its parent clip while partial glyphs keep the narrower scissor. The embedded font has a unit-scale path. The code editor batches up to 32 monospaced glyphs and flushes before interleaved selections or bracket highlights.
- The raw 100,000-node tree records collapsed spans in place of a row index for every exposed node. That saved 512 KiB on the expanded tree. Many single-child collapsed branches can require more workspace than before. Directly mutable input still requires a scan. The retained hierarchy already has an expansion index. The editor used 100,000 lines. A baseline profile counted over ten million mesh calls across 7,016 editor frames. The node editor now checks horizontal link bounds before looking up pin rows in the 4,096-device graph. The MDI case submits 16 overlapping windows.
- Each theme draws 16 groups of five updating controls. Modern Dark generated 21,248 vertices versus 5,592 for Windows 95 Classic and took about twice as long. Rounded frames and effects remain enabled where defined. Classic keeps its square-frame path. Style lookup already uses context fields. Additional caches would have to track direct style mutation, scoped overrides, fonts, callbacks and DPI. The profile favored reducing text and mesh work.
- Idle controls measure the cost of resubmission with unchanged values. Separately, after two seconds to settle, both desktop builds made **zero swaps** and used zero measurable process CPU ticks during a three-second idle interval. The new `--stress` view made 124 swaps over three seconds with Mesa software rendering. The desktop waits for events when idle. Live data, animation and diagnostics request continuous frames. Applications retain control of cadence and presentation.

## Reproduction

The comparison uses `bdb2b8b` and `1b7a366` on Linux x86-64, Intel Core i7-7700K, GCC 15.2, C99, `-O2` and the same benchmark sources for each pair. The CPU tests omit diagnostics. The later portability change in `8c70e0c` affects only counter formatting. The script below pins the measured sources. The zoom sweep ran once per header, with two warm-ups and 101 timed frames per case. Other timing tables use the median of three alternating baseline and updated runs, pinned to the same logical CPU for each workload. The sign of each change is `(after / before - 1) × 100`. Scheduling, clocks, frequency and compiler layout affect small differences. Percentiles use C `clock()` samples and can be coarse on some platforms.

Run `make bench-zoom bench-plots bench-ui bench-engineering bench-resample` for current results. The following shell commands compare both headers without changing the checkout. Use the same available CPU for both versions, for example by running the script under Linux `taskset -c 1`. The image and layer runs here used CPU 6.

```sh
set -eu
work=$(mktemp -d)
for rev in bdb2b8b 1b7a366; do
    mkdir -p "$work/$rev/tests"
    git show "$rev:w95.h" > "$work/$rev/w95.h"
    git show 1b7a366:tests/layout_fixture.h > "$work/$rev/tests/layout_fixture.h"
    for name in zoom_bench plot_bench ui_bench scene_cache engineering scientific_image resample; do
        git show "1b7a366:tests/$name.c" > "$work/$rev/tests/$name.c"
        gcc -std=c99 -O2 -Wall -Wextra -Wpedantic -Werror -UNDEBUG \
            "$work/$rev/tests/$name.c" -lm -o "$work/$rev/$name"
    done
done
for rev in bdb2b8b 1b7a366; do
    "$work/$rev/zoom_bench" > "$work/$rev/zoom.csv"
done
for run in 1 2 3; do
    for rev in bdb2b8b 1b7a366; do
        for name in plot_bench ui_bench scene_cache engineering scientific_image resample; do
            "$work/$rev/$name" --bench > "$work/$rev/$name-$run.txt"
        done
    done
done
printf 'Results in %s\n' "$work"
```

For a function profile, build `zoom_bench.c` with `-pg -DBENCH_FRAMES=8` added to the same flags and run `gprof` on the executable and its `gmon.out`. Keep that build separate from timing runs. For interactive inspection, build the desktop demo and run `build/demo --stress`. The [diagnostics API](../API.md#frame-diagnostics) describes the host timings, counter definitions and optional build switch.

## Diagnostics and integration

Define `W95_DIAGNOSTICS` consistently to expose `s_w95_frame_stats`, `w95_frame_stats` and `w95_diagnostics_window`. The two frame snapshots add 160 bytes per context on the test ABI. The window allocates its history on first use. It displays interaction rectangles intersecting the clip, draw and raster geometry, context memory and host-supplied frame, GUI and submission times. Layout and widget processing share the GUI interval. The library adds no clock calls or backend requirements. Leaving the switch undefined removes the instrumentation.

## Validation and limits

- Strict GCC builds passed `make test` including `test-styles`, the OpenGL framebuffer and GLFW focus checks, 21 C99/C++11 optional builds and 33 image configurations. A diagnostics build with scenes excluded also compiled. AddressSanitizer, UndefinedBehaviorSanitizer and float-to-integer overflow checks covered core, plots, editor, nodes, scene edges, scene cache, layers, images and resampling.
- Public-header tests compare clipping paths including perspective, near and far intersections, 100,000× zoom, wide and dashed lines, shared edges, transparency, selection and nested clips. Line and triangle fixtures span ±`DBL_MAX`. Rounding in the input coordinates still limits the smallest representable features. Collinear vertices and nonfinite projections cannot recover lost geometry.
- Desktop smoke checks covered the plot and widget galleries at two scales, the engineering tabs at two scales and the style editor at six scales across all built-in themes. With a deterministic clock, OpenGL captures matched byte for byte across theme views, nodes, sheet, axes and engineering. The survey view changed only in the footer counters on a cache hit.
- Additional paired comparisons matched editor geometry and commands across 140 frames, resampling output in 720 cases, image pixels in 504 cases and layer geometry in 12 views. Peak area error was 1.72 × 10⁻¹⁴ and peak kernel error was 8.42 × 10⁻¹⁶.
- Runtime checks used Linux and Mesa software OpenGL. The diagnostics-enabled zoom benchmark also built with MinGW for 32-bit and 64-bit Windows. The separate resampling test required MinGW ANSI stdio and `-fno-builtin-printf -fno-builtin-fprintf` for its existing long-double output. Windows binaries, other operating systems, hardware GPU drivers and WebGL were not exercised at runtime. The CPU measurements exclude GPU completion and desktop latency.

Full-screen shading, dense overlapping geometry, kernel filtering and scanning mutable data remain significant. The existing tick cache, callback table clipping, simple rectangle fills and embedded atlas already avoid repeated work in the common cases. The review found no measured reason to replace the circle, ellipse, bevel, gradient, shadow or antialiasing algorithms. A face can still cover the whole viewport and several faces can overlap. Bounding each primitive does not give a constant frame time for arbitrary scenes. Global depth sorting, automatic backface removal, hidden-window skipping and backend dirty rectangles could change occlusion, transparency, callback order or focus. Those were left out. No architecture-specific instructions, new library dependencies or relaxed floating-point flags are required.
