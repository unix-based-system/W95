# Application state and interaction

The [Framework Lab example](../demos/demo_framework.h) is available under **Window → Framework Lab** or with `build/demo --lab`. Select **Both channels**, change the sample rate, save a preset and drag **Filter** over **Record**. Undo twice to restore the previous order and both original rates. **Apply preset** applies the saved first channel to the current selection as a single transaction. **Ctrl+Shift+P** opens a searchable palette in the Application tab.

Define `W95_NO_APPLICATION` consistently to omit the application layer. The earlier callback inspector, individual menu descriptors, clipboard hooks, window placement and layout APIs remain independent. All implementation functions live in `w95.h`. The [public-header tests](../tests/application.c) include allocation failures and frame-by-frame examples.

## Property descriptors

Keep the values, callback state and expansion flags in the application. The descriptor array can be local to a submission. A stable key preserves a row's identity across filtering and changes of label. Submit nested groups and array elements in preorder, assigning a depth and a distinct key to each entry.

```c
typedef struct{
    int rate;
    bool enabled;
} s_sensor;

static s_sensor sensors[2] = {{1000, true}, {500, true}};
static const u_w95_property normal = {.integer = 500};
static bool expanded = true;
static int width;
static char filter[64];

/*========================================================================*/

static void sensor_settings(s_w95 *ctx, s_w95_history *history){
    const s_w95_binding fields[] = {
        {.key = "input", .label = "Acquisition", .type = W95_PROP_GROUP, .expanded = &expanded},
        {.key = "input.rate", .label = "Rate", .description = "Samples per second", .unit = "Hz",
         .type = W95_PROP_INT, .depth = 1, .data = &sensors[0].rate, .objects = 2, .stride = sizeof(s_sensor),
         .bounded = true, .minimum = 1, .maximum = 50000, .initial = &normal},
        {.key = "input.active", .label = "Enabled", .type = W95_PROP_BOOL, .depth = 1,
         .data = &sensors[0].enabled, .objects = 2, .stride = sizeof(s_sensor)}
    };
    w95_edit(ctx, "Filter", filter, sizeof(filter), false);
    w95_inspector(ctx, "Acquisition settings", fields, 3, &width, filter, history);
}
```

| Binding type | Storage and editing |
| --- | --- |
| `BOOL`, `INT`, `UINT`, `I64`, `U64`, `FLOAT`, `DOUBLE` | Use the corresponding C type, including `int64_t` and `uint64_t`. The union fields are `boolean`, `integer`, `natural`, `i64`, `u64`, `real`, `number`. Bounds are inclusive doubles. Use a validator for exact integer limits above 2⁵³. |
| `TEXT`, `MULTILINE`, `FILE`, `DIRECTORY` | A writable UTF-8 array with `capacity` including the terminator, at most 512 bytes. Paths are text. Use a custom editor with the file provider or an optional dialog service to browse. |
| `ENUM`, `FLAGS` | An integer index into `choices` or an unsigned word. Set `count` to the number of labels. Labeled flags use the Studio checklist, with bit zero first. A toggle preserves unrelated bits on every object. Without the checklist, edit the complete word in hexadecimal. |
| `COLOR`, `VECTOR`, `MATRIX` | A packed `s_w95_color` or 1 to 16 contiguous doubles. Vector and matrix editors accept space-separated numbers. The application defines the ordering and physical units. |
| `CUSTOM` | Up to 512 bytes, with explicit capacity and `edit` callback. Use callbacks for larger objects, narrow integer conversions and application-specific types. Avoid storing owning pointers in byte snapshots. |
| `GROUP` | A persistent `bool *expanded` and zero-based nesting depth. Depths are clamped to 0…64. A matching group exposes its children during search without mutating expansion flags. |

Use the `W95_PROP_` prefix for the types above. A zero object count means one. A zero stride uses the value's storage width. An explicit direct stride must cover at least one complete value. For indirect bindings supply a pure `get`, an optional infallible `set`, and stable `user` data. A getter alone is read-only. Getters can run multiple times during a write. Ordinary painting reads each visible row once. Filtering and counting scan metadata.

