# Focus and input routing review

[API and shortcuts](../README.md#focus-and-keyboard-navigation) · [Frame timing](../API.md#focus-and-capture) · [Interactive form](https://unix-based-system.github.io/W95/?focus) · [Classic](widgets/focus.png) · [Dark](widgets/focus-dark.png)

## What changed

The starting revision, `e3f6a3d`, already had scoped widget IDs, duplicate label counters, MDI stacking, active title colors, clipping, basic Tab traversal and pointer capture. Many controls already drew dotted rectangles or selection highlights. Menus handled mnemonics, and editors, value controls and views had their own keyboard commands.

The gaps appeared when those features interacted. Moving between windows could lose the last editor. A hidden or disabled control could still have a stored ID. A drag and a keyboard target could compete with controls in another surface. The host adapter synthesized releases on focus loss, which could commit a click. A single selection highlight could also obscure which control would receive the next key.

The context now records the keyboard target and its owner separately from the captured pointer ID, owner and button. Hover is a hit test. Capture lasts through a drag. Selection, checked state and read-only permissions stay in the application or widget model. Shared interaction code registers eligible targets and routes input. Individual controls retain commands that depend on their data, such as selecting a row or rotating a camera.

## Coverage

| Area | Behavior reviewed | Representative checks |
| --- | --- | --- |
| Desktop, MDI, floating panels and dialogs | Raise on press, preserve stacking while dragging, restore the previous child, cycle visible windows and isolate the top modal. | [Windows](../tests/windows.c), [focus hierarchy](../tests/focus.c), [docking](../tests/arrangement.c) |
| Grids, groups, tabs, splitters and scrolling | Nested submission order, explicit priority, one tab-strip stop, page recall, clipping and revealing a distant child in two scroll panels. | [Navigation](../tests/navigation.c), [arrangement](../tests/arrangement.c), [focus](../tests/focus.c) |
| Buttons, toggles, checkboxes, radios, toolbars and links | Focusable actions use the central press and release rules. Button defaults, cancellation, radio arrows and mnemonics have separate keyboard paths. | [Widgets](../tests/widgets.c), [commands](../tests/commands.c), [dialogs](../tests/dialog_controls.c) |
| Text, password, multiline, code, numeric and shortcut editors | Limit editing and caret display to the active editor, protect editing chords, allow read-only navigation and prevent replay when focus changes midway through a frame. | [Editors](../tests/editors.c), [code editor](../tests/code_editor.c), [focus transfer](../tests/focus.c) |
| Sliders, dials, spinboxes, standalone scrollbars and color channels | Keyboard adjustment follows the focused control or thumb. Embedded scrollbars share the enclosing view’s keyboard commands. | [Value controls](../tests/value_controls.c), [ranges](../tests/meters.c), [widgets](../tests/widgets.c) |
| Menus, combos, suggestions, search and date pickers | Popups restrict input and restore the opener. Tab leaves a dropdown list, Enter accepts a choice, and Escape dismisses the active layer first. | [Extended controls](../tests/extended_controls.c), [focus commands and combos](../tests/focus.c), [dialogs](../tests/dialog_controls.c) |
| Lists, trees, icons, logs and property views | Distinguish the navigation cursor from the selection and keep the active item visible. | [Views](../tests/views.c), [hierarchy](../tests/hierarchy.c), [logs](../tests/logs.c), [properties](../tests/properties.c) |
| Callback tables and spreadsheets | Preserve independent callback data, route scroll and range selection, respect edit permissions and give an inline editor first use of Escape. | [Tables](../tests/widgets.c), [sheet interaction](../tests/sheet_view.c), [sheet edits](../tests/sheet_edit.c) |
| 2D plots, subplots, 3D scenes and node canvases | Separate keyboard navigation from hover and selection. Prioritize handles and embedded controls, retain the initiating button and cancel on blur. | [Plot pairs and handles](../tests/plot_engine.c), [subplots](../tests/plot_layout.c), [scenes](../tests/scene3.c), [nodes](../tests/nodes.c) |
| Platform integration | A lost host focus cancels input. A native GLFW loss and regain within one poll still produces a cancellation frame. Detaching restores the host callback. | [Public input snapshots](../tests/focus.c), [headless GLFW](../tests/glfw_focus.c) |

## Reproduce the checks

```sh
make BUILD=build/strict CFLAGS='-O2 -Werror' all test test-gl bench-ui
make BUILD=build/strict smoke widgets-smoke gallery-smoke nodes-smoke
build/strict/demo --focus --smoke
build/strict/demo --focus --dark --scale 2 --smoke
make test-optional test-image-config test-image-interop
make test-glfw-focus
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 \
    make BUILD=build/san CFLAGS='-O0 -g -Werror -fno-omit-frame-pointer -fno-pie -no-pie -fsanitize=address,undefined' test
```

The optional GLFW check uses the null platform in GLFW 3.4. The core suite has no GLFW dependency. The desktop demo needs a display. The timed UI benchmark checks allocation behavior after warm-up. The focus list retains capacity for previously submitted controls, and per-page recall uses existing scoped state. Traversal scans the list when needed and does no per-frame sort of tab priorities.

Both MinGW-w64 targets compiled the core to Windows objects with GCC 13. The existing geometry and 3D formatting calls use C99 `%zu`. On this toolchain, enabling MinGW ANSI stdio and using `-fno-builtin-snprintf` avoids a legacy format diagnostic also reproduced on the starting revision. Windows execution was outside these checks.

## Integration limits

- Tab starts from the previous registration list. A newly hidden destination can require a second paint. Submit a new modal early if it must intercept input immediately. W95 cannot retract an action already returned to the application.
- Give repeated controls stable scopes when their relative order can change. Unique full window titles identify MDI windows. Virtualized views must reveal items whose controls have yet to be submitted.
- Only one popup surface is active at a time, with a submenu stack. Focus history restores one previous target. Windows and tab pages retain their own last child separately.
- Host-drawn viewports must paint their own focus indicator. Custom backends must send `input.unfocused` during host focus loss. Rebuild consumers when updating the public input structure.
