# Win32 and GDI

[demo_win32.c](../demos/demo_win32.c) is a standalone resizable native desktop example. It uses the portable W95 software renderer and presents a top-down 32-bit BGRA frame with GDI. No OpenGL context, GLFW, SDL or GPU driver is required. The adapter is optional and isolated in [backends/w95_win32.h](../backends/w95_win32.h).

## Build

Run from the root using MinGW-w64. The sample enables per-monitor awareness through Shcore and targets Windows 8.1 or later.

```sh
mkdir -p build
x86_64-w64-mingw32-gcc -std=c99 -O2 -Wall -Wextra -Wpedantic \
    demos/demo_win32.c -mwindows -lgdi32 -luser32 -lshell32 -lshcore -lm \
    -o build/demo-win32.exe
```

Substitute `i686-w64-mingw32-gcc` for a 32-bit executable or the equivalent native MinGW-w64 GCC. Run the executable on Windows. The `--smoke` argument requests a resize and exits after four frames. A nonzero exit indicates startup, frame or message-loop failure. For manual checks, edit or paste text, drag the level slider, drop a file, resize, move between monitors, switch themes, toggle antialiasing and start or stop animation. Dropping a file displays its path and does not open it.

## Integrating an existing Unicode window

```c
#define W95_SOFTWARE
#define W95_IMPLEMENTATION
#include "w95.h"
#define W95_WIN32_IMPLEMENTATION
#define W95_WIN32_PER_MONITOR
#include "backends/w95_win32.h"
```

Define each implementation switch in just one C translation unit. Keep `W95_SOFTWARE` and core configuration consistent across the program. The adapter uses the public W95 interface and can compile separately from the core. Per-monitor mode calls `GetDpiForMonitor` and needs `-lshcore`. The process is responsible for a suitable DPI-awareness manifest or startup call. For system DPI only, omit `W95_WIN32_PER_MONITOR`, the sample's `SetProcessDpiAwareness` call and Shcore linkage.

1. Create a dedicated W95 context and a Unicode HWND. Attach once with `w95_win32_attach(window, ctx, draw, user)` before showing the window. Keep the returned handle alive until detach. A null result indicates failure. Set the application's file-drop callback with `w95_file_drop_callback` if needed.
2. Forward messages from the window procedure to `w95_win32_event(host, message, wparam, lparam, &result)`. Return that result when handled. Otherwise use the application's handler or `DefWindowProcW`. Call `TranslateMessage` before `DispatchMessageW`. A blocking `GetMessageW` loop is sufficient.
3. The adapter brackets `draw(ctx, user)` with frame begin and end inside `WM_PAINT`. Submit widgets directly in the callback. Use `w95_win32_renderer` for software textures. Defer destruction and operations opening nested message loops until after the callback returns. The sample posts window messages for close and theme changes.
4. Call `w95_win32_options(host, zoom, antialias)` for a user multiplier of 0.25–8 and optional software antialiasing. Combined scale is clamped to 0.25–8 and applied once. The adapter handles `WM_DPICHANGED` with the suggested window bounds. Repaint on external data changes using `InvalidateRect(window, NULL, FALSE)`. For timers during submission, use `w95_request_frame(ctx, w95_input(ctx)->time + delay)`. The adapter uses a one-shot window timer and stops scheduling while minimized. The timer ID is the adapter pointer converted to `UINT_PTR`. Timer resolution is subject to Windows scheduling and message load.
5. Check `w95_win32_failed(host)` for rendering, timer or allocation failures. Use `w95_error(ctx)` for core errors. Detach exactly once with `w95_win32_detach(host)` during window teardown before destroying the context. The caller owns the HWND and context. Attach installs the software surface renderer, clipboard callbacks and services on that context. Detach clears these bindings. Previous bindings are not saved.

## Capabilities and limits

The adapter handles three mouse buttons, capture cancellation, wheel accumulation, key edges and held keys, focus changes, cursor shapes, UTF-16 character messages converted to UTF-8, and the Unicode clipboard. It also exposes native file drops, monitor bounds and flash requests through the service API. `W95_NO_APPLICATION` omits those services and deadline scheduling while keeping mouse, keyboard, clipboard, painting and layout invalidation.

The host and its UI context belong to one thread. Keep callbacks synchronous and do not detach from inside them. A high-water framebuffer and the last clipboard read use the C runtime allocator independently of the context allocator. The context owns software renderer allocations. Each paint recomposites the whole frame. Windows clips presentation to the update region. This is a GDI presentation adapter, with no Direct3D acceleration, native IME composition overlay, accessibility bridge, native dialogs, tray, notifications or detached MDI surfaces. Use the existing application hooks for additional services.
