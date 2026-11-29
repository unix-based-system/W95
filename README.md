# w95

A single-header, immediate-mode GUI library written in C99. Each frame, the application submits windows and widgets to an explicit context. The core handles layout, input, focus, and window ordering, then emits clipped, textured triangles. The bundled GLFW and desktop OpenGL adapters can be enabled independently.

![Desktop Explorer showing My Computer, a file table, and Display Properties](docs/desktop.png)

## Build and run on Linux

The demo requires a C99 compiler, Make, pkg-config, GLFW 3.3 or newer, and desktop OpenGL 3.3. On Debian and Ubuntu the development packages are `libglfw3-dev` and `libgl-dev`. The GUI core builds with a C99 compiler and the standard C and math libraries.

```sh
make
make run
```

Run `build/demo --scale 2` for two physical pixels per logical pixel. The initial window is 960 × 652. The application can be resized, and its MDI workspace follows the client area.

## Explore the demo

- **My Computer** displays original pixel icons from a single texture atlas. Double-click Local Disk or Control Panel to bring its window forward. The Window menu reopens closed windows.
- **Local Disk (C:)** contains 4,096 generated records. Click a heading to sort, drag its edge to resize the column, or scroll through the directory. Archive checkboxes are ordinary controls embedded in cells.
- **Display Properties** has a desktop preview, a scrollable pattern list, and a scheme selector. The other tabs demonstrate numeric fields, a slider and progress bar, checkboxes, radio buttons, a toggle, disabled controls, and single-line and multiline editors. Apply commits changes while keeping the window open.
- **View → Diagnostics** shows frame rate, CPU time for GUI construction and render submission, draw batches, vertices, indices, and allocator-tracked GUI memory. The file catalog and settings live in memory for the session.

## Integrate the header

Copy `w95.h` into your project. Put the implementation in exactly one C translation unit. Set adapter macros before the first include in each file that uses those adapters.

```c
#define W95_IMPLEMENTATION
#define W95_GLFW_OPENGL
#include "w95.h"
```

Other translation units can include the declarations and submit UI through the same context. Application values survive across frames in ordinary C variables.

```c
#include "w95.h"

typedef struct {
    bool open, grid;
    char name[64];
} s_preferences;

void show_preferences(s_w95 *ctx, s_preferences *prefs){
    s_w95_rect initial = {32, 48, 270, 165};

    if(w95_begin_window(ctx, "Preferences", initial, &prefs->open, W95_WINDOW_DEFAULT)){
        w95_label(ctx, "Computer name");
        w95_edit(ctx, "##name", prefs->name, sizeof(prefs->name), false);
        w95_checkbox(ctx, "Show grid lines", &prefs->grid);

        if(w95_button_ex(ctx, "OK", W95_BUTTON_DEFAULT)){
            prefs->open = false;
        }

        w95_end_window(ctx);
    }
}
```

Initialize `prefs->open` to true. With a current GLFW OpenGL 3.3 context, create the GUI with `w95_create(NULL)` and attach it with `w95_glfw_create(window, ctx)`. Check both results. A frame using the function above looks like this.

```c
glfwPollEvents();
w95_glfw_begin(backend, 1);
s_w95_rect desktop = w95_available(ctx);
w95_fill(ctx, desktop, w95_style(ctx)->desktop);
w95_workspace(ctx, desktop);
show_preferences(ctx, prefs);
w95_end_frame(ctx);
w95_glfw_render(backend);
glfwSwapBuffers(window);
```

Release application textures, destroy the adapter with `w95_glfw_destroy`, then call `w95_destroy` before tearing down the host window. The demo contains the complete startup, failure, and teardown paths. [Demo source](demo.c)

The API reference covers identity scopes, input ownership, theme settings, layout, the widget families, and the draw format. It includes a custom widget that works through the public API and instructions for implementing platform and rendering backends. [API reference and extension guide](API.md)

## Verification

| Target | What it exercises |
| --- | --- |
| `make test` | Backend-independent tests across three C translation units. Covers input capture, focus, window management, popups, menus, UTF-8 editing, virtualization of a million-row table, clipping, buffer reuse, and allocation failure recovery. |
| `make test-gl` | Surfaceless Mesa/EGL framebuffer readback, texture upload, integer scaling, and restoration of host OpenGL state. Also requires EGL development headers, available as `libegl-dev` on Debian and Ubuntu. |
| `make smoke` | Creates a hidden GLFW window on a desktop display, renders three complete demo frames, checks for errors, and exits. |

The Linux build enables `-std=c99 -Wall -Wextra -Wpedantic`. To reproduce the strict build in a fresh output directory, run `make BUILD=build/strict CFLAGS='-O2 -Werror' all test test-gl`. The core and demo also compile to Windows objects with MinGW-w64. Runtime verification covers Linux.

## Font and third-party licenses

The header embeds a proportional, monochrome 12-pixel font derived from Liberation Sans Regular 2.1.5. Its bitmap data carries the SIL Open Font License 1.1. The full notice and attribution to Google Corporation and Red Hat, Inc. appear alongside the glyph data in `w95.h`. The atlas is built from that data once by the renderer. [Original font license](https://github.com/liberationfonts/liberation-fonts/blob/2.1.5/LICENSE)

The optional platform adapter links against the host’s GLFW installation. GLFW is distributed under the zlib/libpng license. [GLFW license](https://www.glfw.org/license.html)
