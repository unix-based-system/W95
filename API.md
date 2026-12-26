# W95 API reference

The public declarations appear at the beginning of the header. GUI functions take an explicit `s_w95 *ctx`. Spreadsheet model functions operate directly on an `s_w95_sheet`. Coordinates are integer logical pixels with the origin at the desktop’s upper left. A rectangle includes its left and top edges and ends just before `x + w` and `y + h`. [Public declarations](w95.h)

[Build options](#build-options) · [Focus](#focus-and-capture) · [Themes](#themes-and-style-scopes) · [Controls](#controls) · [Tables](#tables) · [Nodes](#node-editor) · [Visualization](#engineering-and-scientific-visualization) · [Scientific images](#scientific-image-viewer) · [Plotting](#plotting) · [Scalar colors and legends](#scalar-colors-markers-and-legends) · [3D scenes](#interactive-3d-scenes) · [Export](#plot-and-geometry-export) · [Adapters](#platform-and-rendering-adapters)

## Application and scientific extensions

| API family | Contract and examples |
| --- | --- |
| `w95_history_*`, `w95_property_*`, `w95_inspector` | [Value storage, validation, mixed selections and transactions](docs/application.md#property-descriptors) |
| `w95_actions_init`, `w95_action_*`, `w95_command_palette`, `w95_drag_*`, `w95_drop_target` | [Scope priority, descriptors, keyboard handling and borrowed payloads](docs/application.md#actions-and-drag-targets) |
| `w95_workspace_*`, `w95_set_locale`, `w95_services` | [Versioned records, translation and optional host callbacks](docs/application.md#workspace-records) |
| `w95_observe`, `w95_request_frame`, `w95_memory_limit`, `w95_record_frame`, `w95_replay_frame` | [Semantic events, deadlines, allocator limits and input replay](docs/application.md#scheduling-memory-and-diagnostics) |
| `w95_segments`, `w95_transition`, `w95_wizard`, `w95_timeline`, `w95_plot_curve` | [Composable controls and editors](docs/studio.md) |
| `w95_diff_*`, `w95_console_*`, `w95_asset_browser` | [Snapshots, conflict resolution, log retention and provider revisions](docs/studio.md#source-comparison-and-merging) |
| `w95_spc`, `w95_regression`, `w95_qq`, `w95_plot_waterfall` | [Subgroup assumptions, signal rules, statistics and incremental updates](docs/analysis.md) |
| `w95_volume_viewer`, `w95_isosurface`, `w95_image_register`, `w95_flow_trace`, `w95_contour_geometry` | [World coordinates, numerical algorithms and display cache revisions](docs/analysis.md#scalar-volumes) |
| `w95_path_draw`, `w95_draw_replay`, `w95_report_*`, `w95_svg_draw` | [Affine geometry, page lifetime, vector output and supported SVG subset](docs/drawing.md) |

## Extended widget architecture

| Subsystem | Ownership and integration |
| --- | --- |
| Engineering and scientific visualization | The application owns the data, linked navigation and stable selection IDs. Each viewport keeps separate gesture state. The context manages surface textures and scene buffers. [Visualization API](#engineering-and-scientific-visualization) |
| Node editor | Each canvas owns graph descriptions and presentation state. Host callbacks handle editing and validation. [Node Editor API](#node-editor) |
| Hierarchy and lists | The indexed preorder model provides stable node IDs and a cached expansion projection. The tree table shares callback-table painting and header interaction. The virtual list uses clipped row lookup and supplies the checklist and column browser. [Hierarchy and list reference](docs/hierarchy.md) |
| Docking and splitters | The application owns panel registration, geometry preferences and layout snapshots. Docked panels render inside the existing tabs and containers. Detached panels reuse MDI windows, with the same modal routing and z-order. [Layout reference](docs/arrangement.md) |
| Source editor | Each document owns its indexed UTF-8 text, history and lexical state. It borrows the GUI context for input, clipping, scrollbars, clipboard and the shared font atlas. Upload `W95_FONT_WIDTH * W95_FONT_HEIGHT` alpha bytes when building a renderer. [Code editor reference](docs/code-editor.md) |
| Search, dates, dialogs and controls | Completions share the single-line editor, indexed result list and popup routing. The picker and calendar share one Gregorian date grid. Standard dialogs use MDI, application-owned drafts and the existing file provider. [Controls reference](docs/extended-controls.md) |

## Context and frame lifetime

| Call | Contract |
| --- | --- |
| `w95_create(allocator)`, `w95_destroy(ctx)` | Pass `NULL` for the standard allocator or supply both `alloc(user, bytes)` and `free(user, ptr)`. Creation returns `NULL` on failure. Keep the allocator’s user data alive through destruction. |
| `w95_begin_frame(ctx, width, height, input)` | Starts a frame in logical coordinates and copies the input snapshot. Pass `NULL` for an empty snapshot. Submit the current UI again each frame. |
| `w95_end_frame(ctx)`, `w95_draw_data(ctx)` | End the frame to resolve window and popup ordering, then obtain a borrowed view of its vertices, indices and commands. Consume or copy it before starting the next frame. |
| `w95_style(ctx)` | Returns the context’s mutable palette and control metrics. Set colors with `W95_RGBA(r, g, b, a)` or a packed `0xRRGGBBAA` value. Use positive dimensions for controls and nonnegative padding and spacing. |
| `w95_memory_used(ctx)`, `w95_error(ctx)` | Reports bytes tracked by the context allocator and a diagnostic string or `NULL`. Read the diagnostic before the next frame, which clears it. GPU allocations belong to the graphics driver. |
| `w95_set_platform(ctx, platform)` | Copies clipboard callbacks and their user pointer. The getter supplies a readable NUL-terminated UTF-8 string. The setter copies its string before returning. |
| `w95_input(ctx)`, `w95_double_clicked(ctx)` | Expose the current input snapshot and the left-button double-click flag. Widgets can consume wheel steps and keys during submission. Combine double-click detection with the target’s own `pressed` state. |
| `w95_wants_mouse(ctx)`, `w95_wants_keyboard(ctx)` | Query GUI capture after submitting the frame. Use these results to route remaining host input. |
| `w95_set_cursor(ctx, cursor)`, `w95_cursor(ctx)` | Set or query the requested `e_w95_cursor` for this frame. A custom platform adapter applies it to the host window. |

The application owns widget values, edit buffers, menu descriptions and image handles. The context owns focus, interaction capture, window state, layout stacks and reusable draw buffers. Finish using backend adapters before destroying their context.

## Frame diagnostics

Define `W95_DIAGNOSTICS` before including the header in each translation unit. Omit it to compile out both the counters and the window. No timer or platform API is required by W95.

| Call | Contract |
| --- | --- |
| `s_w95_frame_stats w95_frame_stats(const s_w95 *ctx)` | Returns a copy of the last completed frame, or zeros before the first frame and for a null context. Read after `w95_end_frame` to log the current frame. |
| `void w95_diagnostics_window(s_w95 *ctx, bool *open, s_w95_rect initial, double frame_ms, double gui_ms, double render_ms)` | Submit once between frame begin and end at desktop level. Keep the open flag in the application. This function owns the Performance window's begin/end pair. Pass the previous frame's elapsed time, GUI construction time and backend submission time in milliseconds. |

For a host with a persistent visibility flag and measured durations, submit this alongside your other windows.

```c
#ifdef W95_DIAGNOSTICS
w95_diagnostics_window(ctx, &show_performance, (s_w95_rect){32, 32, 360, 312}, frame_ms, gui_ms, render_ms);
#endif
```

The window records up to 120 positive finite frame intervals while drawing. Average FPS is the sample count divided by total elapsed seconds. Supply zero for an unavailable duration. The demo measures start-to-start frame time including any waits. GUI time includes CPU rasterization and any surface updates performed during plot submission. Backend time excludes buffer swap. Driver submission can finish before the GPU does.

| Fields of `s_w95_frame_stats` | What they count between frame begin and end |
| --- | --- |
| `interactions`, `visible_interactions` | Submitted interaction rectangles with an ID and the subset intersecting the current clip. A compound control can submit several. Passive labels can submit none. Visibility here ignores overlying windows. |
| `peak_bytes`, `windows`, `vertices` | High-water context bytes, visible windows and submitted vertices. |
| `commands`, `triangles` | Final draw-list commands and index triples, including the diagnostics window itself if drawn. |
| `allocations`, `bytes` | Successful context allocation calls this frame and live context bytes at frame end. Separate document allocators, caller storage and driver memory are outside these counters. |
| `scene_faces`, `scene_rejected` | Input triangles reaching scene face processing and those discarded there before drawing, including early viewport, plane and backface rejects. Whole objects skipped upstream and later pixel depth failures are outside these counts. |
| `scene_triangles`, `scene_hits` | Filled triangles sent to the rasterizer after clipping, and reused scene rasters. A clipped face may generate several triangles. A hit bypasses face processing. |

Use `w95_frame_sample`, `w95_frame_percentiles` and `w95_frame_csv` for custom logging. [Capture and overlay examples](docs/application.md#scheduling-memory-and-diagnostics) describe snapshot lifetimes. The window and counters have their own cost. For timing runs, close the window or build without the define. See the [benchmark protocol and results](docs/performance.md).

## Build options

Define `W95_IMPLEMENTATION` in one C99 translation unit. Set optional subsystem macros before the first include and use the same configuration in every C or C++ translation unit. The default build includes the portable widgets and analysis APIs. Rendering adapters and document exporters require opt-in defines. See [optional configurations and C++ linking tests](docs/optional.md).

| Define | Effect |
| --- | --- |
| `W95_NO_APPLICATION` | Omit history, typed bindings, actions, drag payloads, workspace records, localization, services, replay and scheduling. Diagnostics can still use the observer. |
| `W95_NO_STUDIO`, `W95_NO_ANALYSIS` | Independently omit the [Studio](docs/studio.md) and [analysis](docs/analysis.md) APIs. |
| `W95_NO_SIMD` | Use portable scalar color interpolation even in an SSE2 build. |
| `W95_VECTOR`, `W95_REPORT`, `W95_SVG`, `W95_PDF` | Enable paths, reports and individual document formats. Reports include vector and software rendering. Each format enables reports. |
| `W95_SOFTWARE`, `W95_MINIFB`, `W95_SDL3` | Enable CPU output or a particular desktop host. Both hosts include software rendering. |
| `W95_DIAGNOSTICS` | Adds [frame counters and an optional performance window](#frame-diagnostics). The desktop demo enables it. |
| `W95_NO_NODES` | Omits the retained graph editor, its layout operations and diagram exports. The 2D canvas, layer viewer and hierarchy controls remain available. |
| `W95_NO_RESAMPLE` | Omits the CPU sampler, scientific image viewer, ROI analysis and associated exports. Basic image transforms, texture widgets and codecs remain available. |
| `W95_NO_SCENE3` | Omits interactive 3D views, the model viewer, gizmo, scene rendering, indexed solid generation and geometry exchange. The orthographic `w95_plot_spatial`, `w95_project3` and low-level raster functions remain available. |
| `W95_NO_GEOMETRY_IMPORT` | Excludes the bounded geometry readers while retaining scene rendering and export. Define `W95_GEOMETRY_MAX_BYTES` to change the default 256 MiB input limit. |
| `W95_NO_IMAGES` | Omits bitmap codecs, bitmap upload, framebuffer capture, plot encoding and both scientific image encoders. Raw textures, surfaces, resampling, scientific inspection and CSV export remain available. |

For finer [codec control](docs/images.md), use `W95_NO_IMAGE_FILES`, `W95_NO_PNG_DECODE`, `W95_NO_PNG_ENCODE`, `W95_NO_JPEG_DECODE` or `W95_NO_JPEG_ENCODE`. The implementation defaults to 48 child window slots (`W95_MAX_WINDOWS`) and eight nested menu panels (`W95_MENU_DEPTH`). `W95_ASSERT(condition)` defaults to the standard C assertion. Recompile all translation units when upgrading because public descriptors have gained fields.

## Themes and style scopes

New contexts start with `W95_THEME_CLASSIC`. Apply a preset before frame submission to change all windows at once. See the [complete guide and migration notes](docs/themes.md), [control hooks](docs/skin-controls.md), [type roles](docs/theme-typography.md), [scientific views](docs/skin-science.md) and [INI format](docs/theme-format.md).

| Call | Contract |
| --- | --- |
| `w95_create_themed(allocator, id)` | Create with any built-in ID. Returns null for a bad ID or allocation failure. |
| `w95_theme_count(ctx)`, `w95_theme_id(ctx, index)` | Enumerate built-ins followed by live custom presets. Invalid indices return −1. |
| `w95_theme_current(ctx)`, `w95_theme_name(ctx, id)`, `w95_theme_description(ctx, id)` | Query the selected preset or borrow a label. Copy registered strings before modifying the registry. |
| `w95_theme_defaults(id, &out)`, `w95_theme_get(ctx, id, &out)` | Copy independent built-in defaults, or resolve a context preset. The legacy Classic/Dark and registered palette paths retain active sizing and window options when switching among themselves. Use detached output storage. |
| `w95_theme_add(ctx, name, description, &style)`, `w95_theme_register(ctx, &style)` | Register a full preset or a legacy palette. Returns a context-local ID or −1. |
| `w95_theme_update(ctx, id, &style)`, `w95_theme_remove(ctx, id)`, `w95_theme_reset(ctx, id)` | Replace a custom preset, remove it outside a style scope or restore original values. Reset can also restore an active built-in. |
| `w95_theme_apply(ctx, id)`, `w95_style_apply(ctx, &style)` | Apply a named preset or a working copy. A working copy keeps the selected preset ID. |
| `w95_theme_accent(&style, rgba)` | Derive related highlights and a contrasting foreground. Use an opaque color. |
| `w95_style_property(key)`, `w95_style_read`, `w95_style_write`, `w95_style_equal` | Inspect, validate and compare individual properties in the range from zero to `W95_STYLE_COUNT - 1`. |
| `w95_style_push`, `w95_theme_push`, `w95_visual_style_push`, `w95_push_color`, `w95_push_int`, `w95_push_float`, `w95_push_pair`, `w95_push_skin` | Save the current GUI, theme ID and plot state. Call `w95_style_pop(ctx)` once per successful push. A frame cannot pop an outer scope. Leaked frame scopes unwind at frame end and set `w95_error`. |
| `w95_control_height(ctx)`, `w95_type_line(ctx, role)`, `w95_type_set(ctx, role)` | Get logical control height, measure a role or select a role and return the previous role. |
| `w95_box(ctx, rect, fill, end, border, width, radius, corners)` | Fill a solid or vertically graded box. Zero end color selects solid fill. Combine `W95_CORNER_*` flags to round specific corners. |
| `w95_plot_style_pin(ctx, pin)` | Hold the current plot style through UI changes. Unpin to resume tracking fields that still match the last inherited defaults. |
| `w95_theme_import`, `w95_theme_export` | Read a versioned INI byte span or write full INI, delta INI or C99. Caller owns the buffers. |

Scope a whole container or plot through its end call. Individual plot fields that still equal their previous defaults follow the theme. Keep custom colormap arrays and callback user data alive while any active, registered or saved style refers to them.

## Identities and input

A widget caption such as `"Open##recent"` displays **Open**. The entire string contributes to its identity. Identical labels in the same scope receive distinct IDs in submission order. For reorderable items, use a stable item key with `w95_push_id`, or give each item a distinct hidden suffix.

| Call | Contract |
| --- | --- |
| `w95_id(ctx, label)` | Generates a scoped ID and consumes that label’s next occurrence. Generate it once per item per frame, then reuse the result for state, interaction and popup calls. |
| `w95_push_id(ctx, key)`, `w95_pop_id(ctx)` | Scope a set of child IDs to a stable application key. Pop once per successful push. |
| `w95_state(ctx, id, size)` | Returns persistent, initially zeroed storage or `NULL` on failure. Use the same nonzero size for a given ID. The context releases these blocks at destruction. |
| `w95_interact(ctx, id, rect, focusable)` | Routes input through the current clip, window and popup. Returns `hovered`, `pressed`, `held`, `released`, `clicked`, `focused` and `disabled`. Mouse activation requires a captured press followed by a release over the item. Focusable controls also activate with Enter or Space. |
| `w95_set_disabled(ctx, disabled)` | Applies to subsequently submitted controls. Restore the enclosing value after the disabled controls. Each frame starts enabled. |

### Focus and capture

See the [focus API, shortcut table and example](README.md#focus-and-keyboard-navigation). All IDs, pending requests, window history and capture belong to one context. A window ID is a hash of the full title. A widget's ID includes its scope and occurrence. Geometry changes preserve both. Never store an application pointer in place of a widget ID.

- **Submission timing.** Use `w95_focus_next(ctx)` directly before the intended control, including its first appearance. The next-control options are one-shot and reset at frame start. For multi-part controls, each independently focusable part can have its own ID. `w95_last_widget_id(ctx)` reports the latest such submission, including a disabled or opted-out target. Read it before submitting another control.
- **Programmatic changes.** During a frame, `w95_set_widget_focus(ctx, id)` can target a control already registered that frame. Between frames it uses the last completed list. Moving focus after a field has received input leaves that frame’s text and key presses with the original field. Use `w95_request_focus(ctx, id)` to target the following frame. An active drag or a new pointer press takes precedence over that request.
- **Traversal.** `w95_set_next_tab_order(ctx, order)` applies within an owner, including its nested layout scopes. Submit controls in reading order when using the default priority. Tab checks the preceding frame's registration list and retries against the new list if its destination disappears. New geometry, scroll offsets and late focus changes can require a subsequent paint. Submit a newly opened modal before background controls if it must intercept input from the start of its first frame. W95 cannot undo application actions already returned earlier in the frame.
- **Focus history.** `w95_restore_focus` tries one previous target. MDI windows and visited tab pages also remember their last focused child. The popup saves and restores its opener separately. W95 supports one popup surface with a submenu stack and multiple modal MDI windows. The top modal remains the input boundary even if focus is cleared. A closed or disabled target loses keyboard focus at frame end.
- **Keys.** Use `W95_BUTTON_DEFAULT` for Enter with no target or a single-line editor, and `W95_BUTTON_CANCEL` for Escape. Use one of each per surface. Focused buttons also respond to Enter and Space. Editors that accept Enter and inline edits claiming Escape have priority. `w95_accelerator` consumes a matching assigned chord once, respects the current owner and skips text input, common editing chords and shortcut recording. Submit it in the target window. Use `&` in menu captions and `w95_set_next_mnemonic` for an explicit control binding. The application supplies the visible hint for a control.
- **Pointer.** Within a surface submit overlapping hits in priority order. The first eligible hit owns the press. The captured ID receives held and release states outside the clip, including over other windows. A release outside the control ends capture without a click. A hidden or disabled capture owner and host focus loss cancel the operation. Query `w95_mouse_capture` for the held ID and use the broader `w95_wants_mouse` and `w95_wants_keyboard` queries when routing host input.
- **State and drawing.** A selection, toggle value or read-only flag belongs to the underlying model. A read-only code editor can still take focus, navigate and copy. A disabled widget cannot take focus. Custom widgets should check `action.focused` before using keys and paint `w95_focus_ring` after drawing the content, including host-rendered viewports. Respect `action.held` and `action.released` independently of hover.

## Layout, clipping and drawing

Grids and boxes arrange controls in every client. For examples of measured forms, tabs, explicit trees, policies, ownership and scrolling, see the [layout guide](docs/layout.md).

| Call | Contract |
| --- | --- |
| `w95_client_rect(ctx)`, `w95_last_rect(ctx)` | Inspect the current client bounds or the last submitted slot in desktop pixels. |
| `w95_layout_box(ctx, kind)`, `w95_layout_grid(ctx, columns)` | Configure the current client's horizontal box, vertical box or grid before submitting children. A new client defaults to a vertical box. |
| `w95_layout_next_hint(ctx, hint)`, `w95_layout_next_cell(ctx, cell)` | Supply sizing policies or a grid position and spans for the next child. |
| `w95_layout_spacer(ctx, hint)`, `w95_layout_slot(ctx)` | Add a spacer, or consume one slot for a custom widget. |
| `w95_panel_begin(ctx, id, padding)`, `w95_end_container(ctx)` | Place a nested client with its own layout, ID scope and clip. End each successful begin. |
| `w95_split_region_begin(ctx, label, region, padding)`, `w95_popup_client_begin(ctx, label, padding)` | Open a pane returned by a splitter in the current client and frame, or the client of the currently open popup. Pair each successful begin with `w95_end_container`. |
| `w95_push_clip(ctx, rect)`, `w95_pop_clip(ctx)` | Intersect the current clip with an absolute rectangle. Pop once per successful push, including a push whose intersection is empty. |
| `w95_clip_rect(ctx)` | Returns the current drawing clip in desktop pixels, including nested clips and scroll viewports. A null context or a call outside a frame returns a zero rectangle. Overlapping windows can still obscure the clipped region. |
| `w95_intersection(a, b)`, `w95_inset(rect, amount)`, `w95_contains(rect, x, y)` | Intersect, inset or hit-test rectangles. |

Use `w95_fill`, `w95_outline` and `w95_triangle` for solid geometry. A filled rectangle one pixel wide or high forms a vertical or horizontal line. `w95_bevel(ctx, rect, sunken)` draws themed border edges. `w95_focus_ring(ctx, rect)` draws a dotted outline.

`w95_text` and `w95_text_n` draw at the supplied top-left position. `w95_text_width` and `w95_text_width_n` measure with the same glyph advances. The length in the `_n` variants is a byte count. The embedded antialiased 12-pixel font covers printable ASCII, Latin-1 and additional Western characters such as the euro sign. UTF-8 input outside the available glyph set uses a replacement glyph. Use `w95_font_line(ctx)` for the active height. `W95_FONT_LINE` is the native bitmap height.

`w95_picture(ctx, rect, texture, u0, v0, u1, v1, tint)` draws a textured quad. UVs run from 0 through 1 across an entire texture, with `(0, 0)` at the upper left. Opaque white preserves the image colors. For bilinear sampling call `w95_picture_filtered` with the same arguments and a final `true`. All primitives use the current clip and draw layer.

Use `w95_stock_icon(ctx, icon, size, scale)` to borrow one of the [39 stock icons](docs/icons.md#atlas-backends-and-origin). Pass the logical size and integer display scale. The OpenGL and GLFW/OpenGL renderers register the atlas during creation. For a custom renderer, allocate `W95_ICON_ATLAS_WIDTH * W95_ICON_ATLAS_HEIGHT * 4` bytes, fill them with `w95_icon_atlas(rgba)`, upload the RGBA pixels and call `w95_bind_icon_atlas(ctx, texture)`. The renderer owns the texture.

## Font management

The [font guide](docs/fonts.md) covers ownership examples, merging, cache limits, rendering quality, format support and Unicode limitations. Handles and the font stack are local to one context. The API accepts sfnt TrueType outlines and indexed TTC faces. CFF and CFF2 are unsupported. The embedded face needs no configuration.

| Calls | Contract |
| --- | --- |
| `w95_font_load_file(ctx, path, name, face)` | Load once. The last argument is a zero-based collection index. A null name selects the family name. Returns `W95_FONT_INVALID` on failure. Read `w95_error(ctx)` before starting another frame. |
| `w95_font_load_memory(ctx, data, bytes, name, face, ownership)` | Choose `W95_FONT_COPY`, `W95_FONT_BORROW` for persistent immutable bytes or `W95_FONT_TAKE` for a context-allocator block transferred on success. |
| `w95_font_load_zlib(ctx, data, bytes, unpacked, name, face)` | Decompress a zlib stream with a known output length. Requires the PNG decoder. |
| `w95_font_find(ctx, name)`, `w95_font_at(ctx, index)`, `w95_font_info(ctx, id, &info)` | Look up by name, enumerate from zero or inspect a registration. The info strings are borrowed. |
| `w95_font_set_default(ctx, id, size)`, `w95_font_push(ctx, id, size)`, `w95_font_pop(ctx)` | Select a face and logical size. Use `W95_FONT_CURRENT` to change only the size, zero size to keep the current size, and `W95_FONT_EMBEDDED, W95_FONT_LINE` for the native bitmap. Pop each successful push. |
| `w95_font_current(ctx)`, `w95_font_size(ctx)`, `w95_font_line(ctx)`, `w95_font_metrics(ctx)` | Query the active face, logical size, line height or ascent, descent, gap, baseline and line height. |
| `w95_font_has_glyph(ctx, id, cp)` | Test a Unicode scalar in the specified face before applying fallbacks. |
| `w95_font_merge(ctx, base, source, range)`, `w95_font_clear_merges(ctx, base)` | Append a fallback or priority range, or clear all rules for a base. The source remains a separate registration. |
| `w95_font_remove(ctx, id)` | Rejects an active, stacked, merged, embedded or invalid handle. Frees owned source data and retires cached pages at a safe boundary. |
| `w95_font_configure(ctx, config)`, `w95_font_preload(ctx, text)` | Choose page sizes, cache budget, quantization, sampling, snapping and eviction before drawing. Optionally populate the cache with a UTF-8 sample at the active size and density. |
| `w95_font_stats(ctx)`, `w95_font_page(ctx, index, &page)`, `w95_font_clear_cache(ctx)` | Inspect cache counters, borrow a page or request a reset. Pending draw data keeps its pages until the next frame. |
| `w95_set_pixel_scale(ctx, ratio)`, `w95_pixel_scale(ctx)` | Set or query the physical pixels per logical unit. Supply the ratio once per display change before drawing. |

For example, load the demo's [W95 Symbols array](demos/demo_symbols.h) at setup and make its icons available while using the original text face.

```c
s_w95_font symbols = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), "Symbols", 0, W95_FONT_BORROW);

if(symbols != W95_FONT_INVALID){
    s_w95_font_range range = {.first = 0xe000, .last = 0xe003, .advance = 18, .spacing = 2};
    w95_font_merge(ctx, W95_FONT_EMBEDDED, symbols, range);
}
```

In a frame, `w95_button(ctx, "\xee\x80\x80 Save")` uses the private-use save glyph. To position a glyph or bitmap separately, choose a [structured caption](docs/icons.md).

## Native images

The memory and file APIs operate without a GUI context. They detect PNG and JPEG from their signatures. Pass `NULL` for defaults or customize a copy of `w95_image_defaults()`. The optional last argument receives a static error message on failure and `NULL` on success.

| Operation | Calls |
| --- | --- |
| Read dimensions, depth and channel counts | `w95_image_probe(data, size, &info, options, &error)` or `w95_image_probe_file(path, &info, options, &error)` |
| Decode to CPU pixels | `w95_image_decode(data, size, &bitmap, options, &error)` or `w95_image_load(path, &bitmap, options, &error)` |
| Encode with `W95_IMAGE_PNG` or `W95_IMAGE_JPEG` | `w95_image_encode(format, &bitmap, &buffer, options, &error)` or `w95_image_save(path, format, &bitmap, options, &error)` |
| Release owned output | `w95_bitmap_free(&bitmap)` and `w95_image_buffer_free(&buffer)` |
| Upload to an `s_w95_image` | `w95_gl_image(renderer, &bitmap)` or `w95_glfw_image(backend, &bitmap)`. Release the returned `.texture` with the corresponding delete function. |
| Capture top-down RGBA8 before swapping | `w95_gl_capture(renderer, width, height, &bitmap, options, &error)` or `w95_glfw_capture(backend, &bitmap, options, &error)` |

`s_w95_bitmap` stores top-down gray, gray-alpha, RGB or straight RGBA samples, with `stride` and `size` in bytes. Decoding returns packed 8-bit pixels by default. Set `keep_16` to retain native-endian 16-bit PNG samples. Encoding accepts padded rows. JPEG composites alpha onto `background`, white by default. File operations are synchronous. Probing skips pixel decoding and cannot detect every corrupt stream.

Use fresh output structs. The output owns its allocation independently of the input and retains its allocator callbacks. Free the result once, including when a later operation fails. Successful upload allows immediate CPU bitmap release. Check for a zero texture and use `w95_error(ctx)` to diagnose upload errors. [Formats, feature switches, limits and examples](docs/images.md)

## CPU image resampling

`w95_resample(&cache, &source, &view, output)` reads native, top-down samples and writes a packed, top-down array of doubles. It needs no GUI, image codec or GPU. Keep a zero-initialized `s_w95_resampler` for repeated calls. Optionally supply its `allocator` before first use. Call `w95_resampler_free(&cache)` to release all retained memory, including after a failure. Never copy a live cache or use it concurrently. `w95_resampler_bytes(&cache)` counts retained allocation sizes excluding allocator overhead, the source and your output.

### Input, output and coordinates

- In `s_w95_source`, set `width`, `height`, `data`, `format` and optionally `stride` in bytes. Zero stride means packed. Scalar formats include unsigned `W95_SAMPLE_U8` and `W95_SAMPLE_U16`, signed `W95_SAMPLE_I16` and `W95_SAMPLE_I32`, and floating-point `W95_SAMPLE_F32` and `W95_SAMPLE_F64`. Multibyte samples use native byte order. `W95_SAMPLE_RGB8` and `W95_SAMPLE_RGBA8` have three and four interleaved components. Each component is filtered independently in its original units. For color-correct compositing, supply linear, premultiplied samples and handle display transfer and alpha conversion in the application.
- Alternatively, set `read(x, y, user)` to provide one double per native pixel. This takes precedence over the buffer. Optional `release(first, end, user)` reports blocks of up to 64 rows read from the source, excluding `end`. It can advise the operating system to evict mapped pages. A later filter pass can request the same data again.
- In `s_w95_sampling`, set `width` and `height` to the output dimensions. Supply space for `width * height * channels` doubles, disjoint from the input. All input and output axes must be in 1 through 16,777,216. The function returns false on invalid parameters, arithmetic size overflow or allocation failure.
- The upper left source edge is (0, 0). The center of sample (i, j) is (i + ½, j + ½). Output column k covers the interval from `x + k * step_x` to `x + (k + 1) * step_x`. Rows use `y` and `step_y` independently. Origins must be finite and steps must be finite and positive. One horizontal profile uses a height of one, `y = 0` and `step_y = 1`.
- Empty intersections return NaN. Area sampling clips the footprint at the source boundary. Center-based filters clamp the sampling center to the outermost source centers, truncate their support to available pixels and normalize. NaN and infinite input samples contribute neither intensity nor weight. A zero remaining weight produces NaN. The output preserves negative values and overshoot. Apply windowing, color mapping, quantization and display gamma afterward.

### Filters

| `view.filter` | Behavior and trade-offs |
| --- | --- |
| `W95_FILTER_AUTO` (zero) | Chooses per axis. Reduction uses area averaging. Aligned unit steps copy the native samples. Fractional unit steps and enlargement use linear interpolation. |
| `W95_FILTER_NEAREST` | Copies the sample containing the footprint center. Useful for pixel inspection. Reduction can fold fine texture into false patterns. |
| `W95_FILTER_AREA` | Weights finite samples by their exact rectangular overlap. Conserves the mean of fully covered regions to floating-point precision. A box filter has sidelobes, so some aliasing can remain. |
| `W95_FILTER_BILINEAR` | Uses triangular weights. Smooth, with some loss of fine contrast. |
| `W95_FILTER_BICUBIC` | Catmull–Rom cubic, radius two. Sharper edges can come with ringing and overshoot. |
| `W95_FILTER_LANCZOS2`, `W95_FILTER_LANCZOS3`, `W95_FILTER_LANCZOS4` | Windowed sinc with the selected radius. Larger supports increase cost and can produce halos. |
| `W95_FILTER_GAUSSIAN` | Gaussian low-pass sampled at the output centers, truncated at four standard deviations. Set `sigma` in 0.1 through 8, or zero for 0.6. Stronger smoothing suppresses more aliasing and more real texture. |

During reduction, linear, cubic, Lanczos and Gaussian supports widen by the step along each axis. `disable_aa = true` disables widening and changes automatic reduction to direct bilinear sampling. Explicit area and nearest retain their definitions.

### Caching and navigation

Every call starts from source samples. Set `source.revision` to a nonzero generation and change it whenever the input or callback result changes, including when recycling a buffer address. Zero disables reuse of sample data across calls. Mapping and weight arrays can still be reused.

Small sources use an 8 MiB allowance for scalar values and optional short prefix integrals. Large sources normally stream visible rows through a rolling buffer. Wide kernels reuse horizontally filtered rows up to a 4 MiB target, with room for at least one row. For expensive scalar callbacks, set `cache.sample_budget` to a byte budget covering `source.width * source.height * sizeof(double)` to retain the selected native scalar field. A stable revision is required. The allocation fills lazily as spans become visible. Zero disables this extra storage. Mapping tables, coverage metadata and scratch buffers are separate from that budget.

Use `w95_image_fit(&t, source.width, source.height, width, height, W95_FIT_IMAGE)` to center an `s_w95_image_transform` within the viewport. Other modes are `W95_FIT_WIDTH`, `W95_FIT_HEIGHT` and pixel-aligned `W95_FIT_ACTUAL`. `w95_image_zoom(&t, cursor_x, cursor_y, new_scale)` holds the viewport-relative cursor location fixed. `w95_image_pan(&t, dx, dy)` translates by viewport pixels. Use pixel centers for mouse positions.

```c
s_w95_sampling view = {
    .width = width, .height = height,
    .x = -t.x / t.scale, .y = -t.y / t.scale,
    .step_x = 1.0 / t.scale, .step_y = 1.0 / t.scale
};
bool ok = w95_resample(&cache, &source, &view, output);
```

See the [example](demos/demo_resample.c) and [accuracy and performance checks](docs/resampling.md).

## Engineering and scientific visualization

The [custom visualization guide](docs/visualization.md) covers viewport integration, shared state and resource ownership. Each interactive view consumes a layout slot in the active client. Keep one state record per visible control. Link only the presentation data that should move together. Changes reach controls submitted later in the frame immediately and earlier controls on the next frame.

### Shared viewport, selection and surfaces

| Call | Contract |
| --- | --- |
| `w95_viewport(ctx, label, take_wheel)` | Reserve an expanding slot with focus and left-button capture. Read `bounds`, `action` and `wheel` from the returned `s_w95_viewport`. A true `take_wheel` consumes vertical steps on hover. |
| `w95_viewport_input(ctx, id, area, button, take_wheel)` | Route input for an explicit rectangle without consuming a layout slot. The captured button remains active through release. Use `w95_push_clip` and `w95_pop_clip` around custom drawing. |
| `w95_selection_has(&selection, id)`, `w95_selection_set(&selection, id, toggle)` | Provide a writable `uint64_t` array in `s_w95_selection.ids` and set its `capacity`. A nonzero ID replaces the selection or toggles membership. Zero clears it. A change increments `revision` and returns true. Invalid storage, an unchanged selection and an addition beyond capacity return false. |
| `w95_screen_segment(ctx, a, b, color, thickness, pattern)`, `w95_polygon(ctx, points, count, fill)` | Draw a patterned stroke or fill a simple polygon of 3 to 4096 submitted points in absolute logical pixels. The polygon can be concave. |
| `w95_annotation_arrow(ctx, a, b, color, thickness, head)`, `w95_dimension(ctx, a, b, offset, label, color)` | Draw an arrow toward `b`, or a double-ended dimension with extension lines and an optional label. Sizes and signed normal offsets use logical pixels. |
| `w95_surface_renderer(ctx, callback, user)` | Install a [surface callback](#writing-a-renderer). Changing the renderer releases all retained surfaces through the previous callback. |
| `w95_surface_present(ctx, id, area, rgba, unchanged)` | Draw a complete packed, top-down RGBA8 buffer sized to `area.w` by `area.h`. A true `unchanged` permits reuse of a valid texture of the same size. Supply a stable, nonzero ID per image and the complete buffer even on a cache hit. |
| `w95_surface_update(ctx, id, area, rgba, dirty)` | As above, with a dirty rectangle in image-local pixels. W95 intersects it with the image, requesting a full upload on creation, resize or recovery after a failed transfer. |
| `w95_surface_drop(ctx, id)` | Release the retained surface after its last draw list has been consumed. Returns false if absent. Context destruction releases remaining surfaces. |

### 2D canvas

Initialize one `s_w95_canvas` with `w95_canvas_default()`. The [canvas guide](docs/canvas.md) describes shape fields, mouse bindings, snapping and engineering dimensions. The host can generate shapes each frame or keep arrays across frames. Set `canvas.link` to an initialized `s_w95_view2` to share navigation and `canvas.selection` to a shared ID set for multiple selection.

| Call | Contract |
| --- | --- |
| `w95_canvas_begin(ctx, label, &canvas)`, `w95_canvas_end(ctx, &canvas)` | Begin reserves a clipped viewport and handles input. Call end once after a successful begin. Read `hovered`, `selected`, `changed`, `cursor` and `snapped` after end. Apply `drag_delta` to the original position of `dragged` when `committed` is true. |
| `w95_canvas_draw(ctx, &canvas, layer, shapes, count)` | Submit borrowed `s_w95_shape` records in paint order. Pass a null layer for defaults or an `s_w95_canvas_layer` with visibility, opacity, selection and clipping settings. Zero object IDs are passive. False signals a submission failure. Keep referenced textures valid through rendering. |
| `w95_view2_screen(view, area, world)`, `w95_view2_world(view, area, screen)`, `w95_view2_local(area, screen)` | Transform double-precision points using the world center and signed logical pixels per unit. Local coordinates are relative to the area's upper left. |
| `w95_view2_zoom(&view, area, screen, factor, minimum, maximum)`, `w95_view2_fit(&view, area, box, margin, stretch)` | Zoom at an absolute cursor position or fit an `s_w95_box2` with pixel margins. A stretched fit scales axes independently. Both work outside a frame. |
| `w95_canvas_units(&canvas, world)`, `w95_canvas_world(&canvas, units)` | Convert between world and engineering coordinates using `unit_origin` and `units_per_world`. |
| `w95_path_hit(points, count, closed, filled, point, tolerance)` | Test distance to a path and optionally the interior of a closed polygon. Use the same coordinate system for the vertices, query and tolerance. |
| `w95_path_measure(points, count, area)`, `w95_angle2(a, vertex, b)` | Compute open path length or absolute polygon area, or the unsigned angle in radians at the middle point. A zero-length angle arm gives NaN. |

### Layers and cross-sections

Initialize `s_w95_layer_view` with `w95_layer_defaults()`. The [layer guide](docs/layers.md) covers orientation, contours, tolerance colors, repetition and exploded displays. Each `s_w95_layer_stack` borrows its ordered `s_w95_layer` records. Repeated sequences share IDs. The view embeds a canvas and uses its navigation and selection fields.

| Call | Contract |
| --- | --- |
| `w95_layer_view(ctx, label, &view, stacks, count)` | Display adjacent stacks at a common scale. Returns true on successful submission. `distorted` indicates a nonproportional display. An optional `edit(user, layer)` handles double-clicks when editing is enabled. |
| `w95_layer_legend(ctx, label, &view, &stack)` | Submit a separately scrollable key. Returns true for a row action. Selection uses the canvas state. Visibility actions write to the layer records. |
| `w95_stack_thickness(&stack, &total)` | Validate dimensions and limits, then sum physical gaps and present material across repeats. Hidden layers retain their thickness. A missing layer contributes its gap only. |
| `w95_layer_status(&layer)`, `w95_layer_color(&view, &layer)` | Status is −1 below or +1 above the supplied limits, otherwise zero. Check `has_limits` and `missing` before interpreting zero. Resolve color by material, compliance, deviation or scalar. |
| `w95_layer_isolate(&stack, id)` | Hide all other IDs. Pass zero to show all layers. |

### Scientific image viewer

Zero-initialize an `s_w95_image_viewer` and supply an `s_w95_scientific_image` containing a borrowed [native source](#input-output-and-coordinates), optional `spacing`, edge `origin`, `units` and `channel`. Natural color uses channel zero. Choose channels 1 through 4 where present to map one component. The [scientific image guide](docs/scientific-image.md) covers overlays, comparison modes, ROI editing, statistical conventions and export examples.

| Call | Contract |
| --- | --- |
| `w95_image_viewer(ctx, label, &viewer, &image)` | Submit a viewport. On success inspect `hovered`, `pixel`, `picked`, `crosshair`, `active`, `roi_changed` and `dragging`. Link navigation through a shared `s_w95_image_navigation` pointer in `viewer.link`. |
| `w95_image_render(&viewer, &image, width, height)` | Render a mapped viewport without a context. Both submission paths expose packed RGBA8 in `viewer.rgba` until the next render or free. Increment `source.revision` for changed data and `palette_revision` for custom palette edits in place. |
| `w95_image_viewer_free(&viewer)` | Release CPU buffers and resampler caches. Keep one owner for each initialized viewer. Uploaded surfaces belong to the GUI context. |
| `w95_image_to_screen(&viewer, pixel)`, `w95_image_from_screen(&viewer, screen)` | Transform original image edge coordinates after a successful render, accounting for quarter turns and flips. Pixel centers have half-integer coordinates. |
| `w95_image_pixel(&image, x, y, &pixel)` | Read an integer source location, its original channels and calibrated center. The GUI hover record also contains the mapped display color. |
| `w95_image_compatible(&a, &b)` | Check dimensions, spacing, origin and unit strings. Pair, split, blend, difference, absolute difference and ratio require compatible inputs. Arithmetic comparisons operate before resampling. |
| `w95_image_window(&viewer, window, level)`, `w95_image_percentiles(&viewer, sorted, count, low, high)` | Set a manual range from width and center or sorted finite samples and percentiles in [0, 100]. Clear `manual_range` for automatic fitting. |
| `w95_roi_statistics(&image, roi, outputs, &stats)` | Scan a region or the whole source for a null ROI. Counts include all member pixels. Finite samples supply population variance and other intensity statistics. Optional `s_w95_roi_outputs` supplies caller-owned histogram bins and sorted storage for median and quantiles. |
| `w95_roi_percentile(sorted, count, percentile)` | Interpolate between sorted samples at index `(count - 1) * percentile / 100`. |
| `w95_image_profile(&image, a, b, strip, physical, count, distance, values)` | Sample the native line between endpoints and average finite samples across the strip. Return optional distances in calibrated units or pixels. |
| `w95_image_csv`, `w95_roi_outline_csv`, `w95_roi_csv`, `w95_profile_csv`, `w95_annotations_csv` | Stream source or ROI pixels, ROI geometry, statistics, profile or histogram XY pairs, and annotations through `w95_image_write_fn`. Each writer ends with `write, user` and stops on a rejected chunk. |
| `w95_image_original_png(&image, &out, options, &error)` | Encode the original U8, U16, RGB8 or RGBA8 buffer. Signed, floating-point and callback sources can use CSV. |
| `w95_image_viewer_encode(&viewer, format, &out, options, &error)` | Encode the mapped RGBA8 viewport without overlays. Use `w95_plot_encode` on a captured frame to include overlays. Free encoded buffers with `w95_image_buffer_free`. |

### 3D navigation gizmo

The [gizmo guide](docs/gizmo.md) covers face labels, coordinate conventions and optional commands. Initialize one `s_w95_gizmo3` per control with `w95_gizmo3_default()`. Share an `s_w95_view3` camera between views. Attach a gizmo with `scene.gizmo` in a [scientific scene](#interactive-3d-scenes) or `model.scene.gizmo` in a [standalone model viewer](#standalone-model-viewer).

| Call | Contract |
| --- | --- |
| `w95_gizmo3(ctx, label, &camera, &gizmo)` | Submit a standalone control. The returned `e_w95_gizmo3_action` reports a command. The host handles geometry-dependent fit requests. |
| `w95_gizmo3_orient(&camera, &gizmo, direction, time)` | Orient toward the supplied center-to-eye direction. A positive `duration` enables timed rotation. Supply monotonic seconds and keep submitting frames while `animating`. |
| `w95_gizmo3_input(ctx, &camera, &gizmo, &viewport)`, `w95_gizmo3_draw(ctx, &camera, &gizmo)` | For a custom overlay, process the viewport once before camera input. Pass the updated viewport to `w95_view3_input` so captured gestures stay with the gizmo. Draw the gizmo after the scene. |

## MDI windows, menus and popups

Call `w95_workspace(ctx, rect)` each frame before submitting child windows. Reserve space for application menus and status bars when choosing this rectangle. Hit testing starts with the preceding frame’s window geometry. Submit an externally opened modal before interactive siblings on the frame when it first appears so it can take ownership of that input sample. Use a unique full title for each window. A hidden suffix lets two windows share a caption.

Active title bars fade horizontally from `w95_style(ctx)->title` to `title_end`. The classic colors are navy (`#0A246A`) and light blue (`#A6CAF0`). Set `title_end` to zero for a solid active title bar. Inactive title bars use `inactive_title`.

The classic desktop color is Marine Blue (`#365880`). Window shadows are off by default. Set `w95_style(ctx)->window_shadows = true;` before submitting windows to draw a translucent `window_shadow` three logical pixels down and to the right, clipped to the workspace. Clicks pass through the shadow.

By default, the workspace contains each window. Set `w95_style(ctx)->window_overflow = true;` before submitting windows to let ordinary, restored children move or resize across any workspace edge. Configured size limits and the workspace width and height still bound their size. The workspace clips the window frame, contents and shadow. Only the visible part accepts new pointer interactions. A drag already in progress keeps its capture. Modal dialogs, maximized windows, minimized title bars, and the cascade and tile commands use the workspace bounds.

- `w95_begin_window(ctx, title, initial, open, flags)` uses absolute initial bounds and retains subsequent movement, resizing and Z-order. Submit sibling windows individually. Submit contents and call `w95_end_window(ctx)` only after a successful begin. A window fully outside the workspace returns false and retains its placement. A minimized window still draws its title bar. Pass a persistent `bool *open` for a closable window. Close clears the flag.
- `W95_WINDOW_DEFAULT` enables title, border, move, resize, minimize, maximize, close and both scroll axes. Compose the individual `W95_WINDOW_*` flags to customize these behaviors. Add `W95_WINDOW_MODAL` for a dialog that receives exclusive input. `w95_window_raise(ctx, title)` restores a minimized child and raises it. With overflow enabled, raising a window also brings an unreachable title bar back into the workspace.
- `w95_window_limits(ctx, title, min_w, min_h, max_w, max_h)` sets size limits, including before first submission. A zero maximum leaves that axis bounded by the workspace. `w95_window_content_size(ctx, w, h)` enlarges the content extent inferred from the current window’s layout.
- `w95_window_client(ctx)` returns the current window’s viewport rectangle in desktop coordinates, including its content padding and excluding the title, border, and scrollbars. Its size and origin stay fixed as content scrolls. In the window’s client scope, `w95_client_rect(ctx)` gives the padded content canvas. On a scrolling axis, that canvas can exceed the viewport and its origin moves with the scroll offset. If the window crosses a workspace edge, intersect the result with your workspace rectangle to get the visible area. Outside a successful window scope it returns a zero rectangle.
- `w95_window_get_placement(ctx, title, &placement)` reads the restored bounds and minimized/maximized flags. `w95_window_set_placement(ctx, title, placement)` can restore them before the first submission. The caller owns window visibility and stores it separately.
- `w95_task_strip(ctx, label)` lists windows submitted in the current frame. Submit it after the windows in its own desktop layout cell. Selecting a window raises it, restores it if minimized, and brings an unreachable title bar into view. The active window appears pressed. An overflow menu exposes additional windows when the strip is narrow. The function returns true on activation.
- `w95_window_arrange(ctx, arrangement)` cascades, tiles horizontally or vertically, restores all, or maximizes the active window. Set the workspace first. Cascade and tile operate on visible, movable, resizable children and preserve minimized windows. Minimum window sizes still apply. Minimized windows align along the bottom edge automatically. `w95_window_is_active(ctx, title)` identifies the front child.
- `w95_scrollbar(ctx, label, vertical, &offset, content, page)` draws a standalone scrollbar in its layout slot. Offset, content and page use the same units, such as pixels or rows. It returns true when the offset changes.
- `w95_menu_bar(ctx, entries, count)` draws an application or window menu and returns a chosen command ID, or zero. Give each leaf a nonzero `command`. Set `children` and `count` for a submenu. `W95_MENU_DISABLED`, `W95_MENU_CHECKED` and `W95_MENU_SEPARATOR` control individual entries. An ampersand before an ASCII letter assigns its mnemonic. `shortcut` displays a hint such as `"Ctrl+O"`. Bind the corresponding application command in the host. Use Alt, arrow keys, Enter and Escape for menu navigation.
- `w95_popup_open(ctx, id)` opens a custom overlay. From the same parent, submit `w95_popup_begin(ctx, id, anchor, width, height, &actual)` each frame. It chooses a desktop-clamped rectangle above or below the anchor and installs its clip and input routing. Draw the panel and call `w95_popup_client_begin` to lay out controls inside it. Balance every successful begin with `w95_popup_end(ctx)`, even when an item calls `w95_popup_close(ctx)`. Query the current popup with `w95_popup_is_open(ctx, id)`. Escape and outside clicks dismiss it.
- `w95_message_box(ctx, title, message, &open)` submits a modal message with an OK button. Set the flag to open it and call each frame. The function clears the flag and returns true on dismissal.
- `w95_context_menu(ctx, label, target, entries, count)` opens on a right-click inside the visible part of a desktop rectangle. Submit it each frame with the same label. It accepts the same entries, submenus and mnemonics as the menu bar and returns the chosen command, or zero.
- `w95_confirm_box(ctx, title, message, &open)` returns `W95_DIALOG_YES`, `W95_DIALOG_NO` or `W95_DIALOG_CANCEL` once and clears the flag. Other frames return `W95_DIALOG_NONE`. Enter activates the focused choice and defaults to Yes. Escape and the title-bar close button cancel.

### Detachable windows

A presentation surface is a separate drawing and input destination for one MDI window. The full title, including any `##` suffix, identifies the logical window on either surface. Only the visible caption goes to the platform. Keep submitting the same `w95_begin_window` or `w95_begin_window_image` call each frame and balance a successful begin with `w95_end_window`. See [integration, persistence, backends and measured costs](docs/presentations.md).

| Configuration or request | Contract |
| --- | --- |
| `w95_backend_capabilities(ctx)`, `w95_backend_supports_external_windows(ctx)` | Read the capability mask or test `W95_BACKEND_EXTERNAL_WINDOWS`. Other flags describe shared graphics, positioning, monitor information, DPI, browser popups and decorations. A positive result indicates support, with each creation still subject to platform policy. |
| `w95_enable_detaching(ctx, enabled)` | Global switch, initially false. Disabling queues a return for every detached window and cancels outstanding detach requests. |
| `w95_window_set_detachable(ctx, title, enabled)` | Explicit policy overrides the per-frame `W95_WINDOW_DETACHABLE` flag. Can reserve a window slot before first submission. Returns false on invalid arguments or exhausted slots. Disabling also queues a return. |
| `w95_window_is_detachable(ctx, title)` | Checks the backend, global opt-in and window policy. Modal windows are excluded. The query requires a known title. A currently active modal blocks new detach requests. |
| `w95_detach_tooltips(ctx, out, back)` | Borrowed labels for the two caption buttons. Pass `NULL` for the default on either side. |
| `w95_detach_shortcut(ctx, shortcut)` | Optional toggle for the active eligible window. Uses the existing accelerator rules. A zero-initialized `s_w95_shortcut` disables it. |
| `w95_detach_on_drop(ctx, enabled)` | Opt into detaching after a title drag ends outside the main client. Enabling requires desktop positioning and a point conversion callback. Returns false if unavailable. |
| `w95_window_detach(ctx, title)`, `w95_window_attach(ctx, title)` | True accepts the requested state for a known window, including a no-op. Detach requires eligibility. The last request wins. The backend runs at a later frame boundary after at least one submission. Use the event callback to observe the outcome. |
| `w95_window_attach_all(ctx)`, `w95_window_recover(ctx, title)` | Return all views or bring an individual view back into reach. Recovery asks the platform for a visible location where possible. `w95_window_raise` and the task strip also activate detached views. Cascade and tile leave them alone. |
| `w95_window_is_detached(ctx, title)`, `w95_window_presentation(ctx, title)` | Query the current state or borrow a `const s_w95_presentation *` for a live child. Attached and unknown titles return false and `NULL`. Re-query after each frame boundary. |
| `w95_window_set_external_position(ctx, title, x, y)`, `w95_window_set_external_size(ctx, title, w, h)` | Queue normal bounds in native window units. Sizes must be positive. Position accepts negative coordinates and requires `W95_BACKEND_POSITION`. False indicates invalid or unsupported input or no slot. The OS may constrain the final bounds. |
| `w95_window_set_external_close(ctx, title, behavior, callback, user)` | Installs a close policy. Returns false on invalid policy, title or slot failure. A non-null `w95_external_close_fn(user, id)` decides each request in place of the fixed policy. |
| `w95_presentation_callback(ctx, callback, user)` | Registers one notification function `(user, id, event)` for the context. Pass `NULL` to remove it. Callbacks run during frame processing. Keep user storage alive, record decisions there and avoid reentering frame management. |

The default close decision is `W95_EXTERNAL_REATTACH`. `W95_EXTERNAL_CLOSE` clears the current submission’s `bool *open` when close is enabled. A nonclosable view returns to the workspace. `W95_EXTERNAL_CANCEL` keeps a native window open. Use this decision while prompting about unsaved edits. A browser popup that the user has already closed cannot be kept open. Its logical view falls back to the main workspace if the popup is lost.

Events are `W95_WINDOW_DETACHED`, `W95_WINDOW_ATTACHED`, `W95_WINDOW_DETACH_FAILED`, `W95_WINDOW_EXTERNAL_CLOSED` and `W95_WINDOW_EXTERNAL_LOST`. Failed creation leaves the MDI view in place. Loss returns the view. Hiding or omitting a detached window retires its surface at frame end. No open-flag pointer is retained. The next application frame must run to process queued requests. Event-driven hosts should honor `w95_layout_pending(ctx)`.

| Storage and rendering | Contract |
| --- | --- |
| `w95_window_save(ctx, title, &snapshot)`, `w95_window_restore(ctx, title, &snapshot)` | Read and restore an application-owned `s_w95_window_workspace`. The ID must match. These calls return false for missing placement on save or invalid input on restore. A successful restore accepts the layout even if external presentation later fails. |
| `w95_window_export(ctx, title, record, capacity)`, `w95_window_import(ctx, title, record, bytes)` | Write one versioned `W95_WINDOW_RECORD_SIZE` byte record or import exactly that many bytes. False indicates invalid data, mismatched ID, insufficient storage or a failed save/restore. Store open flags, dock layout, splitter positions and application data separately. |
| `w95_window_draw_data(ctx, title)` | Borrow a detached view's local draw list after `w95_end_frame` until the next frame or backend removal. Returns a zero list for a missing, attached or skipped view. Use `w95_draw_data(ctx)` for the main surface. |
| `w95_set_presentation_backend(ctx, &backend)` | Copies the backend descriptor between frames. Requires create, poll, present, destroy and external-window support. Replacing or removing it with `NULL` destroys its children. The host owns the backend user pointer. |
| `w95_presentations_render(ctx)`, `w95_presentations_invalidate(ctx)` | A custom host calls render once after frame end. The combined adapter already does this. Invalidate after updating application texture pixels in place or changing external rendering state that cannot be detected from geometry. |
| `w95_glfw_window(backend, title)` | Desktop combined adapter only. Returns a borrowed child `GLFWwindow *` or `NULL`. The adapter owns the window, callbacks, GL resources and swaps. |
| `w95_glfw_capture_window(backend, title, &bitmap, options, &error)` | With images enabled, capture the whole hosting framebuffer after rendering and before the main swap. Attached views use the main framebuffer. Crop with the surface-local rectangle and pixel scale. Free the result with `w95_bitmap_free`. |

## Controls

Controls consume a slot in the active layout when submitted. Give ID-only controls a nonempty key, for example `"##name"` for a text field beside a separate label. Push buttons report activation. Value controls report a change to the caller’s value.

| Control | Usage |
| --- | --- |
| `w95_label`, `w95_label_ex` | Display literal UTF-8 text, including line breaks. The extended form takes `W95_LEFT`, `W95_CENTER` or `W95_RIGHT`, foreground and background colors, and a word-wrap flag. Use background zero for a transparent label. |
| `w95_value_label(ctx, text, align, foreground, max_scale)` | Draw the first line of a UTF-8 string in bold using the active font. The label reserves `w95_font_line(ctx) * max_scale` pixels in normal flow. Use a fixed size policy for a readout with constant dimensions. The font scales down in whole-pixel steps to fit both dimensions, preserves the chosen alignment and clips overflow at 1×. The scale range is 1–16 and the background is transparent. The Appearance tab in Display Properties shows the control beside the contrast meter. |
| `w95_image_label`, `w95_image_button` | Supply an `s_w95_image` with a texture handle, logical image width and height, and normalized UV bounds. Set `u1 = v1 = 1` for the full image. The label fits its image proportionally and accepts optional adjacent text, alignment and background. The button draws a caption after the image. Use a hidden label such as `"##save"` for an image alone. |
| `w95_content_button(ctx, label, content, kind)`, `w95_content_toggle(ctx, label, content, &value)` | Create `content` with `w95_content(image)`. Set `position`, `scale`, `spacing`, padding, alignment, colors and `overflow` as needed. [Policies and examples](docs/icons.md#sizing-and-clipping) |
| `w95_measure_content`, `w95_draw_content`, `w95_content_label` | Measure, paint or submit a combined caption. The same planner supports [checks, radios, tabs, table headers, groups, feedback and custom overlays](docs/icons.md#widget-coverage). |
| `w95_button`, `w95_button_ex`, `w95_toggle` | Draw a push button, choose `W95_BUTTON_NORMAL`, `W95_BUTTON_DEFAULT`, `W95_BUTTON_CANCEL` or `W95_BUTTON_TEXT` for its appearance and activation, or bind a latched button to a `bool`. |
| `w95_checkbox`, `w95_check3`, `w95_radio` | Bind a two-state check to `bool`, a three-state check to `int` (0 clear, 1 checked, 2 mixed), or a radio choice to a shared integer and a distinct choice value. |
| `w95_edit(ctx, label, buffer, capacity, multiline)` | Supply a writable, NUL-terminated UTF-8 buffer. Capacity includes the terminator. Supports selection, insertion, deletion, Home/End, Shift+arrows and Ctrl+A/C/X/V. Multiline fields support Enter, vertical navigation and scrolling. |
| `w95_password(ctx, label, buffer, capacity)` | Single-line UTF-8 input that renders one asterisk per code point. Supports paste, selection, replacement and deletion. Clipboard copy and cut are disabled. The caller owns the secret buffer and its lifetime. |
| `w95_input_int`, `w95_input_float` | Bind numeric input to an `int *` or `float *`. The editor keeps its text draft and updates the value on a complete, in-range parse. |
| `w95_stepper_int`, `w95_stepper_float` | Pass the context, label, value pointer, inclusive minimum and maximum, and a positive step. Type a number, click an arrow, or press Up/Down in the field. Arrow steps stop at the bounds. Floating-point bounds and step must be finite. |
| `w95_time_field`, `w95_duration_field` | Bind an integer number of seconds. Enter `HH:MM` or `HH:MM:SS`, or use the arrows to step the component at the caret. Hiding seconds preserves their value. The time field uses a 24-hour clock. The duration field takes inclusive limits in seconds and supports negative values and durations longer than a day. |
| `w95_property_inspector` | Supply property rows and a callback that draws each visible value editor. Give a category row an `expanded` pointer and mark edited values with `modified` to expose their reset action. Keep the name-column width in a caller-owned integer so the divider can be resized. |
| `w95_color_picker(ctx, label, &color, edit_alpha)` | Opens a palette with preset swatches and numeric RGB channels. Set `edit_alpha` to expose the alpha channel. Choosing a preset preserves alpha. Edits update the caller’s packed RGBA color immediately. |
| `w95_listbox`, `w95_combo` | Supply an array of string pointers, count and zero-based selection index. Use `-1` for an empty selection. Arrow, Page Up/Down and Home/End keys move the selection. In an open combo, Enter commits the candidate and Escape dismisses it. |
| `w95_reorder_list` | Bind a selected index and pass an `s_w95_list_move` to receive the original and destination indices. Drag a row or press Ctrl+Up/Down to move it. Apply the reported move to the application's item array before the next submission. |
| `w95_log_view` | Provide an entry callback returning severity and text for a source index. Set the severity mask (`W95_LOG_ALL` shows every level), search string and follow flag in `s_w95_log_filter`. Searches use the [shared UTF-8 matcher](docs/fonts.md#format-and-layout-boundaries). Appending records updates the filter incrementally. Increment `revision` after editing or replacing existing records. Selection refers to the source index, and Ctrl+C copies the selected message through the platform clipboard callback. |
| `w95_listbox_multi(ctx, label, items, count, selection)` | Supply a writable `uint8_t` array of at least `((size_t)count + 7) / 8` bytes. Item `i` uses bit `1u << (i % 8)` of byte `i / 8`. Zero the bytes for an empty selection. Ctrl-click toggles an item, Shift selects a range, and Ctrl+Shift adds the range. Ctrl+A selects all. Ctrl+arrows move the focus within the list and Ctrl+Space toggles the focused item. Returns true when the bits change. |
| `w95_tree(ctx, label, nodes, count, &selected)` | Supply writable `s_w95_tree_node` entries in preorder with a label, depth and expansion flag. Roots have depth zero. Use `-1` for no selection. Click a disclosure box or use Left/Right to collapse and expand. The selected index refers to the original node array, including when a branch is collapsed. Returns true when selection or expansion changes. |
| `w95_splitter(ctx, label, vertical, &first_size, min_first, min_second, &first, &second)` | Splits its layout slot into left/right panes for a vertical divider or top/bottom panes otherwise. Submit children with the returned pane handles. Drag or use arrows to resize, hold Shift for larger steps, or use Home/End to reach either limit. The first minimum has priority when the space is too small for both. |
| `w95_status_light` | Draw a labeled indicator, for example `w95_status_light(ctx, "Recording", W95_LIGHT_RED, recording);`. Choose `W95_LIGHT_RED`, `W95_LIGHT_ORANGE`, `W95_LIGHT_YELLOW`, `W95_LIGHT_GREEN`, `W95_LIGHT_BLUE`, `W95_LIGHT_INDIGO`, or `W95_LIGHT_VIOLET`. The unlit lens is gray. An empty label draws the lamp alone. |
| `w95_slider`, `w95_progress` | A horizontal slider edits a float between its minimum and maximum. A progress bar displays a fraction from 0 through 1. |
| `w95_separator`, `w95_status`, `w95_tooltip` | Place a recessed divider or status text in normal flow. Call the tooltip immediately after the interactive control it describes. It appears after a short hover delay. |
| `w95_group_begin`, `w95_group_end` | Supply a title. An empty title creates a plain recessed group. Place its children in the scoped layout after a successful begin. |
| `w95_tabs_begin`, `w95_tabs_end` | Supply a stable label, array of `s_w95_tab`, count and selected-index pointer. A tab width of zero measures its caption. Set its `open` member to a persistent Boolean pointer for a close button. A successful begin opens the chosen page. Branch on the selection to submit its contents, then end. Overflow arrows expose additional tabs. |
| `w95_scroll_panel_begin`, `w95_scroll_panel_end` | Pass a persistent `s_w95_scroll` initialized to zero and the desired content extents. Use zero extents to derive scrollbar ranges from the measured layout minimum. Submit children and call end when begin returns true. Children get the wheel first. At a panel edge, unconsumed wheel input can scroll the enclosing panel. |
| `w95_icon_view` | Supply tile width and height, an item count, and a callback that returns an `s_w95_icon` for a visible index. Set the current index to `-1` for an empty selection. An optional packed selection buffer uses the same layout as `w95_listbox_multi`. The return value reports selection or cursor changes. The optional activation index receives a double-click or Enter target, or `-1`. |
| `w95_edit_combo` | Supply a writable text buffer and capacity, suggestions, a selected index, and a flag allowing custom text. Typing filters names by substring, using simple case folding. Use `w95_edit_combo_ex` with `W95_MATCH_PREFIX` to select prefix matching. In free-entry mode the buffer updates as you type. In restricted mode the buffer and index retain the committed choice until you accept a suggestion. Down opens the list, Enter accepts, and Escape dismisses it. A custom value has index `-1`. |
| `w95_split_button` | Supply a default command and a menu of alternatives. The main button returns the default command. Its arrow opens the menu. A return value of zero means no command. |
| `w95_toolbar` | Pass an array of `s_w95_tool` values. Each tool carries a menu action and can have an image, tooltip, or split menu. Use menu flags for checked, disabled, or separator entries. Tools that exceed the available width move into an overflow menu. The return value is the selected command, or zero. |
| `w95_breadcrumb_bar` | Pass `s_w95_breadcrumb` entries from the root to the current directory. Each contains a caption and directory ID, with optional sibling names and IDs. A selection returns the destination ID. The bar returns `-1` when idle and puts hidden ancestors in a menu when space is tight. |
| `w95_range_slider` | Pass two writable floats and finite minimum and maximum bounds. Each thumb is a Tab stop. Drag a thumb or use the arrow keys to adjust its value. Home and End move to the nearest allowed endpoint in that direction. |
| `w95_level_meter` | Supply level, warning and critical thresholds as fractions from zero to one. Pass a pointer to a peak fraction to display its marker, or `NULL` to omit it. The orientation flag draws the meter vertically when true. |
| `w95_date_picker` | Bind an `s_w95_date` containing year, month and day. Optional minimum and maximum dates limit the selectable range. Supply a formatted caption or pass `NULL` for YYYY-MM-DD. In the calendar, arrow keys move by day or week. Page Up/Down changes the month, Ctrl+Page Up/Down changes the year, and Enter selects the highlighted date. |

### Open and Save dialogs

Submit `w95_file_dialog` as a modal window each frame while its open flag is set. Pass `W95_FILE_OPEN` or `W95_FILE_SAVE`, a writable directory ID and a null-terminated filename buffer with its capacity. These are working values while the dialog is open. Act on them when the function returns `W95_DIALOG_YES`. Cancel, Escape and the title-bar close button return `W95_DIALOG_CANCEL`. The dialog clears the open flag on either result.

The provider callback takes a directory ID and fills an `s_w95_file_listing` with the location label, parent ID, count and array of unique nonempty entry names. The optional parallel `directories` array maps each folder to a nonnegative ID and each file to a negative value. Leave that array null for a directory containing only files. Set `parent` to `-1` at the root. Icon view and Details use the stock folder and document icons. Set `folder_image` or `file_image` to override either image. Supply `breadcrumbs` and `breadcrumb_count` for a navigable location bar. Keep the listing data valid until the next provider call and return false for an unreadable directory.

Users can browse icons or details, enter folders, go up, or type a filename. Open accepts an existing file. Save accepts a new name and asks for confirmation before returning an existing file. Name matching is case-sensitive and names are single components. The host performs the actual read or write. The Widget Gallery's **Open and save files** page demonstrates the full flow with in-memory documents.

The supplementary palette provides packed RGBA constants for `s_w95_color` values, including `W95_COLOR_GREEN`, `W95_COLOR_BLUE`, `W95_COLOR_RED`, `W95_COLOR_ORANGE`, `W95_COLOR_YELLOW`, `W95_COLOR_INDIGO` and `W95_COLOR_VIOLET`. The built-in status lights and level meter use these colors. The system colors in `s_w95_style` can still be themed independently.

### Tables

Use `w95_sheet_view` for editable worksheets with typed values, ranges and clipboard operations. For an application-owned list, `w95_table` accepts a callback that supplies each visible cell. [Spreadsheet API and examples for both views](docs/spreadsheet.md)

`w95_table(ctx, label, columns, column_count, row_count, row_height, flags, state, cell, user)` calls `cell(ctx, row, column, user)` for visible data cells using zero-based indices. Each cell has a clipped layout and its own ID scope, so a callback can submit ordinary labels, images, editors or buttons. Render from the application’s current row order. The table iterates the visible row range directly.

- Keep a writable `s_w95_column` array. `W95_COL_FIXED` interprets `size` as pixels. `W95_COL_AUTO` uses the measured header width and an optional minimum in `size`. `W95_COL_WEIGHT` shares surplus width in proportion to positive weights. Dragging a header edge with `W95_TABLE_RESIZE` sets `override_width` in pixels. Clear that member to restore the sizing policy.
- `W95_TABLE_HEADER` shows column headings. Add `W95_TABLE_FIXED_HEADER` to keep them visible during vertical scrolling. `W95_TABLE_ROW_HEADER` adds row numbers. `W95_TABLE_HLINES`, `W95_TABLE_VLINES` and `W95_TABLE_STRIPED` control the grid and alternating backgrounds. Content that exceeds the viewport gets scrollbars.
- Initialize `s_w95_table_state` with `selected_row`, `selected_column` and `sort_column` set to `-1`. Enable `W95_TABLE_SELECT_ROW` or `W95_TABLE_SELECT_CELL` to update selection. When the table has focus, arrows, Home/End and Page Up/Down navigate it. A control embedded in a cell can receive focus independently.
- With `W95_TABLE_HEADER | W95_TABLE_SORT`, activating a heading updates `sort_column` and `descending` and makes `w95_table` return true. Sort your data or index array in response. For a read-only table that needs neither sort state nor selection, pass `NULL` for `state`.

## Node Editor

Keep an `s_w95_nodes *` for each diagram. Populate it when data arrives, then submit `w95_node_editor(ctx, label, editor)` each frame in an ordinary layout slot. The retained model stores display data, connections and interaction state. The host owns the meaning and execution of the graph.

### Creating and displaying a graph

```c
/*========================================================================*/

static s_w95_nodes *create_diagram(void){
    s_w95_nodes *editor = w95_nodes_create(NULL);

    if(!editor){
        return NULL;
    }

    s_w95_node source = {.id = 1, .title = "Meter", .body = "Range    0 to 10 V"};
    s_w95_node target = {.id = 2, .title = "Recorder", .body = "Rate    48 kHz"};
    s_w95_port output = {.id = 11, .node = 1, .label = "Signal", .type = 1, .output = true, .multiple = true};
    s_w95_port input = {.id = 21, .node = 2, .label = "Input", .type = 1};
    s_w95_link link = {.id = 30, .from = 11, .to = 21, .color = 0x104f93ffu, .arrow = true};

    if(!w95_nodes_set_node(editor, source) || !w95_nodes_set_node(editor, target)
        || !w95_nodes_set_port(editor, output) || !w95_nodes_set_port(editor, input)
        || !w95_nodes_set_link(editor, link) || !w95_nodes_layout(editor, false, 84, 40)){
        w95_nodes_destroy(editor);
        return NULL;
    }

    return editor;
}

/*========================================================================*/

static void show_diagram(s_w95 *ctx, s_w95_nodes *editor){
    w95_layout_grid(ctx, 1);

    if(w95_button(ctx, "Fit selection")){
        w95_nodes_fit(editor, true);
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
    w95_node_editor(ctx, "Readings", editor);
}
```

Check the result of `create_diagram()` before drawing. Use distinct labels for sibling canvases. The slot follows its parent through window, tab and panel resizes. Call `w95_nodes_destroy(editor)` once after the final submission. The [shared example](demos/demo_nodes.h) shows editable and read-only graphs on separate tabs in [Desktop Explorer](demos/demo.c) and in the same frame in the [standalone demo](demos/demo_nodes.c).

### Data, identifiers and lifetime

- Pass `NULL` to `w95_nodes_create` for the standard allocator or provide the usual W95 allocator pair. Keep the allocator's user data alive until destruction. Boolean setters report invalid inputs and allocation failures.
- Assign a stable, nonzero `s_w95_id` within each collection of nodes, ports or links. Use the same ID when updating a description. Create parents before children, ports after their nodes and links after both ports. Updates replace whole descriptors. A node's initial `x` and `y` apply only at insertion.
- The editor copies strings, including optional labels and tooltips. It borrows callback user data and image textures. The host releases those resources after the last use. Keep the editor alive during callbacks. Pointers returned by lookup and state accessors are borrowed. Acquire them again after changes to the corresponding collection.
- `w95_nodes_node`, `w95_nodes_port` and `w95_nodes_link` return read-only descriptors by ID or `NULL`. Iterate the ID collections with `w95_nodes_count` and `w95_nodes_at`, `w95_nodes_port_count` and `w95_nodes_port_at`, or `w95_nodes_link_count` and `w95_nodes_link_at`. An out-of-range index returns zero. Deletion can change iteration order.
- Use `w95_nodes_remove_link`, `w95_nodes_remove_port` and `w95_nodes_remove_node` by ID. Removing a port drops all its connections. Removing a node drops its ports and their connections. Removing a group promotes its children to the group's parent.
- Set `s_w95_node.title`, `subtitle`, newline-separated `body`, `tooltip`, header `color` and `icon`. Use optional `compact_title` on a few important nodes or groups for readable landmarks below 52% zoom. Zero dimensions choose automatic sizing from text and ports. Supply explicit dimensions for fixed sizes. Flags include `W95_NODE_DISABLED`, `W95_NODE_WARNING`, `W95_NODE_ERROR` and `W95_NODE_HIGHLIGHT`.
- A node carrying `W95_NODE_GROUP` encloses its children. Set each child's `group` to the parent ID, or zero for a root. Nested groups are supported. Group ancestry must remain acyclic. Collapsing a group gathers external links onto its header and hides internal links.
- Ports are inputs unless `output` is set. Use `label`, `tooltip`, `color` and `shape` to distinguish `W95_PORT_CIRCLE`, `W95_PORT_SQUARE` and `W95_PORT_DIAMOND`. A port accepts one connection unless `multiple` is true. Nonzero endpoint types must agree. Zero accepts any type. Remove connections before changing the owner, direction or type of an attached port.
- Use `s_w95_link.from` for the output port ID and `to` for the input port ID. Set `kind` to `W95_LINK_BEZIER`, `W95_LINK_STRAIGHT` or `W95_LINK_ORTHOGONAL`. The descriptor also holds `label`, `color`, `thickness`, `arrow`, `dashed` and `flags`.

### Interaction and callbacks

`w95_nodes_mode(editor, mode)` controls user input. The host can always synchronize the model with the programmatic setters or request a new layout.

| Mode | Allowed interaction |
| --- | --- |
| `W95_NODES_READ_ONLY` (default) | Navigate, zoom, select, fold, inspect and request navigation through `W95_NODES_OPEN`. |
| `W95_NODES_LAYOUT_ONLY` | Also move selected nodes and groups. Embedded controls remain disabled. |
| `W95_NODES_EDIT` | Also edit embedded controls, drag between compatible ports and send editing commands to the host. |

Use `w95_nodes_callbacks(editor, action, validate, user)`. Both callbacks are optional. The validator takes the two port IDs and the user pointer. Keep it free of side effects. It can reject a connection after the built-in checks. Both `w95_nodes_compatible` and `w95_nodes_set_link` use the validator.

The action callback receives the editor, an `s_w95_nodes_event` and the user pointer. It may immediately apply model changes using the setters and removers. Use `event.position` in graph coordinates to place new nodes. For `W95_NODES_CONNECT`, create a link with a fresh ID from `event.from` to `event.to`. The host supplies data and command history, so it may decline any command. Treat `W95_NODES_OPEN` as a request to inspect or navigate even in a locked canvas.

| Gesture | Operation |
| --- | --- |
| Click, Ctrl-click, Shift-drag | Select, toggle membership, select a rectangle |
| Drag empty canvas, wheel | Pan, zoom around the pointer |
| Home, F | Fit all, fit selection |
| Arrows, Page Up / Page Down | Pan, zoom about the canvas center |
| Enter, Space | Request Open or toggle folding on the first selected, visible, enabled node |
| Shift+F10, Escape | Open the context menu, dismiss a menu or clear the selection |
| Drag title, click fold button | Move selected nodes if permitted, toggle collapsed content |
| Right-click, double-click | Open a context menu, request navigation |
| Insert, Delete | Request addition or deletion |
| Ctrl+C, X, V, D | Request copy, cut, paste or duplication |
| Ctrl+Z, Y | Request undo or redo |

For embedded controls supply `content_height`, `content` and `user` on a node. W95 submits the content callback inside a scoped, clipped client at normal or larger zoom. Place ordinary W95 controls there. Use the supplied `editable` flag before writing host values, including changes made outside W95 widgets. A callback can draw or edit its data but must defer changes to the editor's collections until traversal ends. For compact zoom levels and exported diagrams, include important values as body text.

### Presentation, layout and traversal

- `w95_nodes_state(editor, id)` returns per-node state. Set `x` and `y` to move a node in graph units. Read measured `w` and `h` after layout or drawing. Use `selected`, `collapsed` and `hidden` for selection, folding and application-defined filtering. `w95_nodes_collapse` changes the folded state of all nodes. Check link selection with `w95_nodes_link_selected` and clear all selections with `w95_nodes_clear_selection`.
- `w95_nodes_view(editor)` returns the instance's presentation settings. New editors start at 100% zoom with zero pan. Change `background`, `minor_color`, `major_color`, grid spacing `grid`, major interval `major`, `snap`, `minimap`, `labels` and `overview`. Supply finite pan offsets and a positive `zoom` between `min_zoom` and `max_zoom`. Zero canvas and grid colors follow the context theme.
- Port and link `color` values remain fixed. A nonzero `dark_color` overrides the corresponding color when the active style has `dark_palette` set. Standalone diagram export uses the regular colors.
- `w95_nodes_screen` maps graph points to absolute W95 coordinates. The transformation adds the canvas origin and the pan in logical pixels to the graph coordinates multiplied by zoom. `w95_nodes_graph` inverts this transformation. Both use the last submitted canvas rectangle. `w95_nodes_zoom` takes a positive factor around the center. `w95_nodes_reset` restores zero pan and unit zoom within limits. `w95_nodes_fit(editor, selected)` frames the visible graph or the selection and can be requested before the first frame.
- Request `w95_nodes_layout(editor, vertical, gap_x, gap_y)` explicitly with nonnegative spacing. False places ranks left to right and true places them top to bottom. Nested groups and disconnected components are laid out separately. The ranking pass breaks cycles for placement only and uses neighboring ranks to reduce crossings. `w95_nodes_align(editor, vertical)` aligns the selected nodes' left edges when true and top edges otherwise.
- `w95_nodes_search(editor, query)` sets `matched` from the title, subtitle, body or tooltip and returns the count. Pass an empty query to clear matches. `w95_nodes_next_match(editor, backward)` skips hidden results, expands group ancestors, selects the match and fits it. It returns zero if no match is available. Repeat the search after updating the text.
- `w95_nodes_trace` starts with selected nodes and descendants of selected groups. Choose `W95_NODES_INPUTS` or `W95_NODES_OUTPUTS` for direct neighbors, `W95_NODES_UPSTREAM` or `W95_NODES_DOWNSTREAM` for transitive traversal, or `W95_NODES_CHAIN` for both directions. Inspect `traced` on each node. A chain follows both directions independently so a shared input's other consumers stay outside the selected path. Reapply tracing after writing selection state directly. `W95_NODES_NONE` clears the highlights.

### File export

Call `w95_nodes_export(editor, path, format, scope, caption)` with a writable file path. Check its boolean return value. The optional caption can be `NULL`. `W95_NODES_ALL` covers the entire visible graph, including off-screen nodes. `W95_NODES_VIEWPORT` uses the last submitted canvas, and `W95_NODES_SELECTED` includes the selected nodes and descendants of selected groups.

| Format | Contents |
| --- | --- |
| `W95_NODES_JSON` | Nodes, port descriptions and connections. IDs are decimal strings to preserve all 64 bits. |
| `W95_NODES_DOT` | Graphviz directed graph with labels, groups and connections. |
| `W95_NODES_SVG` | Vector diagram with text, groups, ports and paths. |
| `W95_NODES_PNG` | CPU-rendered diagram using the W95 font and PNG encoder. Large images scale to stay within the raster budget. |

Data exports retain folded children. Graphics use the visible presentation and omit live widgets and external texture handles. PNG export requires image, file and PNG encoding support. Use `w95_glfw_capture` for a literal screenshot including embedded controls and toolbars.

## Plotting

Start a plot with `w95_plot_begin(ctx, label, flags)`. It consumes one layout slot and returns false if clipped away. Submit axes and items, then call `w95_plot_end` once for each successful begin. A plot can share a row, table cell, group, tab, or scrolling MDI client with ordinary widgets. In a scrollable table pass `W95_TABLE_CHILD_WHEEL` to give the cell widget first use of the wheel. Unconsumed wheel input scrolls the table for the following frame. A series label identifies the item and supplies its legend text. Set the optional `s_w95_series.key` to keep identity stable when the display name changes. Use labels such as `"Pressure##inlet"` and `"Pressure##outlet"` or push an application ID to distinguish equal display names. Supply stable identifiers across frames.

### Sources and lifetimes

`w95_xy(x, y, n)` borrows double arrays. Pass NULL for X to use indices. Set `x_start` and `x_step` to change origin and spacing (zero step selects 1). For other layouts construct `s_w95_values` directly. The following views read two fields from a wrapped array without an intermediate copy.

```c
typedef struct{
    double seconds;
    float volts;
} s_reading;

/*========================================================================*/

static s_w95_xy reading_view(const s_reading *ring, size_t count, size_t capacity, size_t oldest){
    if(!count){
        return (s_w95_xy){0};
    }

    return (s_w95_xy){
        .x = {.data = &ring[0].seconds, .count = count, .stride = sizeof(*ring), .offset = oldest, .capacity = capacity, .type = W95_F64},
        .y = {.data = &ring[0].volts, .count = count, .stride = sizeof(*ring), .offset = oldest, .capacity = capacity, .type = W95_F32}
    };
}
```

- Supported element types are `W95_F32`, `W95_F64`, and signed or unsigned 8-, 16-, 32-, and 64-bit integers. Stride is measured in **bytes** and defaults to the element size. Offset is measured in **elements** and wraps modulo `capacity`, which defaults to `count`. Set `count` to the number of active elements and `capacity` to the number of physical slots when only part of a ring is populated.
- For a computed source, set `get` to a `w95_value_fn` and put its user pointer in `data`. The getter receives the wrapped physical index. Getters can be visited several times in a frame. Keep them deterministic during submission. `w95_value_at` and `w95_xy_at` expose the same reading rules.
- Keep borrowed data, tick strings, application pointers, group descriptors, plot title and texture resources valid through `w95_plot_end`. The engine copies a registered item’s series label, identity key and payload bytes. It borrows any pointers contained in that payload. The renderer must also retain textures until it consumes the draw buffer. Update streaming data between frames or synchronize a producer with the render thread.
- Samples transform in double precision. Integers above 2⁵³ can lose unit precision on conversion. When plotting nanosecond differences near a large epoch, subtract the origin in integer arithmetic first and use a formatter to restore the date. Nonfinite values break connected paths by default. Set `W95_DATA_SKIP_NAN` to deliberately bridge NaNs. Logarithmic axes admit only positive values.

### Configuring axes and items

`w95_plot_axis(ctx, vertical, index, axis)` configures X or Y axis 0, 1 or 2. Axes 0/0 are enabled by default. A series selects its pair with `.x_axis` and `.y_axis`. Use `w95_plot_axes` to select a pair for drag tools, tags, or coordinate queries.

| Axis setting | Effect |
| --- | --- |
| `scale` | Linear, base-10 logarithmic, symmetric log, UTC Unix time in seconds, category index, or custom. Supply mutually inverse, increasing `forward` and `inverse` callbacks for a custom scale. Use the inversion flag to reverse its direction. |
| `range`, `flags` | Auto-fit follows finite, visible-series data until navigation freezes the viewport. `W95_AXIS_MANUAL` supplies an initial or changed range. Add `W95_AXIS_LOCK` to prevent interactive movement. `W95_AXIS_LOCK_MIN` and `W95_AXIS_LOCK_MAX` fix individual ends. `W95_AXIS_RANGE_FIT` restricts point-based fitting to the visible span of the perpendicular axis when that axis has fixed limits. Equal endpoints are expanded where representable. |
| `limits`, `min_span`, `max_span` | Bound the viewport extent and zoom. Zero-initialized constraints leave the range unconstrained. |
| `ticks`, `tick_labels`, `tick_count` | Use explicit positions, custom names, or a set of labels indexed from zero. `w95_plot_ticks(axis, range, target, out, capacity)` returns the number of positions written to a caller-owned double array. Both 2D and 3D axes use this generator. |
| [Numeric labels](docs/ticks.md) | `w95_plot_tick_label(&axis, range, value, out, capacity)` formats one data value in a caller-owned byte buffer. Returns false on invalid arguments, invalid scale input or built-in truncation. Use `W95_AXIS_DECIMAL` for fixed decimal places (including zero), `W95_AXIS_SCIENTIFIC` or `W95_AXIS_ENGINEERING` for exponent formats, or provide `format` for units. |
| `precision`, `format`, `user` | Configure numeric digits or select `W95_AXIS_SCIENTIFIC` or `W95_AXIS_ENGINEERING` for exponential notation. Engineering exponents are multiples of three. A custom formatter that writes to the supplied buffer takes precedence. |
| Axis presentation | Use `W95_AXIS_OPPOSITE` for top/right placement, `W95_AXIS_INVERT` to reverse, or independently hide grid, ticks, and labels. `W95_PLOT_EQUAL` preserves equal primary-axis scale in transformed coordinates. |
| `link` | Pass the same writable `s_w95_range` to share a viewport. An already valid linked range supplies the initial limits. Changes reach plots drawn earlier in submission order on their next frame. |

An `s_w95_series` controls the legend name/ID, stroke and fill color, opacity, line pattern, thickness, marker and size, axes, drawing order and flags. Zero-initialization selects defaults. Colors use the library’s packed RGBA format. Supply a fill with a zero alpha channel and nonzero RGB for a transparent fill. Lower `order` values draw first and equal values retain submission order. `W95_SERIES_HIDDEN` sets initial visibility. After submitting an item, use `w95_plot_set_visible` or `w95_plot_is_visible` with its key (the full label by default) to write or read the retained state. `W95_SERIES_NO_FIT` and `W95_SERIES_NO_LEGEND` independently exclude an item from fitting or legend display.

### Scalar colors, markers and legends

The [colormap and legend guide](docs/colormaps.md) shows a custom logarithmic ramp, a heatmap with a shared adjustable scale and an outside legend. The scalar map is separate from the categorical series palette.

| Call | Contract |
| --- | --- |
| `w95_colormap(kind)` | Returns a descriptor borrowing static stops for one of 16 built-ins, from `W95_MAP_CATEGORICAL` through `W95_MAP_QUALITATIVE`. Iterate up to `W95_MAP_COUNT`, exclusive. Unknown values fall back to categorical. |
| `w95_color_value(&scale, value)` | Maps one measurement through an `s_w95_color_scale` to packed RGBA. Defaults to linear interpolation and clamping. Use `logarithmic`, `reversed`, `invalid`, `under`, `over` and `discard_outside` to customize it. A null scale returns zero. |
| `w95_color_range(&scale, values)` | Scans a borrowed numeric view and fits the range to finite samples, excluding nonpositive log values. Returns false without changing the range if the scale is missing or no sample qualifies. |
| `w95_colorbar(ctx, label, &scale, units)` | Places a live scale in one slot. Hover for values, use the wheel to zoom or activate to reverse. Returns true on a user change. Keep the mutable scale between frames. The optional units string is borrowed for this call. |
| `w95_color_scale(ctx, label, minimum, maximum)` | Draws a read-only scale using the current plot colormap. When the bounds are equal, both this scale and `w95_colorbar` fill the strip with the midpoint color. |
| `w95_plot_legend_hovered(ctx, key)` | Tests the borrowed series key during drawing or after plot end until the next successful plot begin. Unknown or null keys return false. |

Set `s_w95_series.scale` to share a scale between supported scalar plots. A supplied scale takes precedence over positional ranges. Keep it and its stops valid through plot end. A null pointer keeps the item’s usual color mapping. For custom maps, `s_w95_colormap.discrete` selects equal-width color bins.

Set `marker` to `W95_MARKER_AUTO` to cycle symbols by series, or select a specific shape such as `W95_MARKER_ASTERISK`, `W95_MARKER_VERTICAL` or `W95_MARKER_HORIZONTAL`. Zero `marker_fill` inherits the normal ink. Nonzero `marker_outline` adds a one-pixel border or colors an open symbol’s stroke.

Local legends default to a vertical list at the upper right. Set `legend_position` to a corner or edge midpoint. Combine `W95_LEGEND_HORIZONTAL` and `W95_LEGEND_OUTSIDE` in `legend_flags` for a separate row. Nonzero `legend_text`, `legend_background` and `legend_border` override theme colors. Click to toggle, Ctrl-click to isolate, right-click for visibility controls and scroll to reach overflow entries. Use `W95_LEGEND_NO_BUTTONS` or `W95_LEGEND_NO_HIGHLIGHT` to disable those controls or hover emphasis.

### Built-in items

Use `w95_plot_series(ctx, kind, series, xy, options)` for the following items. Extra columns in `options.a` through `.d` are ordinary numeric views.

| Kind | Input and variants |
| --- | --- |
| `W95_LINE`, `W95_SCATTER`, `W95_STAIRS` | XY samples. Lines support markers, separate segments, closed loops and baseline fills. `W95_DATA_MARKER_OVERHANG` lets boundary markers extend into the plot frame. Stairs support pre- and post-step. The `style_at` callback can choose stroke, fill or markers per sample on supported XY paths and glyphs. |
| `W95_SHADED` | Y supplies the first boundary. Use `.a` for a second curve sharing its X coordinates, or set a constant `baseline`. |
| `W95_BARS`, `W95_VOLUME`, `W95_STEMS` | Centers and heights, a configurable baseline, and optional horizontal orientation. Bar width is in data units. |
| `W95_ERRORS`, `W95_REFERENCE` | Error bars use `.a` for a symmetric error or `.a/.b` for negative/positive distances. For reference lines, supply the scalar positions in Y and set `W95_DATA_HORIZONTAL` for horizontal lines. |
| `W95_BUBBLES`, `W95_POLYGON` | Bubble radii come from `.a` in plot units. Submit ordered vertices for polygons and set `W95_DATA_CONCAVE` for a simple concave polygon. |
| `W95_DIGITAL` | X is sample time. Y supplies logic levels in a screen-space lane. Width sets logical pixels per level. A zero baseline stacks visible channels automatically. A positive baseline supplies a bottom offset in logical pixels. |
| `W95_CANDLES`, `W95_BOXES` | Candles use Y for open, `.a/.b/.c` for high/low/close, and an optional `down_color`. Boxes use Y for the median, `.a/.b` for quartiles and `.c/.d` for whiskers. Supply precomputed five-number summaries. |
| `W95_POLAR`, `W95_RADAR` | Polar samples use radians in X and radius in Y. Radar samples use Y for the value on each equally spaced spoke. Use equal axes for circular geometry and `W95_DATA_FILL` for a filled profile. The gallery builds radial grids and spoke labels with a custom series. |

| Other entry points | Inputs and behavior |
| --- | --- |
| `w95_plot_bar_groups` | Supply one style and XY view per group. Choose horizontal or vertical orientation and grouped or stacked placement. Align category indices across groups. Positive and negative stacks accumulate independently. |
| `w95_plot_histogram`, `w95_plot_histogram2d` | Choose explicit bin counts, Sturges, square-root, Rice or Scott rules. Supply a domain or leave it zeroed for the sample extent. The 1D flags select cumulative counts, normalized density and horizontal bars. The 2D result is a density or count heatmap. `w95_hist_bin` includes the upper endpoint in the final bin. |
| `w95_plot_heatmap` | Specify row/column counts, data-space bounds and the color-value range. Automatic colors use the finite values in the first `rows * cols` logical samples, including when zoomed. A fixed color range lets the painter read just the visible cells. Set column-major for a column-major source. `w95_plot_heatmap_ex` optionally labels cells using `s_w95_value_labels`. |
| `w95_plot_pie` | Supply a style per slice, weights, center, outer radius, inner radius and starting angle in radians. A positive inner radius produces a donut. `w95_plot_pie_ex` adds label formatting and flags for fractional values, ignoring hidden slices, hover explosion and slice borders. |
| `w95_plot_control`, `w95_plot_pareto` | Combine measurements with center, control and specification lines, or draw descending bars and a cumulative curve. Style the Pareto series separately and use a secondary percentage axis as needed. |
| `w95_plot_image`, `w95_plot_text`, `w95_plot_dummy` | Place a GUI texture with UV bounds, a text anchor or a legend-only entry in a plot. `w95_plot_text_ex` adds pixel offsets and vertical text. |
| `w95_sparkline`, `w95_summarize` | Draw a compact stand-alone line plot, or compute finite count, extrema, arithmetic mean and sample standard deviation from a numeric view. |

### Chart layouts

| Function | Inputs and behavior |
| --- | --- |
| `w95_plot_stackplot` | Supply one series and XY view per layer. All layers share their sample count and X coordinates. `W95_STACK_ZERO` stacks positive and negative samples separately. `W95_STACK_CENTER` centers the envelope. `W95_STACK_WIGGLE` chooses a baseline that minimizes slope changes for a nonnegative streamgraph. Hiding a layer recomputes the visible stack. A missing sample breaks that layer. |
| `w95_plot_events`, `w95_plot_broken_bars` | Events mark scalar positions. For broken bars, X is the interval start and Y is its nonnegative duration. Supply the lane's center and full height in data units. Set `vertical_lane` to exchange the axes. |
| `w95_plot_confidence_ellipse` | Computes the mean and sample covariance of paired finite observations. Supply a probability between zero and one and select an outline or filled ellipse. The radius uses the two-dimensional Gaussian probability contour. At least two finite pairs are required. |
| `w95_plot_polar_bars` | Each X value is a sector's center angle in radians. Each positive Y value gives its radial height above the common inner radius. Angular width is in radians. |
| `w95_plot_nested_donut` | Rings run from the hole outward. Each has its own slice series and weights. Each ring normalizes independently. To align parent and child boundaries, order the outer slices by parent and supply matching group totals. |
| `w95_plot_packed_bubbles` | Each positive finite value is a disk area in squared data units. Supply a series per source value and a nonnegative gap in data units. The layout places larger disks first and preserves their positions when legend entries are hidden. Use equal axes for circular disks, rings and polar bars. |
| `w95_plot_sankey` | Supply nodes and weighted links. The layout places a directed acyclic graph into columns. Ribbon widths use the same flow scale throughout. A node's height accommodates the larger of its incoming and outgoing totals. Node labels and colors are optional. A cycle, invalid index or nonpositive flow rejects the submission. |

### Maps and curvilinear coordinates

`w95_plot_projected(ctx, series, projection, data, scatter)` maps each XY sample before fitting and drawing. Geographic inputs use longitude and latitude in degrees. The built-in spherical projections are equirectangular, Aitoff, Hammer, Mollweide, Lambert azimuthal equal-area and Mercator. Set `central_longitude` to move the map seam. Lambert also takes `central_latitude`. Paths interpolate in longitude and latitude and split at the map seam. Mercator excludes the poles and Lambert excludes its center's antipode.

`W95_PROJ_SKEW_LOG_P` accepts temperature in X and positive pressure in Y. It maps Y to `log(reference_pressure / pressure)` and adds `skew * projected_y` to the temperature. The reference defaults to 1000 in the caller's pressure units. For other coordinate systems, supply `W95_PROJ_CUSTOM` and a forward callback that returns false outside its domain.

Submit `w95_plot_graticule` with source-coordinate ranges, tick spacing and optional labels to draw projected coordinate lines. Each axis supports up to 1,024 lines. Hide the rectangular grid and ticks with ordinary axis flags. `w95_project_point` maps an individual coordinate for annotations. Native pan, zoom and coordinate queries operate in the projected plane. The Projections gallery includes runnable map, sounding and custom grid examples.

### Scalar grids and triangular meshes

`s_w95_field_grid` counts **nodes** in `rows` and `cols`. Each dimension needs at least two nodes. Leave `x` or `y` empty to use zero-based unit spacing on that axis, or supply `cols` x coordinates and `rows` y coordinates for a rectilinear grid. For a curvilinear grid, set `curvilinear = true` and supply both coordinates for every node. Grid nodes and cells use row-major order. Each quadrilateral should be convex with boundary vertices in grid order.

`s_w95_tri_mesh` accepts a vertex XY view, a pointer to packed `uint32_t` index triples and a triangle count. Either winding works. Invalid indices, degenerate faces and faces with nonfinite coordinates or required samples are skipped. The series descriptors are copied. Coordinate, index, level and value arrays must stay available through `w95_plot_end`.

| Function | Inputs and rendering |
| --- | --- |
| `w95_plot_contour` | Grid, one scalar per node, ascending distinct finite levels, and a `filled` flag. Isolines use the series stroke. Adjacent levels bound colored bands. |
| `w95_plot_tricontour` | Indexed mesh, one scalar per vertex, ascending levels and a `filled` flag. Uses linear interpolation inside each triangle. |
| `w95_plot_quadmesh` | Grid, one scalar per **cell**, color range, and optional outlines. A grid with R rows and C columns needs (R − 1) × (C − 1) values. |
| `w95_plot_triplot` | Indexed mesh. Draws triangle edges with the series color, thickness and pattern. |
| `w95_plot_tripcolor` | Indexed mesh, scalar view, `per_vertex`, color range and optional outlines. Each triangle receives its own value or the arithmetic mean of its three vertices. |

Rectangular contours use piecewise-linear interpolation. A quad containing a bilinear saddle splits around its saddle point to preserve the level-dependent connectivity. Filled contours require at least two levels and leave values outside the specified bands empty. On an internal band boundary, a constant-valued face belongs to the higher band. Bands sample the plot colormap in level order. Mesh colors use the supplied scalar range or the finite sample range when the limits are equal or unordered. Constant ranges select the midpoint color. Mesh and band fills honor series opacity.

~~~c
double x[] = {0, 1, 4}, y[] = {2, 5};
double sensor[] = {1, 3, 5, 2, 4, 6}, levels[] = {1, 2, 4, 6};
s_w95_field_grid grid = {.rows = 2, .cols = 3, .x = w95_values(x, 3), .y = w95_values(y, 2)};
w95_plot_contour(ctx, (s_w95_series){.label = "Temperature"}, grid, w95_values(sensor, 6), w95_values(levels, 4), true);
~~~

### Vector fields

| Function | Inputs and rendering |
| --- | --- |
| `w95_plot_quiver` | XY origins, corresponding U and V components, positive data-unit scale. Arrow tips lie at `(x + scale*u, y + scale*v)`. Both ends contribute to fitting. The series marker size controls the arrowhead. |
| `w95_plot_barbs` | XY origins, corresponding eastward and northward wind components in knots, and a staff length in logical pixels up to 512. Staffs point upwind. A half feather denotes 5 knots, a full feather 10, and a pennant 50. Magnitudes round to the nearest 5 knots and saturate at 500. Calm readings use an open circle. |
| `w95_plot_streamlines` | Rectilinear grid, one U and V component per node, XY seeds, positive maximum step length in data units, maximum steps per seed and direction, and a bidirectional flag. Explicit axes must increase strictly. |

Streamlines integrate the normalized bilinearly interpolated velocity with a midpoint step limited by grid boundaries. Each direction takes at most 4,096 steps. Missing vectors, stagnation and domain boundaries terminate a trace. Fitting uses the grid domain. All field plots participate in ordinary series visibility, axis selection, nearest-point picking and plot metrics.

### Interactive 3D scenes

Use [depth-tested scenes](docs/plots3d.md) for individually named objects sharing a depth buffer, interactive camera, independent XYZ axes and picking. The [orthographic spatial item](#spatial-plots) groups layers under one legend entry and emits ordinary draw-list geometry. It remains available with `W95_NO_SCENE3`.

Initialize `s_w95_view3 camera = w95_view3_default();` once. Retain the camera and a zero-initialized `s_w95_scene3` with `scene.view = &camera`. Distinct scenes can share a camera. Give each `s_w95_object3` a non-null `series.label`, an optional stable `series.key`, a layer kind in `data.kind`, a position count in `data.count` and either `data.points` or compatible numeric views in `x`, `y`, `z`. Keep the scene, camera, objects, strings, sources and callback state alive through plot end.

| Call | Contract |
| --- | --- |
| `w95_plot_scene3(ctx, &scene, objects, count)` | Submit once as the first item after a successful plot begin. Returns false outside submission, after another item, on invalid descriptors or on registration failure. Always end a successfully opened plot. Rendering and input run at plot end. Read `scene.area`, `hovered`, `selected` and `cache_hit` afterward. |
| `w95_plot_id(ctx)` | Returns the current plot ID between a successful begin and end. Returns zero otherwise. Querying the ID does not consume another occurrence of the label. |
| `w95_scene3_drop_cache(ctx, id)` | Releases that plot or model viewer's retained raster, cache key and managed surface. Call between frames. Returns false for a null context, absent raster cache or during any active plot, including replay callbacks. Leaves the camera, plot state, application-owned textures and other plots alone. |
| `w95_scene3_render(ctx, &scene, objects, count, &raster, background)` | Clears and renders geometry at the supplied raster resolution. Returns false for invalid input or projection. Borrows all arguments during the call. Uses series visibility flags and omits interactive decorations and text. Supply an ID buffer for picking. |
| `w95_scene3_pick(&scene, objects, count, &raster, x, y, &hit)` | Queries a local integer pixel with the same view, object order and data used for rendering. Returns false on invalid input or a miss. A valid `s_w95_hit3` contains zero-based object and element indices, a data-space point and a scalar. Quads and grid cells each have two triangle IDs. |

All [spatial layer kinds](#spatial-plots) are available in scenes. Scenes also accept independent point triples (`W95_3D_TRIANGLES`), ordered groups of four corners (`W95_3D_QUADS`), textured quads with packed RGBA8 pixels, width and height (`W95_3D_IMAGE`) and screen-facing labels anchored at XYZ positions (`W95_3D_TEXT`). Supply a `scalar` view for measurements independent of Z. Mesh options include `normals`, `light`, `faces`, `edges`, `wire` and `cull`. Set `clip_box` for axis limits or supply up to six additional planes, keeping points where `dot(normal, point) + offset >= 0`.

Set `scene.section_color` to outline clipped triangle edges. A nonzero `object.cap` requests filled sections for an individual closed convex mesh or independent boxes. The caller guarantees convexity and closure. Each cap-enabled mesh uses one additional picking ID. A mesh cap reports `hit.element == SIZE_MAX`, the unprojected hit point and a NaN scalar. Box caps keep the original box index. Attach a [navigation gizmo](docs/gizmo.md) through `scene.gizmo` on either a plot or a model viewer.

The optional `w95_select3_fn` callback `select(user, hit)` receives the new selection, including an invalid hit for empty space. The optional `w95_upload3_fn` callback `upload(user, raster)` borrows the read-only raster for one call. Return a host texture valid through draw-list consumption, or zero for context-managed presentation. The host owns a texture returned by this callback. The default path uses the context's surface renderer or falls back to software spans when no renderer is installed. A nonzero `revision` enables per-widget raster reuse. Advance it whenever any borrowed dataset or getter output changes. See [invalidation, texture reuse and cache costs](docs/scene-cache.md).

#### Standalone model viewer

The [model viewer guide](docs/model-viewer.md) covers geometry layouts, shared selection, materials, transforms, clipping and measurement examples. Initialize one persistent `s_w95_view3 camera = w95_view3_default();` and `s_w95_model3 model = {.scene = {.view = &camera, .fit = true}};` per view. Reuse a camera pointer to link navigation. Enable `axes`, `grid`, `legend`, `labels`, `boxes`, `dimensions` or `show_planes` as needed. The default viewport is free of plot decorations.

| Call | Contract |
| --- | --- |
| `w95_model_viewer(ctx, label, &model, objects, count)` | Consumes one layout slot outside a plot. Borrows descriptors and their referenced data through the call. Returns false for an invalid frame, camera or descriptor, an empty or oversized slot, or a failed allocation or presentation. Each ID retains independent color, depth and picking buffers. Set `max_pixels` to override the 8,388,608 logical pixel limit. |
| `w95_model3_fit(&model, objects, count, selected_only)` | Fits eligible source geometry while preserving orientation. A selected fit uses the current ID set. Returns false if no usable fit exists. Set `model.scene.fit` or `model.fit_selected` for one-shot fitting during submission. |
| `w95_transform3(&out, parent, position, rotation, scale)` | Builds a local scale, XYZW quaternion rotation and translation, then applies the optional parent transform. Rejects invalid rotations, zero scale components and nonfinite transforms. Supply `object.transform = &out`. |
| `w95_transform3_point(transform, point)` | Returns a world point. A null transform is identity. |
| `w95_object3_bounds(&object, bounds)` | Computes three world-space `s_w95_range` intervals from source geometry, including generated corners and arrow endpoints. Returns false on invalid or empty geometry. Optionally retain conservative intervals in `object.bounds` for culling and decorations. Update them on geometry or placement changes. |
| `w95_measure3_value(&measurement)` | Returns a world-space distance, a projection onto XY, XZ or YZ, or the angle ABC in radians. A degenerate angle returns NaN. |
| `w95_measure3_draw(ctx, &projection, &measurement)` | Draws a dimension or an angle labeled in degrees, clipped to the projection area. Returns false on invalid or unprojectable input. Supply a borrowed array through `model.measurements` and `measurement_count` for automatic display. |

Use unique positive `object.id` values. Zero falls back to one plus the object index. Read `model.hovered_id`, `model.selected_id` and `model.changed` after submission. A click selects the frontmost covered fragment. Set `object.unselectable` to ignore its clicks while retaining occlusion and hover. Set `object.tooltip` to replace the hover caption. A borrowed `model.selection` enables Ctrl-click multi-selection and synchronization with other controls. The ID set remains authoritative across descriptor reordering. The standalone viewer unprojects bar and voxel faces for inspection.

Select `W95_MODEL_SOLID`, `W95_MODEL_WIRE`, `W95_MODEL_EDGES`, `W95_MODEL_TRANSPARENT`, `W95_MODEL_POINTS`, `W95_MODEL_FLAT`, `W95_MODEL_SMOOTH`, `W95_MODEL_UNLIT`, `W95_MODEL_NORMALS` or `W95_MODEL_DEPTH` with `model.mode`. Transparent mode halves the opacity multiplier for screen-door coverage. Uncovered pixels preserve the farther object's color, depth and ID. This is a stippled approximation without alpha compositing. For quantitative colors supply `object.scalar`, `object.series.scale` and a separate `w95_colorbar` using the same scale.

#### Camera, axes and measurements

[Axes and interaction](https://unix-based-system.github.io/W95/?axes) demonstrates both the camera and [numerical axis settings](docs/camera.md#axes). Recompile callers after updating the header because `s_w95_view3` and `s_w95_scene3` gained fields. Continue to initialize views with `w95_view3_default()`.

- Drag left to orbit, Shift-left to pan, middle-drag or wheel to zoom, double-left-click to reset. Configure the `rotate_button`, `pan_button`, `zoom_button`, corresponding `_mod` and `_sensitivity` fields and `wheel_mod`. [Binding rules and input flags](docs/camera.md#mouse-controls) include per-action locks and an ImPlot3D-style mapping.
- Numerical labels are on by default. Each `axes[i]` uses the ordinary 2D specification. The view adds `tick_density[i]`, transformed `tick_step[i]`, `minor_ticks[i]`, visibility masks, rear planes, grid styles, individual box edges and origin highlighting. Set `scene.hide_axes` for geometry without the box, ticks, grids and orientation buttons.
- Each plot ID retains its axis edges and numeric label offsets across frames. Give independent standalone calls to `w95_view3_axes` distinct `w95_push_id` scopes and balance them with `w95_pop_id`. Scene widgets use the plot ID automatically.

The [camera reference](docs/camera.md) includes a viewport example, projection conventions, axis configuration and indexed solid generation.

| Calls | Use |
| --- | --- |
| `w95_view3_default()`, `w95_view3_fit(&view, points, count)` | Start with an equal-unit isometric orthographic view. Set `perspective` for a perspective lens. Fit scans the borrowed points, respects locked axes and returns false if no usable fit exists. |
| `w95_view3_preset`, `w95_view3_orbit`, `w95_view3_turn`, `w95_view3_reset` | Choose a standard orientation, set azimuth and elevation in radians, interpolate toward a quaternion or restore home orientation, pan and zoom. |
| `w95_scene3_fit(&scene, objects, count)` | Fit eligible object bounds immediately using descriptor visibility. Returns false on invalid descriptors, empty eligible data or an unusable transform. Use `scene.fit = true` for a one-shot fit at plot end using live legend visibility. Neither method changes the rotation. |
| `w95_view3_viewport(ctx, label, &view)`, `w95_view3_input(&view, ctx, viewport)` | Acquire a layout slot and mouse capture for the configured buttons, then apply the result during the same frame. Input returns true on handled gestures. Scene widgets call the shared input path internally. |
| `w95_view3_prepare(&projection, &view, area)`, `w95_view3_axes(ctx, &projection)` | Prepare a transform and draw axis decorations. Use the projection only after success. It borrows the unchanged view, including axis strings and ticks. Prepare again after a resize or camera change. |
| `w95_view3_project`, `w95_view3_unproject` | Convert between XYZ and pixel XY plus depth. Larger depth is closer. Check the boolean result for clipping or invalid input. Keep the depth for the inverse operation. |
| `w95_distance3(a, b, &delta)`, `w95_angle3(u, v)` | Return Euclidean length with optional signed components and the unsigned angle between directions in radians. A zero direction yields NaN. |
| `w95_revolve3` | Query output counts, then fill caller-owned positions, optional normals and triangle indices for spheres, frustums, cones, cylinders or discs. Reserve three indices per triangle. |

### Spatial plots

Call `w95_plot_spatial(ctx, series, camera, layers, count)` inside an ordinary plot. A scene shares the series legend entry, visibility, axes, stroke, marker, fill, and opacity. Put overlapping layers in the same submission so their primitives share the depth sort. Layer descriptors are copied. The XYZ points, triangle indices, vectors, colors, and contour levels must remain valid through `w95_plot_end`.

`s_w95_camera3` looks at `target` with an orthographic, Z-up camera. Azimuth and elevation are in radians. At zero angles, X points right, Z points up, and the camera looks along positive Y. Use `w95_project3(camera, point, &xy, &depth)` to position annotations or inspect depth. The depth output is optional. Larger values are closer. The ordinary plot axes measure the projected plane. `W95_PLOT_EQUAL` preserves its aspect ratio. Adjust the angles to orbit, the target to change the center, or use ordinary plot pan and zoom.

| Layer kind | Required data and interpretation |
| --- | --- |
| `W95_3D_LINE`, `W95_3D_SCATTER` | `points[count]` contains XYZ positions. Nonfinite coordinates break a line or omit a point. Scatter uses the series marker and marker size. |
| `W95_3D_BARS`, `W95_3D_STEMS` | Each point is a tip above or below `baseline` on Z. Columns have footprint `size.x` by `size.y`, centered on XY. A stem draws a tip marker when the series specifies one. |
| `W95_3D_ARROWS` | `points[i]` is the tail and `vectors[i]` its XYZ displacement. The arrowhead is sized in logical pixels and shortens for short projected vectors. |
| `W95_3D_WIREFRAME`, `W95_3D_SURFACE` | Supply at least two rows and columns, and exactly `rows * cols` XYZ points in row-major order. A wireframe connects row and column neighbors. A surface splits each cell along its top-left to bottom-right diagonal. Missing vertices leave holes in incident primitives. |
| `W95_3D_CONTOUR`, `W95_3D_BANDS` | Use the same grid or indexed mesh and supply a strictly increasing array of finite Z levels. Lines interpolate crossings on the triangles. Bands split the triangles at those elevations and color the intervals, including the two unbounded end intervals, using the active colormap. |
| `W95_3D_VOXELS` | Each point is the center of an occupied box. All three components of `size` are positive full side lengths. Supply occupied cells only for a sparse volume. |

For a triangular mesh, provide `indices` and `triangles` in place of grid dimensions. Each consecutive triple of zero-based `uint32_t` indices identifies one face in `points[count]`. Wireframes draw shared edges once. Surfaces, contour lines, and filled bands follow exactly the supplied triangles, including gaps and irregular boundaries. Faces containing an out-of-range index, a repeated index, or a nonfinite vertex are skipped.

Optional `colors[count]` overrides the layer's `color`. Otherwise a nonempty `color_range` maps Z to the plot colormap. Omit both to use series colors. Grid surfaces and contours use the cell's top-left color for explicit per-sample colors. Indexed faces use the first vertex's color and indexed wireframe edges use the lower-indexed endpoint's color. Color-mapped surfaces sample triangle mean height. Filled contour bands use the interval colormap. Boxes show their camera-facing sides with distinct shading. Fitting includes projected geometry, including box footprints, vector endpoints, and stem baselines. Missing coordinates are skipped.

Rendering uses the existing 2D triangle backend. In scenes with 3D bars, the renderer uses the planes of the visible column faces to order overlapping geometry from back to front. For heavily intersecting scenes, each scene has a subdivision work and memory limit. Remaining pieces use approximate depth order when the limit is reached. In other scenes it sorts primitives by mean camera depth, preserving input order for ties. Intersecting surfaces can require subdivision for exact occlusion. Separate series keep the plot's ordinary series order. The metrics count source points or indexed faces visited during drawing and primitives that emitted visible geometry.

#### Per-pixel depth and picking

For intersecting meshes, `s_w95_raster3` is an alternative drawing target with a depth test at each pixel. This API also works without a GUI context or image codecs. The caller supplies tightly packed row-major arrays of `width * height` elements. Each color element occupies four RGBA bytes, each depth one double, and each optional picking ID one `uint32_t`. Ensure the dimensions fit all buffers. No pointers are retained after a call.

1. Initialize the arrays with `w95_raster3_clear(&raster, background)`. This sets the background RGBA, depth to negative infinity and IDs to zero. A missing required array or invalid dimensions return false.
2. Use `w95_project3` for the camera transform. Map its XY output to local top-down pixels and keep the returned depth as Z. Submit `w95_raster3_triangle` and `w95_raster3_line` with these screen-space points, a color and an object ID. Faces accept either winding and sample at pixel centers. Single-pixel lines sample along their major axis. Both are clipped to the buffer and interpolate depth linearly. Nonfinite coordinates and zero-area triangles are skipped. The nearest fragment wins, with later submissions winning exact depth ties.
3. Use `w95_raster3_pick(&raster, x, y)` with local integer pixel coordinates. It returns zero outside the target or when the ID array is omitted. Reserve ID zero for the background and unselectable shapes. Partial alpha uses 16-level screen-door coverage phased by ID. Covered pixels become opaque and gaps preserve underlying color, depth and picking. This makes coverage independent of draw order for distinct depths. It does not simulate optical blending.
4. Display using `w95_viewport` and `w95_picture` with a texture uploaded from `raster.rgba`. See [custom views](docs/layout.md#custom-views) for input routing and texture lifetime.

For example, the following fills a depth-tested target with crossing faces. The sloping surface is visible on the right, the flat surface on the left.

```c
uint8_t rgba[64 * 64 * 4];
double depth[64 * 64];
uint32_t ids[64 * 64];
s_w95_raster3 buffer = {64, 64, rgba, depth, ids};

if(w95_raster3_clear(&buffer, W95_RGBA(0, 0, 0, 255))){
    w95_raster3_triangle(&buffer, (s_w95_point3){0, 0, -1}, (s_w95_point3){64, 0, 1}, (s_w95_point3){32, 64, 0}, W95_COLOR_RED, 1u);
    w95_raster3_triangle(&buffer, (s_w95_point3){0, 0, 0}, (s_w95_point3){64, 0, 0}, (s_w95_point3){32, 64, 0}, W95_COLOR_BLUE, 2u);
    uint32_t picked = w95_raster3_pick(&buffer, 40, 12);
    assert(picked == 1u);
}
```

### Plot and geometry export

| Call | Contract |
| --- | --- |
| `w95_plot_bounds(ctx)` | Read immediately after ending the desired plot. Returns its full logical rectangle including decorations. `w95_plot_area(ctx)` gives the inner data rectangle. Save either rectangle before beginning another plot. |
| `w95_plot_encode(&frame, bounds, scale, format, &out, options, &error)` | Borrows a captured top-down RGBA8 bitmap and encodes the fully contained rectangle as PNG or JPEG with positive integer framebuffer scale. Returns false on invalid input or encoding error. Pass a fresh output buffer and release successful output with `w95_image_buffer_free(&out)`. See [capture and image encoding](docs/images.md). |
| `w95_geometry_export(&object, format, write, user)` | Streams one original dataset as `W95_GEOMETRY_CSV` or a mesh as `W95_GEOMETRY_OBJ`, `W95_GEOMETRY_STL_ASCII` or `W95_GEOMETRY_STL_BINARY`. The callback borrows each text line or binary record. Invalid geometry, formatting failure or a rejected record returns false and may leave partial output. See [formats and C99 writer](docs/geometry-export.md). |
| `w95_geometry_import(data, bytes, format, &buffer)` | Validates an immutable byte span in one of the four supported formats. Pass a zero-initialized `s_w95_geometry_buffer` to query counts, then supply disjoint point storage, three indices per triangle and optional CSV scalar storage. Returns false for malformed input, unsupported syntax, resource limits or insufficient capacity. See [bounded import and accepted subsets](docs/geometry-import.md). |

Framebuffer crops include visible overlays and overlapping windows. Use `w95_scene3_render` with a caller-sized raster for independent geometry resolution. Geometry export uses source units regardless of the current view.

### Distributions and binned observations

All four functions submit a standard legend series. Data views and explicit edges must remain valid through `w95_plot_end`. The library computes the distribution once for each visible series per submission and shares its result between fitting and drawing.

| Function | Inputs and behavior |
| --- | --- |
| `w95_plot_violin` | Places a mirrored Gaussian kernel density estimate at `position`. Its widest point is `half_width` on either side. `bandwidth` is in sample units. Zero selects the Gaussian normal-reference bandwidth, with a fallback for constant data. `points` defaults to 96. The evaluation grid extends three bandwidths past the finite sample extrema. `horizontal` exchanges the axes. |
| `w95_plot_hexbin` | Bins finite XY observations inside the supplied inclusive X and Y ranges into a staggered hexagonal lattice. `columns` and `rows` specify the number of center spacings across each range. Boundary cells are clipped at the supplied limits. Nonempty cells use the plot colormap scaled to the largest count. |
| `w95_plot_ecdf` | Sorts finite observations and draws their exact right-continuous empirical distribution. Ties form one jump. `complementary` draws the fraction strictly greater than each observation. |
| `w95_plot_histogram_edges` | Uses at least two finite, strictly increasing edges. Each bin includes its lower edge, and the last bin includes the final edge. An empty weight view supplies unit weights. A supplied weight view must match the sample count. Finite weights may be positive, zero, or negative. Nonfinite observations or weights contribute zero. |

The weighted histogram supports the existing histogram flags. With `W95_HIST_DENSITY`, each bar equals its included weight divided by the total included weight and its own width. With both density and cumulative flags, heights give cumulative weight divided by the signed total. If the total weight is zero, density is undefined and no bars are drawn. `W95_HIST_INCLUDE_OUTLIERS` includes outside weights in the denominator and weights below the first edge in the cumulative baseline. `W95_HIST_HORIZONTAL` exchanges the axes.

### Spectral estimates and correlation

`w95_plot_spectrum(ctx, series, kind, signal, reference, options)` takes real-valued sample views. `options.sample_rate` is in samples per second and defaults to 1. `length` is a power-of-two transform length of at least two samples. Zero selects the largest power of two up to both the signal length and 256. The default window is a periodic Hann window. Set `rectangular` for uniform weighting or `remove_mean` to subtract each segment's mean before windowing. All frequency outputs are one-sided, spanning DC through Nyquist.

| Kind | Plotted values |
| --- | --- |
| `W95_SPECTRUM_MAGNITUDE` | First segment's one-sided amplitude spectrum, corrected for window gain. A bin-centered sinusoid with a rectangular window reads its peak amplitude. |
| `W95_SPECTRUM_ANGLE` | First segment's Fourier angles in radians from −π to π. |
| `W95_SPECTRUM_PHASE` | First segment's angles unwrapped along increasing frequency. |
| `W95_SPECTRUM_PSD` | Welch average of segment power spectral densities, in signal units squared per hertz. |
| `W95_SPECTRUM_CSD` | Welch cross spectrum of two equal-length views, using the conjugate of the signal transform times the reference transform. `component` selects `W95_CSD_MAGNITUDE` (default), `W95_CSD_REAL`, or `W95_CSD_IMAGINARY` after averaging. |
| `W95_SPECTRUM_COHERENCE` | Magnitude squared of the averaged cross spectrum divided by the product of the averaged power spectra. Results lie between zero and one. A zero-power denominator leaves a gap. |
| `W95_SPECTROGRAM` | Colormap of per-segment PSD, with time in seconds along X and frequency in hertz along Y. Cell centers correspond to segment midpoints and Fourier-bin frequencies. |

For segmented estimates, `hop` counts samples between segment starts and defaults to half the transform length. Its maximum is one transform length. Only complete segments are used. A segment containing a nonfinite sample in a participating channel is omitted. In a spectrogram its column remains blank. Use multiple valid segments when interpreting coherence.

`w95_plot_correlation(ctx, series, signal, reference, max_lag, normalized)` plots linear correlation against lag in samples using zero-padded FFTs. At lag *k* it sums `signal[i + k] * reference[i]` over valid overlapping indices. A positive peak therefore indicates that the first signal is delayed relative to the reference, matching the NumPy and Matplotlib lag convention. An empty reference selects autocorrelation. The two channels can have different lengths. A zero `max_lag` shows their full lag range. `normalized` divides by the product of the full signal norms. A nonfinite input or a zero norm in normalized mode yields an empty series.

### Interaction and layout

For 2D plots, `W95_PLOT_NO_NAVIGATION` suppresses pointer navigation and its context menu while keeping legend interaction available. Scene submission sets this flag automatically. Use `W95_PLOT_NO_INPUT` to disable plot input.

Default gestures are left-drag to pan, wheel to zoom at the pointer, Shift-drag to select and zoom, Ctrl for X only, and Alt for Y only. The axis strip targets that axis. Double-click the plot or press F with the plot focused to fit. Right-click for fitting, crosshair and tooltip controls. Edit the context’s `s_w95_plot_bindings` to change pan/menu buttons, selection and axis modifiers, or the fit and cancel keys. Escape cancels an active box selection.

Use `W95_PLOT_CROSSHAIR`, `W95_PLOT_COORDS` and `W95_PLOT_TOOLTIPS` to enable pointer feedback. To query the nearest sample without drawing a tooltip, enable `W95_PLOT_NEAREST`. After plot end, `w95_plot_pick` returns the point and its series label within twelve logical pixels. The label is valid until the next plot begins. Turn input, title or legend off with the corresponding `W95_PLOT_NO_*` flags. Use `w95_plot_drag` with `W95_DRAG_POINT`, `W95_DRAG_X`, `W95_DRAG_Y` or `W95_DRAG_RECT`. Supply two writable corners for a rectangle and one point for the other tools. Updated values are available after plot end. The drag helper’s return reports a change from the previous submission. `w95_plot_annotation` and `w95_plot_tag` add plot text and axis labels. Read the selection, visible ranges, mouse data position, logical pixel area and metrics immediately after ending the plot of interest. Each completed plot replaces the context’s current results.

Use `w95_subplots_begin` to reserve a grid. Supply nonnegative spacing, row and column counts and optional weight arrays. Positive weights divide space proportionally. For each cell, call `w95_subplot_cell` and then submit a normal plot. Finish with `w95_subplots_end`. Cells have independent ID scopes. Flags enable draggable dividers, shared primary axes, synchronized crosshairs, and one combined legend. Resizing writes back to supplied weight arrays. NULL weights use equal or internally retained sizes. A shared legend merges items with the same key. Linked auto-fit and margin alignment collect the needs of all cells and settle on the following frame.

### Rendering, memory and custom items

The context allocates a reusable item queue, aligned payload buffer and statistical scratch space. Each distinct ID can also consume retained GUI state. Draw vertices and indices share the GUI buffers, scissor rectangles, font texture and batch ordering. Allocate stable IDs for streaming channels and change the source or offset each frame.

For ascending finite X values, set `W95_DATA_SORTED` to allow binary searches during drawing. Leave it off for unordered or discontinuously ordered X. Set `W95_DATA_LOD` on dense line series to retain first, last, minimum and maximum samples per logical pixel column, in source order. Peaks and gaps survive decimation. This reduces generated geometry. Reading the visible samples still takes time proportional to their count. Auto-fit and statistics can require full passes. Use a manual viewport on both axes for a zoomed million-point trace when the application already knows its limits. A per-sample style callback disables line decimation.

`w95_plot_metrics` gives item-processing and visible-sample counters and plot vertex, index and draw-command deltas. A fit visit and a drawing visit can both count a sample. The gallery reports plot construction time and the CPU time spent submitting the whole frame to the renderer. Measure GPU completion separately when profiling a backend. GUI allocator bytes are available from `w95_memory_used`. The Performance tab also accounts for its sample buffer.

`w95_plot_style(ctx)` controls frame padding, background, axis/grid ink, marker size, line thickness, stroke antialiasing, tick length, selection color, legend layout, categorical palette and scalar colormap. Draw-list strokes use antialiasing by default, including sparklines and projected spatial lines. The core emits the edge coverage as vertex alpha, so it works with any renderer that blends the draw buffer. Set `w95_plot_style(ctx)->antialias = false` for hard edges. Use a [built-in map](docs/colormaps.md) or borrow an array of RGBA colors through `s_w95_colormap`. Set `discrete` for steps between stops. Retain the color array while the style references it. Sample with `w95_plot_color`, select series ink with `w95_plot_palette`, and display a labeled scale with `w95_color_scale`. To scope changes, copy the style and restore it after ending the plot.

A custom item has one callback. The engine selects the series’ axes before invoking it. Report finite extents on a fit pass. On a draw pass the data area is already clipped, and the shared primitives transform coordinates and batch their geometry. This example registers a horizontal interval with a marker at its endpoint.

```c
typedef struct{
    s_w95_point start;
    s_w95_point end;
} s_interval;

/*========================================================================*/

static void draw_interval(s_w95 *ctx, const s_w95_series *series, const void *payload, bool fit){
    const s_interval *span = payload;

    if(fit){
        w95_plot_fit_point(ctx, span->start);
        w95_plot_fit_point(ctx, span->end);
        return;
    }

    w95_plot_segment(ctx, span->start, span->end, series->color, series->thickness, series->pattern);
    w95_plot_marker(ctx, span->end, series->color, series->marker_size, W95_MARKER_DIAMOND);
    w95_plot_nearest(ctx, span->end);
}

/*========================================================================*/

static void submit_interval(s_w95 *ctx){
    s_interval span = {{0.2, 0.7}, {0.8, 0.7}};
    w95_plot_register(ctx, (s_w95_series){.label = "Exposure"}, draw_interval, &span, sizeof(span));
}
```

Call `submit_interval` inside a successful plot begin. Use `w95_plot_fit_value` for single-axis contributions, `w95_plot_triangle` and `w95_plot_rectangle` for fills, or `w95_plot_pixels` and `w95_plot_coords` to mix custom GUI drawing with plot geometry. These pixels are logical GUI pixels. The platform adapter applies framebuffer scaling. `w95_plot_scratch(ctx, bytes)` provides aligned temporary storage shared by callbacks. Check for NULL on allocation failure and consume it before requesting another scratch block. The gallery’s polar graticule is a working custom item. [Gallery implementation](demos/demo_gallery.h)

## Implementing a widget

A color swatch can reuse the same capture, keyboard navigation, disabled state and clipping as a standard button. This helper reserves one slot, activates on a click or focused Enter/Space, and uses the context palette for its focus and border treatment.

```c
#include "w95.h"

/*========================================================================*/

static bool palette_swatch(s_w95 *ctx, const char *key, s_w95_color color){
    const s_w95_style *style = w95_style(ctx);
    s_w95_dimension side = {.preferred = style->control_h, .policy = W95_SIZE_FIXED};
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = side, .y = side});
    s_w95_rect r = w95_layout_slot(ctx);
    s_w95_id id = w95_id(ctx, key);
    s_w95_action action = w95_interact(ctx, id, r, true);

    w95_fill(ctx, r, style->face);
    w95_bevel(ctx, r, action.held && action.hovered);
    w95_fill(ctx, w95_inset(r, 5), action.disabled ? style->disabled : color);

    if(action.focused){
        w95_focus_ring(ctx, w95_inset(r, 3));
    }

    return action.clicked;
}
```

Call `palette_swatch(ctx, "teal", W95_RGBA(0, 128, 128, 255))` during submission and update the application’s color when it returns true. A widget with a private edit or drag state can pass the same ID and its state structure’s size to `w95_state`.

## Platform and rendering adapters

For portable framebuffer output use [the software renderer and optional SDL3 and MiniFB hosts](docs/software.md) or [the Win32 adapter](docs/win32.md). The implementation translation unit enables GLFW and OpenGL with `W95_GLFW`, `W95_OPENGL` or the combined `W95_GLFW_OPENGL`. Define the same adapter macros before including the header in code that uses their declarations.

| Adapter | Lifecycle |
| --- | --- |
| GLFW input | `w95_glfw_attach(window, ctx)` attaches to a live GLFW window on its main thread. It chains existing input callbacks, preserves the window user pointer and installs clipboard access. Poll or wait for host events, then call `w95_glfw_begin(adapter, integer_scale)` or `w95_glfw_begin_scaled(adapter, scale)` to start the GUI frame. The latter accepts fractional scales and zero for automatic DPI tracking. `w95_glfw_cursor(adapter)` applies the requested cursor. Release with `w95_glfw_detach(adapter)`. |
| OpenGL | With a current desktop OpenGL 3.3 context, call `w95_gl_create(ctx, load_proc)`. Render the completed stream with `w95_gl_render(renderer, draw, framebuffer_width, framebuffer_height)`. `w95_gl_texture(renderer, w, h, rgba)` uploads top-to-bottom RGBA8 rows and returns an opaque handle, or zero on failure. Release each app texture using `w95_gl_delete_texture`, then release the renderer with `w95_gl_destroy` while the GL context is current. |
| Combined GLFW/OpenGL | `w95_glfw_create(window, ctx)` sets up both adapters. Use `w95_glfw_begin`, submit UI, call `w95_end_frame`, then `w95_glfw_render(adapter)`. The application owns GLFW initialization, the main window, its clearing and its swap. The adapter manages [detached windows](#detachable-windows). Use `w95_glfw_texture` and `w95_glfw_delete_texture` for application images. Call `w95_glfw_destroy` while the GL context is current. |

With Emscripten, create a WebGL 2 context and use the same renderer calls. The standalone renderer links its GLES functions directly, so pass `NULL` for the loader in `w95_gl_create(ctx, NULL)`. The combined adapter uses `w95_glfw_create(window, ctx)` as on desktop. Set `Module.canvas` to a focusable canvas, give it focus for keyboard input, and schedule frames using the browser's animation loop. The demo connects the browser's copy, cut and paste events to `w95_set_platform` for system clipboard access. [Browser demo and build instructions](README.md#run-the-demo-in-a-browser)

### Writing a platform adapter

1. Create the host window and accumulate host events into an `s_w95_input`. Map mouse buttons and keys to the library enums, including `W95_KEY_F2` for spreadsheet editing. Preserve held state in `down` and `key_down`. Accumulate press/release edges in `pressed` and `released`, and key presses or repeats in `key`. A press and release can both arrive in one frame.
2. Translate character input to complete UTF-8 sequences in `text`, leaving room for the terminator. Supply current modifiers, wheel steps and monotonic time in seconds. Convert pointer coordinates to the same logical space as the frame. Divide framebuffer pointer coordinates by the total scale and pass that scale to `w95_set_pixel_scale` for font rasterization.
3. Pass the snapshot to `w95_begin_frame`, then clear the host’s transient event fields. Install clipboard callbacks with `w95_set_platform`. Preserve tabs, quotes and line breaks in clipboard text so spreadsheet ranges can round-trip. After submission, apply `w95_cursor` and query the two capture flags. Set `input.unfocused` for every inactive frame, clear pending host input and discard synthetic releases. On return supply a clean snapshot with `unfocused` clear. A zero-initialized snapshot describes a focused host.

### Writing a renderer

The supplied OpenGL and WebGL renderers register [surface uploads](#shared-viewport-selection-and-surfaces) automatically. Custom renderers can call `w95_surface_renderer(ctx, callback, user)` before submitting image or model viewers. Without this callback W95 draws equal-color spans through ordinary commands. Detailed rasters can generate large command buffers.

A `w95_surface_fn` receives `(user, texture, width, height, rgba, dirty)` during submission or resource cleanup. For a non-null `rgba`, create a unique texture when `*texture` is zero or update the existing texture in place. The borrowed buffer holds the full top-down RGBA8 image with a stride of `width * 4` bytes. Copy the dirty rectangle before returning. Return true after a successful transfer. A failure requests a full upload on the next submission. For a null `rgba`, release the texture and clear the handle. Keep the renderer alive through this cleanup or unregister it with `w95_surface_renderer(ctx, NULL, NULL)` after consuming the final draw list.

1. Map `W95_WHITE_TEXTURE` to opaque white. Call `w95_font_atlas(alpha)` once with storage for `W95_FONT_WIDTH * W95_FONT_HEIGHT` bytes. Map `W95_FONT_TEXTURE` to white RGB with that coverage as alpha and sample it with nearest-neighbor filtering. Reserve the highest `W95_FONT_MAX_PAGES` texture handles for dynamic coverage pages. Use the remaining handles for application images.
2. Register `w95_font_renderer(ctx, callback, user)` when using dynamic glyphs. After `w95_end_frame`, call `w95_font_sync(ctx)` and skip the draw if it fails. See [create, update and destroy events](docs/fonts.md#custom-renderers). Read `s_w95_draw_data`. Transform logical positions from its top-left coordinate system into the destination viewport. Upload or borrow its `s_w95_vertex` array and its `uint32_t` index array. Each vertex carries position, UV and four normalized color bytes.
3. Iterate commands in supplied order. Set the command’s texture and rectangular scissor. Honor `command.linear` with bilinear filtering when true and nearest otherwise. Convert clip edges from logical to framebuffer coordinates before applying the host API’s origin convention. Draw indexed triangles beginning at `indices + command.first` for `command.count` **indices**. Multiply the texture sample by interpolated vertex color and composite with straight-alpha source-over blending.
4. Preserve application graphics state around submission, including the viewport, scissor, bindings and blend state you change. Release backend textures and buffers at teardown. For a conformance check, render overlapping child windows, a clipped text label and a partially transparent image at two framebuffer scales.