`w95_property_read` returns the first value and optionally reports differences. Edits replace the whole value on each object except for individual flag toggles. `w95_property_flags` applies a mask programmatically. A write checks size, range, finiteness, permissions and every object's validator before mutation. The `changed` callback runs per object after the complete update, including undo and redo. Setters must preserve the supplied value. Avoid side effects in validators. Snapshots restore previously accepted values without revalidation.

The inspector and `w95_property_write` return true on change. False covers unchanged, invalid, read-only and allocation failure. An invalid text draft stays visible while focused. Changing the underlying value refreshes a focused draft. A supplied `initial` value enables the modified indicator and reset. Mixed values show a caption and the first value, or a blank enumeration. The inspector uses the existing property row layout, clipboard, focus and edit widgets. A custom `edit` receives a copy and returns true to propose a change.

## History and ownership

Create one `w95_history_create(limit, allocator)` per independently editable document, with a positive transaction limit. Passing NULL for the allocator selects the default. Passing NULL for history to the inspector or property writer skips undo recording.

- `w95_history_set(h, description, &target, &next, sizeof(next))` snapshots and applies a byte change. Equal bytes succeed without adding a record. Give the editor a temporary value to change first.
- Begin a gesture with `w95_history_begin`. Adjacent writes to the same byte range coalesce. Consecutive compatible property updates with the same target, callbacks and mask also reuse the first snapshot. Call `w95_history_end(h, true)` on release or `w95_history_end(h, false)` on cancellation or failure. A group can span frames. Groups cannot nest. An empty group leaves redo intact.
- `w95_history_push` calls `apply(user, true)` immediately on success and takes ownership of that operation's user data. On failure it calls neither callback. Undo runs in reverse order with false. Redo runs forward with true. The optional release function runs once on eviction, branch replacement, cancellation, clearing or destruction. Never mutate the same history from a callback.
- History owns copies of byte values, binding structs and short descriptions. Keep destinations, callback state and any referenced application resources alive and stable through replay or release. Clear before reallocating or destroying model storage. Clearing cancels an open group and keeps committed edits. Destroy history with `w95_history_destroy`.
- `w95_history_count` includes the redo branch. `w95_history_position` counts applied transactions. Positions below it are undoable. Description strings are borrowed until history changes. A transaction limit bounds the number of entries. A large custom operation can still use substantial memory.

## Actions and drag targets

Initialize an `s_w95_actions` once with `w95_actions_init` and a persistent array of `s_w95_action_def`. Each command needs a unique positive integer, a name and a callback. Keep strings, images and user pointers alive. Refresh `disabled`, `hidden` and `checked` before drawing. Project a visible command to an `s_w95_tool` with `w95_action_tool`. Its `action` is a menu item usable in menu bars and context menus. Keep the supplied shortcut buffer alive through drawing. Route the chosen command or a normal button to `w95_action_execute`, which rechecks availability.

Submit the palette and then shortcuts **after controls in the active scope**. In MDI, make those calls before ending each participating window, with the same registry. The existing focus and popup router determines which scope can act. Focused editors reserve navigation and editing shortcuts, including Ctrl+Z and Ctrl+Y. Use the toolbar to invoke application undo while a simple text field has focus. Next come commands matching the focused `w95_window_id`, then global entries with window zero. First registration wins a tie. Use `w95_action_conflict` to reject a duplicate within one scope before assigning a shortcut.

```c
s_w95_shortcut find = {.key = W95_KEY_P, .assigned = true, .ctrl = true, .shift = true};
w95_command_palette(ctx, "Commands", &actions, find, clicked);
w95_action_shortcuts(ctx, &actions);
```

The palette filters enabled commands by ordered character matches in names, descriptions and categories. It promotes up to eight recent commands. Type a query, move with arrows, press Enter to execute or Escape to cancel. Ordinary matching is case-insensitive for ASCII. Disabled and hidden commands are omitted.

