# Docking and splitters

The layout functions use logical pixels and desktop coordinates, the coordinate system returned by `w95_client_rect`. A splitter returns a handle for each pane. A dockspace puts selected panel callbacks inside those containers. Detached panels run the same callback inside the existing MDI window manager.

## Multi-pane splitters

```c
const s_w95_split_pane panes[] = {
    {.pixels = 120, .minimum = 64, .maximum = 240, .collapsible = true},
    {.weight = 2, .minimum = 48},
    {.weight = 1, .minimum = 32}
};
s_w95_split_position positions[3] = {0};
```

Keep `positions` in application state between frames. Submit the split before its children.

```c
s_w95_split_region regions[3];
w95_splitter_regions(ctx, "inspector", true, 5, false, panes, positions, 3, regions);

if(w95_split_region_begin(ctx, "properties", regions[0], 4)){
    w95_label(ctx, "Properties");
    w95_end_container(ctx);
}
```

To nest splitters, open a returned pane with `w95_split_region_begin` and submit the second splitter inside it. The same calls work inside a tab, dock callback, scroll panel, ordinary container or MDI client.

### Pane descriptors and saved positions

| Type and member | Meaning |
| --- | --- |
| `s_w95_split_pane.pixels` | Preferred pixel size, or zero to share surplus in proportion to weight. |
| `weight` | Relative share of surplus. Zero means one. |
| `minimum`, `maximum` | Nonnegative size limits along the split axis. A zero maximum is unbounded. |
| `collapsible` | Permits a zero-sized pane in addition to its ordinary limits. Drag its handle toward its neighbor or use Home/End. The handle remains accessible for expansion. |
| `locked` | Prevents manual dragging of either adjacent separator. The layout still fits the enclosing rectangle. |
| `s_w95_split_position.set`, `pixels` | A set position overrides the default pixel preference with a nonnegative pixel size. |
| `collapsed` | Requests zero size for a collapsible pane. |

The allocation first reserves the separator space and pane minima. It applies pixel preferences, divides surplus among unset proportional panes by weight, then distributes any remaining space to panes with room. If requested pixel sizes exceed the available space, panes shrink toward their minima. If even the minima cannot fit, they shrink proportionally. When all panes reach their maxima, space can remain after the last pane. The solver uses caller-supplied output storage and performs no allocation.

| Function | Parameters and result |
| --- | --- |
| `w95_split_measure(rect, vertical, thickness, panes, positions, count, bounds)` | Computes geometry without input or drawing. True `vertical` gives side-by-side panes, false gives stacked panes. `thickness` is a positive separator size. Supply at least one descriptor and one output rectangle per pane. A null positions array uses all defaults. Returns true on success. Invalid sizes, limits or positions return false. |
| `w95_splitter_regions(ctx, label, vertical, thickness, deferred, panes, positions, count, regions)` | Fills an array of pane handles and submits the separators. Pass a unique scoped label and writable positions. Returns true when the user changes positions or restores defaults. False also covers invalid input. `deferred` draws a proposed divider and commits on release. Otherwise dragging resizes live. |
| `w95_splitter(ctx, label, vertical, first_size, min_first, min_second, first, second)` | The existing two-pane API uses the same divider capture, cursor, keyboard input and painting. Its five-pixel divider and caller-managed first-pane size retain their original semantics. |

Tab focuses a separator. Arrow keys move it one pixel and Shift moves it eight pixels. Home/End choose an extreme. Double-clicking an advanced splitter handle restores the defaults for all its panes. A drag retains capture outside the initial rectangle.

Read a pane’s assigned rectangle with `w95_split_region_bounds(ctx, regions[i])`. Open the pane from the client that submitted its splitter, in the same frame. Set an override or collapse flag in `positions[i]` before the next submission to change the split programmatically. Copy the complete positions array to save the current preferences and copy it back to restore. Persist the three named position fields against stable pane IDs when writing an application file. Zeroing the array restores the original defaults. The application owns the descriptors, positions and output handle array. Keep the output array separate from the input arrays.

## Docking

Declare panel descriptions in stable index order. Each title also identifies the panel's floating MDI window. Titles must be unique within the application. A `##suffix` distinguishes identical visible captions. Every dockspace label must be unique in its GUI context. A panel callback receives the original panel index even after tab reordering.

```c
static const s_w95_dock_panel panels[] = {
    {.title = "Files##project", .initial = W95_DOCK_LEFT, .min_w = 96},
    {.title = "Editor##project", .initial = W95_DOCK_CENTER},
    {.title = "Output##project", .initial = W95_DOCK_BOTTOM, .min_h = 48}
};
```

Initialize a persistent `s_w95_dock_layout layout` once with `w95_dock_init(&layout, panels, 3)`. Submit its two drawing passes per frame.

```c
if(w95_begin_window(ctx, "Workbench", initial, &open, W95_WINDOW_DEFAULT)){
    w95_dockspace(ctx, "workbench panels", panels, 3, &layout, draw_panel, user);
    w95_end_window(ctx);
}

w95_dock_floats(ctx, "workbench panels", panels, 3, &layout, draw_panel, user);
```

The host may also be on the desktop, inside a tab or in another layout. The floating pass runs after leaving the parent window, at desktop scope. It submits regular MDI children and completes drag operations after all five dock regions have supplied their hit rectangles. Submit the floating pass even when every panel is docked. A skipped host suppresses its floating pass for that frame.

### Dock regions and restrictions

