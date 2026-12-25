# Styling implementation and validation

The [seven-preset comparison](../README.md#runtime-themes) shows one native OpenGL scene rendered at 1120 × 794 and 100% scale. Each capture has the same editor, signal, default widget painters and controls. [Open that editor in the browser](https://unix-based-system.github.io/W95/?styles&theme=3).

## Architecture

W95 already had a context-local palette, scoped styles, a measured layout tree, a glyph atlas, clipped draw commands and deferred plot replay. The new implementation extends each of these. It keeps IDs, input, focus, selection, editing and application state in their original paths. Existing desktop OpenGL and WebGL renderers consume the same triangle and texture format.

- The [theme guide](themes.md) covers seven built-ins, context-specific registration, update, removal, reset, accent derivation and the nested style stack. The registry compacts after removal and preserves live IDs. A growing registry and stack reserve storage through the context allocator.
- The [editor and file parser](theme-format.md) share 218 typed properties. The parser reads a bounded byte span and publishes a complete result only after validation. Full and delta INI preserve visual values. C export uses named keys. Application font handles, callback functions, pointers and user data remain outside the file.
- The [control](skin-controls.md), [window and text](theme-typography.md) and [scientific view](skin-science.md) guides describe 25 skin kinds and ten type roles. The widget computes input, geometry and values. The default painter or an optional hook draws within the clip. Intrinsic measurement is optional and precedes placement. Complex widgets expose selected parts such as the table header or plot background.
- Square fills and bevels keep their existing drawing paths. Rounded boxes use bounded corner tessellation, optional edge coverage, a shared texture and the existing draw command batching. UI and plot antialiasing can be set independently. The themed font roles reuse the existing embedded resources and application-loaded faces.
- Plot style inheritance tracks the last resolved defaults. Pinning, explicit dataset colors, borrowed categorical palettes, continuous maps and scoped overrides have separate lifetimes. Rasterized scene caches account for relevant lighting and text changes. A plot measurement callback and its painter share the same widget ID.

The design used [Dear ImGui](https://github.com/ocornut/imgui), its [style discussion](https://github.com/ocornut/imgui/issues/707) and [issue 7503](https://github.com/ocornut/imgui/issues/7503), [ImPlot](https://github.com/epezent/implot) and [ImPlot3D](https://github.com/brenocq/implot3d) as references. All library changes are C99 in [w95.h](../w95.h). The demo uses the public API.

## Measurements

The baseline is [481deb0](https://github.com/unix-based-system/W95/commit/481deb04480b79ad2365682a74e99e456764e022). Both builds used GCC 15.2, C99, `-O2` and strict warnings on an x86-64 Intel Core i7-7700K Linux machine. These measurements describe this machine and build. Timing varies with workload and scheduling.

### CPU frame construction

[The UI benchmark](../tests/ui_bench.c) runs 16 warm-up frames and seven batches of 100 timed frames per case. The table reports the median of seven alternating runs per revision pinned to CPU 3. Times are CPU microseconds per frame. Counts refer to retained memory and the final draw list.

| Workload | Before, µs | After, µs | Commands | Vertices | Live bytes after |
| --- | ---: | ---: | ---: | ---: | ---: |
| Callback table | 351.36 | 362.79 | 1,031 | 15,064 | 1,043,600 |
| Spreadsheet | 254.21 | 262.52 | 78 | 14,976 | 595,952 |
| Grid | 280.53 | 286.18 | 1,024 | 16,384 | 771,840 |
| Resizing grid | 308.79 | 299.52 | 1,024 | 16,384 | 771,840 |
| Node graph | 687.95 | 632.09 | 283 | 10,128 | 2,797,800 |
| 16 MDI windows | 58.00 | 58.76 | 64 | 7,488 | 293,414 |

All six workloads reported **zero allocations during timed frames** on both revisions. Counts of commands, vertices and indices matched. Live memory rose by 2,456 bytes in each case. The largest slowdown in the pinned medians was about 3.3%. Small time differences should be treated cautiously. An initial three-run unpinned pass produced a 54.95 to 64.58 µs change for MDI, which prompted the longer, fixed-affinity comparison above.

An intermediate build enabled line smoothing for the Classic node editor through a plot fallback. That took the node workload from 10,128 to 12,720 vertices. Separating plot stroke smoothing from UI smoothing restored the original vertex count. The measurement hook for plots also reuses the draw ID so it cannot change the active range.

The [switch benchmark](../tests/skin.c) cycled 100,000 times through the seven presets with an initialized plot style. It took 0.138 µs per change in the comparison run with zero extra live bytes. This measures selection and resolving style values. Drawing, layout, glyph rasterization and backend submission happen separately. A style occupies 1,560 bytes on this build. The header grew from 2,026,146 to 2,174,357 bytes. The unstripped demo including its editor grew from 1,448,272 to 1,587,056 bytes.

### Desktop and backend

The default desktop used a 960 × 652 GLFW window, Mesa and a virtual X display. A temporary timing build used the demo's existing GUI and render timestamps and recorded elapsed time after buffer swaps. We discarded 25 warm-up frames from each 150-frame run. The desktop rows aggregate three runs each. Each editor row uses one run. CPU and render columns are median elapsed times. FPS is total timed frames divided by elapsed time including swap. Submission time includes driver work and can include synchronization. It does not isolate GPU time.

| Scene | GUI, µs | Render submission, µs | FPS | Commands | Vertices |
| --- | ---: | ---: | ---: | ---: | ---: |
| Classic desktop before | 228.51 | 895.08 | 249.3 | 146 | 6,276 |
| Classic desktop after | 241.77 | 911.85 | 243.6 | 146 | 6,276 |
| Classic desktop with editor | 427.96 | 1,458.53 | 131.3 | 217 | 14,678 |
| Modern Dark desktop with editor | 462.96 | 2,096.35 | 115.5 | 200 | 27,091 |

The new default desktop takes about 13 µs more to build here. The editor adds the property list, previews, plot and history. Rounded antialiased controls produce more triangles than the square Classic path. The current backend still batches these into relatively few commands. Use **View → Diagnostics** for the application's own frame costs. For headless comparison run `make bench-ui bench-styles`.

## Validation

- Compared the default Classic desktop framebuffer to the baseline. The two PNG files matched byte for byte. Draw buffers for 22 representative Classic and Dark controls also matched across four recorded states. The [screenshots](../README.md#runtime-themes) show the same editor in all seven styles.
- Ran `make test` with C99, `-Wall -Wextra -Wpedantic -Werror`. New tests cover [registry, stack, scaling and plot state](../tests/skin.c), [controls](../tests/skin_controls.c), [typography and navigation](../tests/skin_fonts.c), [scientific views](../tests/skin_science.c), [files](../tests/theme_io.c) and [editor interaction](../tests/style_editor.c).
- Ran the CPU suite with AddressSanitizer, UndefinedBehaviorSanitizer and float-to-integer overflow checking. Rechecked the style, core, legacy theme and engineering tests after review fixes. Verified editor history, category reset, duplicate, clipboard transfer, malformed input, all preset file round trips and compilation of exported C.
- Ran OpenGL framebuffer/state checks, GLFW focus tests and desktop, node, widget, engineering, plot and theme smoke runs. The seven presets each rendered all widget families and plot examples at both test scales. Testing found a missing plot on a short high-DPI workspace. Scrolling the styling controls now keeps the plot visible. The editor smoke cycles all seven themes at 75%, 100%, 125%, 150%, 175% and 200%.
- Passed 21 optional and 33 image configurations with C99 and C++11 callers. Checked 32-bit and 64-bit MinGW header syntax. Built with Emscripten 4.0.22 and exercised WebGL in headless Chrome, including the new inspector and live preview.
- Built the adjacent simulator against the header in an isolated output directory. Its native view, wizard preview and application smoke runs passed, including startup, form switching, resize, tile and cancellation.

## Limits and follow-up

Application-defined fixed rectangles can still clip oversized custom typography. A skin is trusted C code. The library clips its paint and blocks accidental widget submission, while applications retain responsibility for pointer lifetime and drawing appropriate focus and disabled cues. Input skins decorate the field and leave text, selection, caret and password protection to W95. Plot and canvas hooks own presentation layers. Some specialized controls inherit shared painting and semantic values without an independent callback.

The editor shows a representative control and plot panel. Use the other demo windows to inspect specialized widgets in context. The inspector uses a readable built-in style while the preview and desktop show the edited values. Undo history is bounded to 20 snapshots. Browser file transfer uses pasted text. Native file replacement requires confirmation and writes directly to the destination. Only built-in inheritance is supported in version 1.

The presets use the existing embedded resources. Weight variants require an application-supplied face. The workstation presets are interpretations, and Classic preserves the original W95 gradient. There is no separate high-contrast preset or automatic contrast guarantee for arbitrary overrides. The [accessibility settings](themes.md#scale-and-accessibility) provide stronger focus and larger targets. No automatic transitions were added. Hover interpolation would require a time source, redraw scheduling and state keyed by widget ID. The current painters preserve immediate feedback and idle behavior. A future opt-in transition layer could keep a bounded set of active changes.

These runs cover virtual displays and software rendering on Linux. Native Windows and macOS display behavior, physical mixed-monitor DPI changes and performance on discrete GPUs still need hardware testing.