Start a drag from the ID of an existing captured left-button interaction. A payload borrows a nonempty immutable block, a stable nonzero application type and an operation mask. Keep storage alive until cancellation or release. Never pass a frame-local variable. `w95_drag_preview` paints a caption. Submit `w95_drop_target` on a clipped widget, row, cell, port or panel rectangle. The first compatible accepting target on release receives the block. When both operations are possible, Ctrl selects copy and the default is move. Escape, focus loss or `w95_drag_cancel` cancels. Dragging works across panels and MDI windows in one presentation. Separate native surfaces require a host transfer mechanism.

The application owns the actual move or copy, including permissions, sorting, undo and data lifetime. Apply structural changes after iterating a model. The Lab reorders processing stages and the Studio asset page drags provider entries into review. Existing table, tree and graph models keep their own gesture semantics.

## Workspace records

Store one caller-owned byte buffer per named preset. Use `w95_workspace_begin` for writing and persist exactly `preset.bytes` bytes. Reopen immutable bytes with `w95_workspace_open`. Use the same functions and stable keys in either mode. The buffer must remain alive through all operations.

```c
uint8_t bytes[4096];
s_w95_workspace preset;
int columns[] = {144, 84, 210};
bool ok = w95_workspace_begin(&preset, bytes, sizeof(bytes)) &&
          w95_workspace_integers(&preset, "orders.widths", columns, 3, 24, 2000) &&
          w95_workspace_shortcut(&preset, "orders.find", &find);
```

- The header contains `W95`, version byte 1 and a little-endian 32-bit total length. Each record contains a 64-bit key ID, 32-bit kind, 32-bit payload length and payload. The writer rejects repeated IDs. Opening validates framing. Reads reject ambiguous, missing, wrong-kind or wrong-size records. Unknown keys are skipped. Keep defaults if a field is unavailable. Unsupported versions fail to open.
- `w95_workspace_window` uses the ordinary versioned MDI placement record and title. Let the existing placement recovery account for changed display bounds. `w95_workspace_dock` remaps matching panel titles, validates layout permissions and restores tab selection, visibility, floating bounds and splitters. Use a fresh layout if the registered panel set changed.
- `w95_workspace_integers` stores up to 1,024 bounded signed values per key. Use separate keys for tabs, scroll offsets, visible columns, ordering and remembered widths. Validate application-specific invariants such as a column permutation on a temporary copy. `w95_workspace_shortcut` stores the key and modifiers. Check conflicts before activating a restored map.
- `w95_workspace_property` stores one uniform value with a stable key. It rejects custom data, groups and mixed selections when saving. It restores through ordinary validation and optional history. Use scalar/vector bindings for plot ranges and typed preferences. Save a custom theme with the [existing INI writer](theme-format.md). Numeric records require compatible type widths and representations. Strings include their fixed capacity and zeroed trailing storage. The library stores no callback pointers or raw object layouts.
- Restoration is per record. Stage dependent layout changes in application state. Group property reads in one transaction and cancel the group on failure for all-or-nothing property restore. Choose files, names, storage and migration rules in the host.

## Locale, accessibility and native services

`w95_set_locale` copies the locale description and borrows dictionary entries and strings until replaced. Pass NULL to restore defaults. Translate application captions with `w95_translate`. Unknown keys fall back to themselves. Keep stable widget identities independent of the displayed language. `w95_format_number` supports 0…17 decimals and optional three-digit grouping. `w95_format_date` accepts a valid calendar date, and `w95_format_time` takes seconds since midnight. Separators are single bytes. Host formatting does not rewrite user data, numerical parsers, library labels or file formats. There is no shaping, bidirectional text or automatic translation service.

