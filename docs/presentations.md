# Detachable MDI windows

[Try the demo](https://unix-based-system.github.io/W95/?surfaces) · [API reference](../API.md#detachable-windows) · [Showcase code](../demos/demo_surfaces.h) · [Validation and costs](#validation-and-costs)

In **Window → Presentation surfaces**, pop out **Live waveform** and **Spindle model**. Leave **Signal inspector** on the main desktop and change a gain. Move or maximize each external window using its system decorations. Switch themes, zoom the plot, edit a document or select a spreadsheet cell. Use the small return arrow in the W95 caption to bring a view back. **Ctrl+Shift+F8** toggles the active view. Right-clicking its W95 caption offers the same action.

![X11 demo with the main inspector, a detached model and an independently resizable plot](surfaces.png)

The demo lists each managed view under **Window → Activate**, with separate **Pop out** and **Reattach** lists. The inspector reports logical sizes, scale, framebuffer size, window ID and a monitor hint when available. It can bring a view forward, recover a misplaced window, close a view, restore defaults or save and restore an in-memory workspace. **Open example** explicitly selects a sample page in a gallery. **Bring forward** preserves its current page. The screenshot uses a single virtual X11 desktop.

## Integration

For an application already using the combined GLFW adapter, initialize the adapter with the main context current. Check for failure as usual. These settings then enable a window identified by its full title.

```c
w95_enable_detaching(ctx, true);
w95_window_set_detachable(ctx, "Scope##line1", true);
w95_detach_shortcut(ctx, (s_w95_shortcut){
    .assigned = true, .key = W95_KEY_F8, .ctrl = true, .shift = true
});
```

Alternatively, keep the global opt-in and add `W95_WINDOW_DETACHABLE` to the flags in `w95_begin_window`. The explicit title setting takes precedence over that flag. A backend without external-window support keeps the existing chrome. Modal dialogs cannot detach. Ordinary popups, tooltip overlays and menus follow their parent.

Keep the data model and its clock in the host. A simulation should continue even when a minimized or hidden window skips its UI body. The following is one iteration of a desktop loop. The host owns `window`, `backend`, `ctx`, `open` and the editable `char notes[256]`.

```c
glfwPollEvents();
w95_glfw_begin_scaled(backend, 0.0f);
s_w95_rect desktop = w95_client_rect(ctx);
w95_fill(ctx, desktop, w95_style(ctx)->desktop);
w95_workspace(ctx, desktop);

if(w95_begin_window(ctx, "Scope##line1", (s_w95_rect){12, 32, 460, 310}, &open, W95_WINDOW_DEFAULT)){
    w95_edit(ctx, "Notes", notes, sizeof(notes), true);
    w95_end_window(ctx);
}

w95_end_frame(ctx);
w95_glfw_render(backend);
glfwSwapBuffers(window);
```

Keep calling begin and render while children exist, even if the primary window is minimized. An event-driven desktop loop can wait when idle. Schedule another frame while `w95_layout_pending(ctx)` is true and wake for tooltips or application animation. The [demo loop](../demos/demo.c) illustrates this. Use `w95_window_detach`, `w95_window_attach` and `w95_window_attach_all` from command handlers. True means a request was accepted. Check the actual state on the following frame or register `w95_presentation_callback` for success, failure and loss. Display a warning on `W95_WINDOW_DETACH_FAILED` so users can retry.

## What changes during a frame

Originally one W95 context owned a single desktop rectangle, input sample, vertex array, index array and command list. Child windows shared that desktop. The MDI manager used per-title placement, ordering, focus history and scroll positions. Overlay layers allowed menus and tips to escape a window’s client clip. The existing scientific surface callbacks manage pixel textures. They serve a different purpose from a presentation backend.

The new design keeps one logical slot per title and a single application frame. A detached slot owns an additional presentation descriptor, an input sample and reusable draw buffers. A backend-specific handle identifies the host resources for that descriptor. No second application or widget tree runs.

1. After platform event polling, the combined adapter samples the main window. At frame start the core processes queued requests and samples the children. A new title needs one previous submission to establish its caption, permissions and size. Creation failure leaves the existing slot attached.
2. The focused native input drives click history, navigation and popup dismissal. Focus and capture are shared across the application. Each logical window remembers its most recent eligible control. Changing native focus cancels transient capture and dismisses overlays without synthesizing a click. Modals block other views. A programmatic raise across surfaces completes when the platform grants focus.
3. Beginning a detached window switches the logical desktop bounds, clip, cursor, input, pixel scale and draw buffers. The same ID stack and widget storage continue to be used. The main view and other children receive inactive input while that child owns focus. Read `w95_input`, `w95_window_client` and `w95_pixel_scale` inside the window scope to get its local values.
4. Ending it orders the local commands, including popup and tooltip layers, and restores the main target. Frame end establishes final MDI ordering and retires omitted children. Hiding a window by clearing its open flag works the same way. A window reported hidden, minimized or zero-sized still has a logical slot. Its body and presentation are skipped until drawable.
5. The combined adapter presents changed children and renders the main list. The host swaps only the main window. Rendering never calls the application’s window body again.

Use `w95_detach_tooltips` to change the borrowed labels. A `W95_SKIN_WINDOW_BUTTON` painter receives values 4 and 5 for pop out and return. Decline an unfamiliar value to keep the default scalable arrow and frame. W95 keeps ownership of interaction, clipping and layout. [Chrome contract](theme-typography.md#chrome-and-skin-boundaries)

## Close policy and saved workspaces

Closing a native child normally returns its content to the previous MDI rectangle. Reattachment keeps maximized state in the MDI workspace separate from native maximization. An unreachable restored caption is brought back into reach. A closed or hidden logical window is no longer submitted and its external resources are retired. Closing the main application releases the remaining children.

Use `w95_window_set_external_close(ctx, title, W95_EXTERNAL_CLOSE, NULL, NULL)` to clear the normal open flag on a closable window. For unsaved work, register a decision callback and let normal application code submit a confirmation prompt. The application can keep its document state across the decision.

```c
typedef struct{
    bool dirty;
    bool ask_to_close;
} s_document;

/*========================================================================*/

static e_w95_external_close document_close(void *user, s_w95_id id){
    s_document *doc = user;
    (void)id;

    if(doc->dirty){
        doc->ask_to_close = true;
        return W95_EXTERNAL_CANCEL;
    }

    return W95_EXTERNAL_CLOSE;
}
```

Register with `w95_window_set_external_close(ctx, title, W95_EXTERNAL_REATTACH, document_close, &doc)`. If the user confirms, clear the application’s open flag. On cancellation leave it set. Keep the document alive across both paths. Browsers can report a popup closed only after the fact. Cancellation there preserves the logical document by returning it to the main workspace.

The previous placement and docking APIs use application-owned snapshots. Existing `s_w95_window_placement` and `s_w95_dock_layout` layouts and calls are unchanged. A floating dock panel keeps its existing title and MDI placement. The host stores dock regions, tab order, hidden flags, selections and split positions alongside its view records. Restore the [dock layout](arrangement.md#docking-api) against the same panel list. Directly detaching an individual docked tab requires first moving it to `W95_DOCK_FLOAT`. A host containing tabs and splitters can itself detach as one window.

For session storage, pair `w95_window_save` with `w95_window_restore`. For a file, export one fixed-size byte record per full title. Save the user’s open flag separately and enable eligible titles before restoring. Old workspaces with only MDI placement can still call `w95_window_set_placement`. If a record is absent or invalid, use the application's existing defaults.

```c
uint8_t record[W95_WINDOW_RECORD_SIZE];

if(w95_window_export(ctx, "Scope##line1", record, sizeof(record))){
    fwrite(record, 1, sizeof(record), output);
}
```

When loading, check that `fread` returned a full record before calling `w95_window_import(ctx, "Scope##line1", record, sizeof(record))`. The versioned record stores the logical ID, MDI normal bounds and minimized/maximized flags, external state, normal native bounds, position validity, monitor hint, native maximization and scale information. It contains no callbacks, native handles or application payloads. Validate file I/O separately. Loading requests an external window only if the stored state was detached. The backend may reject creation and fall back to the attached view. On the web, offer a user action for each saved popup.

## Native GLFW and OpenGL

Use GLFW 3.3 or later and desktop OpenGL 3.3. Keep the main GL context current for setup, texture operations, the frame and shutdown. Poll events, create and destroy windows and render on the GLFW main thread. Retain compatible window creation hints, including the GL profile and any platform application ID or window class. The adapter leaves these hints under host control. The window manager decides taskbar grouping, decorations, activation and monitor-specific maximization.

The adapter creates each decorated, resizable GLFW window with the main window as the [context sharing argument](https://www.glfw.org/docs/latest/context_guide.html#context_sharing). Font textures, dynamic glyph pages, the icon atlas, uploaded images, application textures, shader program, samplers and streaming buffers share the main renderer’s resources. Each context gets its own vertex array and uses its own default framebuffer. Shared-resource updates and draw submission are ordered with flushed GPU fences and server-side waits. A failed fence allocation falls back to finishing the producer. On return the main context is current.

Free application textures after their last submission. Call `w95_glfw_destroy(backend)` before `w95_destroy(ctx)`, then destroy the main GLFW window and terminate GLFW. The adapter removes child callback registrations, deletes each local vertex array with the owning context current and destroys the child before releasing shared renderer objects. The borrowed `w95_glfw_window` handle expires when its presentation ends.

### Moving across monitors

The descriptor separates logical GUI size, window-system bounds and physical framebuffer size. The desktop adapter samples content scale and framebuffer size per window. Passing zero to `w95_glfw_begin_scaled` follows platform scaling. An explicit main pixel scale is converted to relative zoom and applied to each display’s content scale. Pointer coordinates go through the native-to-framebuffer ratio and pixel scale. A density change regenerates geometry and glyphs at the destination scale. Some EGL drawables require one additional swap to settle after a resize.

Where global positioning is available, the adapter prefers a saved monitor name hash and otherwise looks for the greatest overlap with current work areas. Identical names are ambiguous. It accommodates negative desktop coordinates and centers inaccessible bounds on a usable display. Use **Recover off-screen windows** if the platform rearranges screens. Wayland keeps position under compositor control. Its GLFW backend also has [limitations on tracking and restoring iconified windows](https://www.glfw.org/docs/latest/window_guide.html#window_iconify).

Optional `w95_detach_on_drop(ctx, true)` handles release outside the main client where coordinates can be converted. The main window keeps capture until release. A focus outline marks the boundary and the original MDI position is retained. The demo exposes **Window → Detach on drop outside main window**. Moving a system title bar into the workspace does not automatically reattach a view. GLFW provides no portable cross-window native drag continuation or drop-target protocol for that gesture. Use the client arrow, menu or shortcut.

## Browser presentation

The Emscripten adapter uses the existing GLFW port, WebGL 2 and a single WebAssembly instance. Each [window.open](https://developer.mozilla.org/en-US/docs/Web/API/Window/open) request is processed at a frame boundary while the initiating gesture still has transient activation. A browser can block the popup, open a tab or deny sizing. One user gesture may authorize only one window. The demo explains the fallback and allows a retry.

The popup is an initially same-origin blank document containing one focusable canvas. The opener reference is cleared. The parent holds direct references, checks document identity and access, and samples keyboard, text, wheel, pointer, modifier, focus and size data. Popup navigation, a disconnected canvas or loss of access retires that presentation. No messages from arbitrary origins, second runtime, worker, shared memory or cross-origin isolation are required. The demo also forwards clipboard events and opens local file pickers in the active document.

An independent WebGL context per popup would require replication and retirement of user textures and dynamic atlases. A worker or OffscreenCanvas design would change ownership of the existing main-thread context. Instead, the original renderer draws changed children at their own pixel size into a reusable color target. With an ordinary non-multisampled default framebuffer, it stages tiles through the parent canvas, copies them using `drawImage` and restores the parent's color buffer. This supports a popup larger than the parent without an application-side pixel copy. A multisampled or unavailable staging buffer uses a slower pixel readback path. Each child tracks its own canvas density and dimensions. Last-child teardown releases the shared temporary targets.

Parent navigation closes script-owned popups where allowed. Loss of the main WebGL context closes them and the demo offers a restart. Unsaved changes require host persistence across a full restart. Background throttling or suspension of the parent can slow or pause child updates. W95 does not request [Window Management API](https://developer.mozilla.org/en-US/docs/Web/API/Window_Management_API) permission. Users may place browser windows manually where permitted. The browser backend advertises neither monitor enumeration nor desktop positioning.

## Custom presentation backends

The standalone input and renderer adapters remain usable independently. A minimal framebuffer host can leave the presentation backend unset. For an external host, call `w95_set_presentation_backend` between frames and pass a descriptor with `W95_BACKEND_EXTERNAL_WINDOWS` and the supported flags. See [the portable test backend](../tests/presentations.c) for a complete example.

- `create` receives a stable descriptor with ID, borrowed visible title, logical min/max sizes and a requested normal placement. Set `handle` to backend-owned storage. On failure release partial resources and return false. A zero placement scale denotes initial logical size. A negative scale requests an explicit native size. A positive scale denotes saved native units per logical pixel.
- `poll` runs once per child at frame start, including immediately after creation. Handle `W95_PRESENT_RAISE`, `W95_PRESENT_PLACE` and `W95_PRESENT_RECOVER`. Supply fresh logical input, visibility, focus, logical and framebuffer dimensions, pixel scale and observed placement. Preserve normal bounds while maximized. Mark exposure with `redraw`, closure with `close_requested` and permanent loss by returning false.
- `present` receives a borrowed local draw list. Update cursor state and draw and swap when `redraw` is set. Keep texture handles meaningful for all targets. A custom host calls `w95_presentations_render` once after `w95_end_frame` in addition to presenting `w95_draw_data`. The combined GLFW adapter already does this.
- `destroy` releases the resources for each successful create, including after a lost connection. Honor `focus_main` where allowed. Optional callbacks `focus_main` and `desktop_point` support raising a main dialog and mapping a logical drag position to a native desktop point. Backend replacement, removal and shutdown must happen between frames.

## Validation and costs

`make test-presentations` covers the portable model, selection through detachment, multiple inputs, capture cancellation, keyboard and context actions, hover tips, modal blocking, scrollable client clipping, drag-out, nested docking, failure, close decisions and record validation. `make test-glfw-presentations` opens real native windows. It checks texture and glyph pixels, callbacks, activation where supported, bounds, resizing, close, teardown and allocator balance. `make surfaces-smoke` moves ten simultaneous views through a theme change and saved-layout round trip, checking editor content, spreadsheet selection, plot range, signal gain and camera state.

The desktop benchmark uses [one source](../tests/glfw_presentations.c) with three logical windows. It samples 100 warmed frames per case. The table gives medians of three alternating runs in milliseconds per frame, GCC 15.2, C99, `-O2`, GLFW 3.4, Xvfb 1600×1000, Metacity and Mesa llvmpipe with two worker threads. Swap interval was zero on all targets for measurement. The baseline uses header `4688a3b` and `-DW95_BENCH_SINGLE` to exclude calls to the new API. UI includes platform sampling. Submission excludes time inside the swap calls. These CPU measurements include driver overhead. GPU completion was not timed.

| Workload | UI | GL submission | Swaps | Swaps per 100 frames |
| --- | ---: | ---: | ---: | ---: |
| Baseline attached, stationary | 0.985 | 0.742 | 1.654 | 100 |
| Current attached, stationary | 0.938 | 0.580 | 1.507 | 100 |
| Two detached, stationary | 1.405 | 0.225 | 0.723 | 100 |
| Baseline attached, moving | 0.893 | 0.621 | 1.644 | 100 |
| Current attached, moving | 0.759 | 0.748 | 1.522 | 100 |
| Two detached, moving | 1.428 | 0.683 | 1.877 | 300 |

No timed case made a warm W95 allocator call. `make bench-ui` also produced the same MDI geometry on both headers, with 48 commands, 7,488 vertices and 11,232 indices. In one paired run the MDI workload took 99.54 µs before and 99.71 µs after. These short runs vary with machine load.

Applications still generate one immediate-mode submission per visible view. The core compares draw signatures and tracks texture updates, exposure and size changes. Unchanged children skip GL submission and swapping. Call `w95_presentations_invalidate` when changing the pixels of a host texture in place. Child swap interval zero leaves pacing with the main application and avoids deliberately waiting for several vertical blanks in sequence. Drivers can override this. Measure the actual display configuration for expensive scenes and use data revision keys and the existing [scene caches](performance.md).

### Coverage and limits

- Linux X11 used Xvfb and Metacity. Native title controls, menu and keyboard operations, focus changes, drag cancellation, minimize, maximize, failed creation, shared graphics, plot export and teardown were exercised. Tests also ran under AddressSanitizer and UndefinedBehaviorSanitizer.
- Linux Wayland used nested Weston with virtual outputs. Moving a 240×175 logical child between 1× and 2× changed its framebuffer between 240×175 and 480×350. Removing a virtual output exercised compositor relocation and repaint. Framebuffer captures verified application texture and dynamic glyph pixels.
- The [browser smoke test](../tests/web_smoke.py) ran with Emscripten 4.0.22, headless Chrome 159 and SwiftShader. It exercised two popups, simulated blocking, selected tabs and edited text, clipboard, closure, a 1.5× emulated density change to an 1800×1200 canvas, parent navigation and simulated WebGL loss. Separate checks covered popup file selection, PNG export and the multisampled readback path.
- Windows, macOS, physical multiple monitors, mixed hardware refresh rates, hardware GPU drivers, Firefox and Safari were not tested. No automatic discovery of browser screens, native title-bar injection or cross-window drag-in is provided.
