# Studio controls

These controls use the ordinary frame, layout, clipping and focus APIs. Define
`W95_NO_STUDIO` in every translation unit to omit the optional widgets and
models. The appearance setting `reduce_motion` remains available to the existing
`w95_activity` indicator. The host still controls frame scheduling.

## Motion and layout

Keep one zero-initialized `s_w95_transition` per independent scalar. The first
call adopts its target. A changed target starts a new transition at the value
of the previous curve at the current input time. Durations use seconds and are
latched on retargeting. Zero duration, a backwards jump past the start or
`W95_STYLE_REDUCE_MOTION` snaps to the target. Check `running` after the call
to decide whether another frame is needed. No per-frame timer or array of
animations runs behind the scenes.

```c
double t = w95_transition(ctx, &channel, expanded ? 1 : 0, .18, W95_EASE_IN_OUT);
s_w95_color ink = w95_transition_color(w95_style(ctx)->text, w95_style(ctx)->link, t);
w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = (int)(120 * t), .policy = W95_SIZE_FIXED}});
w95_label_ex(ctx, description, W95_LEFT, ink, 0, true);
```

Other easing choices are linear, quadratic in and quadratic out. Color blending
uses straight RGBA channels with 1/256 weight precision. Interpolate position,
scroll offsets, size, hover opacity and selection colors with separate channels
or one common fraction. Keep the target position separate from its display
value. Use a scoped `w95_push_int(ctx, W95_STYLE_REDUCE_MOTION, 1)` for a subtree
and pop on success. Built-in themes start with reduced motion off.

- `w95_segments` uses toggle painting and radio keyboard navigation for a
  horizontal control or a vertical navigation rail. Keep the selected integer
  at a stable address. The return value reports a selection change.
- `w95_multi_combo` presents the existing virtual checklist in a combo popup.
  Set `current` to -1 initially. Click check marks or press Space to toggle.
  Enter or Escape dismisses the list. Checks apply immediately. The return
  value reports a check or cursor change. Existing combo skins own the closed
  field and arrow. The caption reports checked and total items.
- Use `w95_responsive_grid(ctx, minimum_width, max_columns)` at the start of
  a panel to adapt the active layout to the available logical width. Each
  `w95_metric_card` consumes one cell. The value uses heading typography and
  the link ink, falling back to text. The caption can be null.
  `w95_skeleton` reserves a font line with a placeholder of fractional width.
- Supply oldest-first, caller-owned `s_w95_notice` records to
  `w95_notification_center` for a virtual list and unread badge. Changing
  selection marks the message read. Call `w95_toasts` at desktop scope for a
  click-through stack of the latest unread messages, up to the supplied limit.
  `until` uses absolute input time. Zero keeps a notice visible until read.
  The host owns retention, strings and expiry scheduling.
- Existing `w95_checkbox` supports switch painting via
  `W95_STYLE_CHECK_MODE` set to `W95_CHECK_SWITCH`. Use `w95_toolbox` for
  accordion panels or independent collapsible groups, `w95_toggle` and
  `w95_content_toggle` for selectable tags, `w95_panel_begin` for custom
  card contents, and `w95_breadcrumb_bar`, `w95_toolbar`, `w95_search_field`,
  `w95_status`, `w95_progress` and `w95_activity` for their usual roles.

## Guided forms

`w95_wizard` accepts a borrowed step array, the address of the active source
index and a user pointer. A step has a title, optional content callback and
optional validator. Set `hidden` each frame for conditional steps. Optional
steps offer Skip. A review step can use the same content callback to render
the accumulated draft. Save the index alongside that draft to pause and
restore a workflow. Hidden or invalid restored indices restart at the first
visible step. A workflow with no visible step returns `W95_WIZARD_INVALID`.

`w95_wizard_move` provides the same navigation without drawing. Request
`W95_WIZARD_NEXT` to validate and move forward. The final Next reports
`W95_WIZARD_FINISH`. A failed validator or an illegal skip reports
`W95_WIZARD_INVALID` without advancing. Back, Skip and Cancel bypass validation.
Cancel leaves the draft intact. Applications decide when to persist or
discard it and how to explain a validation failure.

## Timeline

Give `w95_timeline` an increasing finite `visible` interval and stable
nonzero item IDs. Store all times in one unit. The string `units` labels
the transport control. For clips, supply a finite end greater than start.
Events and keys use only start. Each call borrows the track and item arrays.
Keep the row, index and ID stable during a drag. A replacement ID, a locked
item or a read-only view prevents changes to that item. View controls remain
available in read-only mode.

- Click Play or press Space. The host calls `w95_timeline_advance` with elapsed
  time multiplied by the desired rate. Negative rates run backwards. When
  `loop` is set and `range` has positive width, time wraps in the half-open
  interval. Schedule frames while playing.
- Click the ruler or empty space to seek. Arrow keys move by `snap` units or
  one screen pixel when snapping is off. Shift-drag sets the time range.
  Middle-drag pans. Ctrl+wheel zooms about the cursor. Wheel scrolls rows.