Use [keyboard navigation](../API.md#focus-and-capture), logical DPI scaling, the [high-contrast INI](themes/high-contrast.ini) and `reduce_motion` where appropriate. `w95_contrast` compares opaque RGB luminance. Composite translucent colors onto their background before checking them. The sample tests selected text pairs at 7 to 1 and indicators at 3 to 1. These checks cover the sampled palette pairs only.

`w95_observe` delivers borrowed interaction snapshots and effective styles. Copy synchronously without submitting widgets. `w95_describe_next` sets the kind, name, value and description for the next interaction. Basic controls infer some names and values. Password editors suppress automatic value reporting. Exclude sensitive data from explicit descriptions. Backend code can translate snapshots into platform objects. The callback has no native accessibility tree, action bridge or tested screen-reader integration.

`w95_services` reports a capability mask. Use `w95_service_request` with a single service bit, `w95_monitor` with zero-based display indices and `w95_file_drop_callback` for borrowed paths. Use `w95_set_services` to install host callbacks. Unsupported operations return false. A successful asynchronous request indicates dispatch. Keep its target alive until completion, copy the returned path before returning and handle NULL for cancellation. Marshal worker results onto the UI thread. The clipboard remains on `w95_set_platform`. Opening files, notifications and tray services require host implementations. See [the adapter matrix](../README.md#backend-choices).

## Scheduling, memory and diagnostics

Call `w95_request_frame(ctx, deadline)` with an absolute timestamp in the same monotonic seconds as input time. Zero requests an immediate update on a nonnegative clock. The earliest request wins. Register outstanding future timers again after the earliest one expires. A frame consumes a due request. Layout changes and a newly applied style also invalidate. After presenting, inspect `w95_frame_delay(ctx, now)`. Negative means wait for input, zero means render again and positive means wait at most that many seconds. The host should also wake for input, resize, redraw, caret and tooltip deadlines. Use a platform wake event for asynchronous data, then update W95 on the UI thread. Keep rendering continuously for live views when appropriate. See the [GLFW wait loop](../demos/demo.c) and [Win32 timer integration](win32.md).

`w95_memory_used` covers storage tracked by the context. `w95_memory_limit(ctx, bytes)` refuses a limit below current usage. Zero restores unrestricted allocation. Growth can briefly need both old and new storage. Treat errors as allocation failures and check `w95_error` before the next frame. Independently allocated models, application buffers, temporary external allocations, stacks and graphics driver storage require their own budgets. Supply the desired allocator to each separately owned model.

For deterministic input, allocate an array of `s_w95_recorded_frame` and initialize an `s_w95_recording` with its address and capacity. Record each input snapshot **before** widget submission with `w95_record_frame`. Start from the same model and context state, reset `position` to zero, then call `w95_replay_frame` in a loop. Each successful replay begins one frame. Submit the same widgets and call `w95_end_frame`. Recordings include logical dimensions, input, focus loss and time. They are in-memory snapshots. Reproduce external events, clipboard, model, DPI and backend state separately.

With `W95_DIAGNOSTICS`, set a zeroed `s_w95_widget_capture` with caller storage as the observer's user data and use `w95_capture_widget`. Reset counters per frame. Duplicate detection scans earlier captured entries, so cap the sample. Select a widget ID and provide style storage to copy its effective style. `w95_inspection_overlay` outlines its bounds, container and clip. The Lab captures interactions outside its own window. Composite controls can generate several entries, while noninteractive paint may generate none. Parent IDs describe layout scope. Dock model relationships and complete style provenance stay in the application.

`w95_frame_stats` describes the preceding complete frame. Feed host-measured positive milliseconds to `w95_frame_sample` with a sampling interval in frames. The last 120 accepted values supply the mean, extrema and nearest-rank percentiles. `w95_frame_csv` returns the required byte count excluding the terminator. Supply a larger output buffer. Columns are frame milliseconds, commands, vertices, triangles, interactions, windows, allocations, live bytes, peak bytes, scene faces, rejected faces and scene cache hits. The demo separates GUI submission and backend calls. GPU completion, driver memory and detailed per-widget timings are unavailable.