`e_w95_dock_region` includes `W95_DOCK_CENTER`, `W95_DOCK_TOP`, `W95_DOCK_BOTTOM`, `W95_DOCK_LEFT`, `W95_DOCK_RIGHT`, and `W95_DOCK_FLOAT`. The top and bottom take horizontal bands. The remaining strip holds the left, center and right groups. Each docked group has one selected tab. Each detached panel has its own MDI surface. The five regions of one dockspace form compatible drop destinations. Independently registered dockspaces keep separate panel sets. Docked groups reuse the normal tab strip, including tab overflow, close controls, keyboard focus and content clipping.

| Panel flag | Effect on user interaction |
| --- | --- |
| `W95_DOCK_NO_MOVE` | Disables dragging this tab or its floating title bar. |
| `W95_DOCK_NO_RESIZE` | Disables user resizing of a floating window or a handle adjacent to the selected dock panel. |
| `W95_DOCK_NO_CLOSE` | Omits the tab or floating-window close control. |
| `W95_DOCK_NO_FLOAT` | Prevents detaching the panel. |
| `W95_DOCK_NO_DOCK` | Prevents dropping the panel into a different dock region. Reordering within its existing region remains available. |

Drag a tab to the first or second half of another tab to insert before or after it. Drop on a group body to append. The host edges expose targets for empty regions. Dropping outside the host detaches a panel. Holding Ctrl forces a floating drop anywhere. Drag a floating window by its title bar to dock it. Escape cancels a pending tab transfer. Pointer capture, modal window and popup routing, and the MDI z-order apply during the drag. The current drop target uses the GUI selection color.

### Panel and layout data

| Type and member | Meaning |
| --- | --- |
| `s_w95_dock_panel.title` | Borrowed null-terminated caption and stable MDI identity. |
| `initial` | Initial region applied by `w95_dock_init`. |
| `flags` | Bitwise combination of the five restrictions above. Zero permits all operations. |
| `allowed_regions` | Mask of permitted destination regions, e.g. `(1u << W95_DOCK_LEFT) \| (1u << W95_DOCK_RIGHT)`. Zero permits all docked regions. `W95_DOCK_NO_FLOAT` controls detachment separately. |
| `min_w`, `min_h`, `max_w`, `max_h` | Nonnegative outer panel size limits in logical pixels. Zero maxima have no upper limit. The enclosing viewport takes priority when too small. Floating frames reserve enough room for frame chrome. |
| `s_w95_dock_layout.count` | Registered panel count in the range 0 through `W95_DOCK_CAPACITY` (32 inclusive). |
| `order` | Permutation of registered panel indices. Filtering this sequence by region yields the tab order. |
| `region`, `hidden` | Per-panel placement and visibility. Set hidden to false to reopen a closed panel. |
| `floating` | Per-panel `s_w95_window_placement`, including bounds and minimized/maximized flags. Synced with MDI while floating. |
| `selected` | Current panel index per docked region, or −1. An invalidated selection falls back to the first visible tab in that region. |
| `edge` | Saved split position for each of the four edge bands. The center fills the remainder. |
| `w95_dock_draw_fn` | `void (s_w95 *ctx, int panel, void *user)`. Submit ordinary widgets for the indicated panel in its current content layout. The callback runs synchronously. The caller owns all model and callback data. |

### Docking API

| Function | Parameters and result |
| --- | --- |
| `w95_dock_init(layout, panels, count)` | Initializes caller-supplied layout storage from descriptors. Returns false for invalid dimensions, count, title or duplicate identity. Failure preserves the previous layout. A null panels pointer is permitted for an empty layout. |
| `w95_dock_restore(layout, saved, count)` | Validates and copies a saved layout for that registered count. Returns false and preserves the destination for an invalid index, region, permutation, size, selected index or count. The caller associates the snapshot with the same stable list of panel identities. |
| `w95_dock_move(layout, panel, region, before)` | Moves a registered panel programmatically. Pass the original index of a destination tab to insert before it, or −1 to append. Sets the moved visible panel active in its new dock region. Returns true on success, including moving before itself. Invalid indices, regions and destination anchors leave the layout untouched. This administrative operation can restore a placement regardless of interactive restrictions. |
| `w95_dockspace(ctx, label, panels, count, layout, draw, user)` | Draws the host in the next layout slot. Borrows descriptions, layout and optional callback data. Calls `draw` for each selected visible docked panel. A null callback draws empty panels. Returns void. |
| `w95_dock_floats(ctx, label, panels, count, layout, draw, user)` | Submits floating panels and completes the matching host's pending drag. Use the same context, label, descriptions and layout as the host. Returns void. |

Save with `s_w95_dock_layout saved = layout;` and restore with `w95_dock_restore(&layout, &saved, count)`. Snapshots contain no pointers or transient input state. For cross-version or cross-platform files, serialize the named fields and a version plus the application's panel IDs. The core leaves file I/O and application schema migrations to the host. Docking view state and ordinary widget input state are owned by the GUI context and released at destruction. Limits on simultaneously submitted MDI windows apply to floating panels.

A floating MDI panel can use [external presentation](presentations.md). Enable it with `w95_window_set_detachable(ctx, panels[i].title, true)` and continue calling `w95_dockspace` and `w95_dock_floats` in their usual order. The panel retains its `W95_DOCK_FLOAT` region and previous MDI bounds. A detached host can reorder its own tabs. Floating a tab from that host creates an MDI panel in the main workspace on the next frame. Move panels between native windows through explicit placement and docking commands. Save the window record alongside the owning layout.

The Widget Gallery's docking example combines the multi-column project tree, source editor and a movable tab with nested splitters. Its save/restore buttons preserve both the docking layout and the nested splitter positions.