- Drag an item to move it. Drag near a clip edge to change that endpoint.
  A positive `snap` rounds edited times to multiples of the step. Supply
  `selection` to share a caller-owned `s_w95_selection` across views and use
  Ctrl+click to toggle individual IDs. A drag edits only the grabbed item.
  The return mask distinguishes view, time, selection and item edits.
- Set `hierarchy` for preorder rows with zero-based depths. Click a parent
  header to fold or unfold it. Hierarchical mode scans track headers to
  resolve visible rows. Flat mode starts directly at `first`. The draw
  callback runs in a clipped visible track before the item pass.
- Set a track's `ordered` flag only for sorted, nonoverlapping items. This
  enables binary search and stops drags at neighboring items. Unordered
  tracks allow overlaps and scan all items in visible rows.

## Curve editing

`w95_plot_curve(ctx, series, &curve)` registers an item inside a normal plot.
Pass several items for multiple curves. Standard fit, pan, zoom, legends,
linked ranges and axis transforms still apply. The label, item style,
picking and navigation use the plot engine. Use manual ranges for editing a
curve whose changing bounds would otherwise keep rescaling the plot.
The return value reports registration. Drag and keyboard edits take effect
at `w95_plot_end`. Submit `w95_curve_fields` afterwards for double-precision
edits to the selected knot. Keep the curve and knots alive through plot end.

- Validate imported knots once with `w95_curve_valid` before using the
  binary-search evaluator. Coordinates and tangents must be finite, and X
  must be strictly increasing. `w95_curve_eval` clamps to endpoint values.
  It returns NaN for missing data, an unknown mode or a nonfinite query.
  Keep differences and derivatives representable in double precision.
- Step interpolation holds the previous ordinate until the next knot.
  Linear uses a straight segment. Cubic Bézier places the two handle X
  coordinates one third of the segment width from each end. Incoming and
  outgoing values are signed Y offsets from their respective knots.
  Hermite uses derivatives dy/dx. The interpolating spline is piecewise
  cubic with centered secant slopes and one-sided endpoint derivatives.
- Set `increasing` for nondecreasing data. Edits are limited by neighboring
  values and control ordinates are projected onto an ordered polygon
  to prevent overshoot. `x_limits` and `y_limits` constrain knot movements
  only when their endpoints increase. Positive snap steps round edits.
  Axis locks constrain positions. Read-only mode disables all edits.
  A proposed X that would reorder knots leaves that coordinate unchanged.
- Click a diamond to select it. Drag square handles for Bézier and Hermite
  tangents. Use arrows to nudge a focused handle. `w95_curve_edit` performs
  the same checks as both editors. Its optional `changed` callback receives
  the index and both knot values for undo recording. Coalesce successive
  edits during mouse capture. Do not change the array or its length from
  this callback.
- Plot submission validates the knot sequence. Fit includes the cubic
  control hull. Display sampling is bounded by the visible horizontal span
  in transformed pixels plus knot count. For measurements call the evaluator.
  On log axes only positive coordinates are displayable.

## Source comparison and merging

`w95_diff_create(left, right, base, allocator)` takes UTF-8 strings and returns
an owned comparison, or null on invalid input, allocation failure or size
overflow. Pass `w95_code_text(source)` to snapshot an open document.
The comparison owns normalized copies of both sides. A supplied allocator
must outlive it. Use `w95_diff_destroy` to release all memory. Comparison runs
once at creation. Rebuild if a source changes.

Use a null base for a two-way comparison. All changes initially choose the
left side. With a base, the engine compares both branches against the same
ancestor, combines overlapping edits, takes one-sided changes automatically
and flags differing overlapping replacements as pending. Identical edits
need no decision. The ancestor copy is released before returning. Lines are
compared including their normalized line breaks. A missing final newline
is significant.

`w95_diff_count` and `w95_diff_hunk` expose zero-based line ranges. The
`choice` in each hunk controls its contribution to the merged document.
`w95_diff_resolve` accepts left, right or pending. `w95_diff_apply(diff, output)`
refuses pending decisions. Otherwise it composes the result and replaces the
entire output source in one undoable edit if different. The result always
uses the snapshots. Edits to the output are overwritten on another Apply.

```c
w95_diff_view(ctx, "Incoming patch", comparison, W95_DIFF_COLLAPSE, &current);

if(w95_button(ctx, "Apply")){
    applied = w95_diff_apply(comparison, output);
}
```

The view returns true on a resolution button press. Give it a writable
current hunk index. Select a changed row or use Previous and Next. Add
`W95_DIFF_READ_ONLY` to disable resolution in the view. `W95_DIFF_INLINE`
shows removed lines followed by their replacements. The default uses two
aligned panes with one vertical and one horizontal scrollbar. Shift+wheel
scrolls columns. Select text in one source and press Ctrl+C to copy.
Selections use the underlying source, including hidden lines.
`W95_DIFF_COLLAPSE` summarizes unchanged spans longer than two lines.

The viewer shares syntax classification, line indexing, type metrics, glyph
batching and selection with the code editor. It renders only visible lines.
The line matcher searches a bounded 32-line neighborhood on each side for
the nearest common anchor and coalesces adjacent edits. It can group a long
insertion and nearby edits together or choose a different anchor in repeated
text. It does not guarantee a minimal diff. Character highlighting covers the
changed middle after stripping a common UTF-8 prefix and suffix. Multiple
changes on one line produce one marked span. Check choices before applying,
particularly when merging generated files or repeated blocks. Processing
and storage use source data and line indices plus the change list, without
a quadratic matrix.

## Bounded logging console

Create a console with `w95_console_create(lines, bytes, history, allocator)`.
All limits must be positive, with at least two bytes per line. The console
allocates two byte arrays of `lines * bytes`, one row descriptor per line,
and `(history + 1) * bytes` for the prompt and recall ring. It never grows.
Destroy it with `w95_console_destroy`. Serialize access to the console on the
UI thread or protect it externally.

```c
w95_console_append(log, timestamp, W95_LOG_WARNING, "\x1b[33mSensor disconnected\x1b[0m");
w95_console_view(ctx, "Device", log, (s_w95_log_filter){.levels = W95_LOG_ALL, .follow = true}, NULL, NULL);
const char *command = w95_console_prompt(ctx, "Command", log, commands, command_count);
```

Append accepts one UTF-8 message without CR or LF. The size limit includes
the terminator and ANSI bytes. Invalid input returns false without evicting
a row. Each successful append evicts the oldest row if necessary.
`w95_console_clear` drops messages and preserves command history.
`w95_console_count`, `w95_console_get` and `w95_console_export` expose
oldest-first plain text, severity and the host's numeric timestamp. Any
append or clear can invalidate returned pointers and row indices. Export
stops on the first false callback result. Avoid mutation during callbacks.

The view shares clipping, scrolling, filtering, whole-row selection and
Ctrl+C with `w95_log_view`. Set the level mask explicitly. A custom draw
callback receives the clipped visible row and owns its contents, selection
fill and focus indicator. Default rendering uses the source font and theme
colors for ANSI SGR foreground codes 30–37, 90–97, 0 and 39. Other simple
numeric SGR attributes are discarded. This is a log console without terminal
cursor emulation or process management. Unfiltered display visits visible
rows only. Filtering is incremental on append until the ring wraps. Eviction
or a changed query invalidates the filtered index.

The prompt uses the shared prefix completion popup. Down and Enter select a
suggestion. With the popup closed, Enter or Send publishes a command.
Ctrl+Up and Ctrl+Down recall history. The result is a borrowed pointer to
the saved command. Copy it before further submissions. The host chooses how
to interpret it.

## Asset browser

`w95_asset_browser` takes the same `w95_files_fn` directory provider as
`w95_file_dialog`. It returns whether a listing was displayed. Directory
changes are confirmed by the provider. Initial selection is -1.
Zero-initialize each browser once. Release its retained index with
`w95_assets_free`. Do not copy an initialized browser by value. Optional
allocator callbacks must remain valid until release.

```c
static const char *const types[] = {"All", ".png", ".csv"};
static s_w95_assets browser = {.selected = -1, .extensions = types, .extension_count = 3};

if(w95_asset_browser(ctx, "Resources", &browser, get_listing, project) && browser.activated >= 0){
    open_resource(project, browser.directory, browser.activated);
}
```

- The provider publishes lightweight snapshots. Return an empty or partial
  listing while scanning, and publish thumbnails as they become available.
  The UI thread performs all provider calls synchronously. Keep I/O,
  decoding and expensive preview work outside the callbacks. The browser
  neither creates threads nor assumes filesystem access.
- `mode` selects virtual list, detail rows, icon grid or thumbnail grid.
  Optional `details` and `thumbnail` callbacks receive visible source indices
  and return an icon and label. A null thumbnail image uses the file or
  folder icon. The optional preview callback can submit widgets for the
  selected source. Supply an optional context menu. Its command acts on
  the current selection. The host can pair the browser with a hierarchy
  or column view by setting `directory` to the chosen folder ID.
- Query matching uses the standard text matcher. Extension index zero is
  unrestricted. Other entries match a complete dot-prefixed suffix without
  case sensitivity. Folders bypass the suffix check. Name sorting is a
  stable bytewise merge sort. Sorting and filtering leave provider arrays
  untouched. A zero revision rebuilds the index each frame. Change a nonzero
  revision when names, extensions or folder metadata change. Visible
  rendering then skips reindexing on unchanged frames.
- Selection bits are keyed by provider source index. Preserve those indices
  when updating in place. `w95_asset_selected` includes filtered-out selections.
  `w95_asset_source` maps a displayed row back to its source or returns -1.
  `selected` is the current visible source and `activated` reports a file
  opened with Enter or double-click. The browser publishes its list
  interaction ID in `source` and rectangle in `bounds` for drag integration.
  Copy a stable resource identifier to host-owned storage when a drag begins.
- The browser retains eight pinned and eight recent folder IDs, with display
  names of up to 95 UTF-8 bytes. Pinning another entry evicts the oldest.
  Provider-owned labels and textures stay with the host.
