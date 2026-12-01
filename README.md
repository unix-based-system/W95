# w95

A single-header, immediate-mode GUI library written in C99. Each frame, the application submits windows and widgets to an explicit context. The core handles layout, input, focus, and window ordering, then emits clipped, textured triangles. The bundled GLFW and desktop OpenGL adapters can be enabled independently.

![Desktop Explorer showing My Computer, a file table, and Display Properties](docs/desktop.png)

## Build and run on Linux

The demo requires a C99 compiler, Make, pkg-config, GLFW 3.3 or newer, and desktop OpenGL 3.3. On Debian and Ubuntu the development packages are `libglfw3-dev` and `libgl-dev`. The GUI core builds with a C99 compiler and the standard C and math libraries.

```sh
make
make run
```

Run `build/demo --scale 2` for two physical pixels per logical pixel. The initial window is 960 × 652. The demo starts with a Marine Blue desktop and window shadows off. Its MDI workspace follows the client area as the application is resized. You can drag or resize a restored child across any workspace edge. Select its button on the task strip above the status bar to restore it or bring an off-screen title bar back into reach.

## Explore the demo

- **My Computer** displays original pixel icons from a single texture atlas. Double-click an icon to open it, or right-click for Open and Properties.
- **Local Disk (C:)** contains 4,096 generated records. Select a folder in the tree to filter the table and drag the divider to resize the panes. Click a heading to sort or drag its edge to resize the column. Switch to **Large Icons** to browse the same files in a grid.
- **Display Properties** has a desktop preview, a scrollable pattern list, and a scheme selector. On the Appearance tab, toggle **Show window shadows** and choose **Apply** to change the setting for all windows. The other tabs demonstrate numeric fields, a slider and progress bar, checkboxes, radio buttons, a toggle, disabled controls, and single-line and multiline editors.
- **Widget Gallery** opens from the toolbar, the Window menu, or `build/demo --widgets`. Pick a family to edit its live examples. Under Lists, enable Multiple selection to try Ctrl-click and Shift-click. Menus and dialogs includes a Yes/No/Cancel prompt. Trees and splitters lets you switch between side-by-side and stacked panes. Other pages demonstrate scroll panels, icon views, editable combos, split buttons, date pickers, range sliders and level meters. Under **Open and save files**, edit a document and use **Save As** and **Open** to try the file dialogs. Demo documents and settings last for the session.
- **Window → Plot Gallery** includes scalar and vector fields, statistical and spectral analysis, map projections, and 3D scenes with camera controls. The Layouts tab includes streamgraphs, event rasters, packed bubbles and Sankey diagrams. Start directly in the gallery with `build/demo --gallery`. **Plot style → Smooth lines** controls antialiasing throughout the application and starts enabled. The Performance tab lets you compare 1,000 through 1,000,000 samples, switch downsampling on and off, and zoom into a slice.
- **View → Diagnostics** shows frame rate, CPU time for GUI construction and render submission, draw batches, vertices, indices, and allocator-tracked GUI memory. The file catalog and settings live in memory for the session.

The Widget Gallery's **Properties and time** page lets you edit the sample window, reset individual properties, and enter a time or duration. **Toolbars and paths** demonstrates command buttons and breadcrumb navigation. In **Reordering and logs**, drag rows or move them with Ctrl+Up/Down, then try severity filters, text search, and follow mode in the log viewer.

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

## Draw a plot

![The Plot Gallery showing aligned daily candlestick prices and traded volume](docs/plots.png)

Submit a plot anywhere a widget can occupy a layout slot. A width of zero fills the available row. This example uses the sample indices as X coordinates and lets both axes fit the data.

```c
void show_temperature(s_w95 *ctx){
    static const double readings[] = {18.4, 19.1, 21.7, 20.8, 19.6};

    if(w95_plot_begin(ctx, "Temperature", 0, 200, W95_PLOT_CROSSHAIR | W95_PLOT_TOOLTIPS)){
        w95_plot_axis(ctx, true, 0, (s_w95_axis){.label = "Degrees C"});
        w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Probe A", .marker = W95_MARKER_CIRCLE}, w95_xy(NULL, readings, 5), (s_w95_plot_options){0});
        w95_plot_end(ctx);
    }
}
```

Drag to pan, turn the wheel to zoom at the pointer, Shift-drag to zoom to a rectangle, or double-click to fit. Click a legend entry to toggle a series. The plot uses the ordinary draw buffer and works with a custom renderer. See the [plotting API and custom series example](API.md#plotting) and the [feature comparison with ImPlot](docs/implot-comparison.md).

## Verification

| Target | What it exercises |
| --- | --- |
| `make test` | Backend-independent GUI and plotting tests. Covers transforms, projection seams, 3D depth ordering, contour boundaries, spectral normalization, fitting, tick generation, clipping, histogram boundaries, strides, ring offsets, peak-preserving downsampling, subplot layout, input capture, focus, window management, popups, menus, UTF-8 editing, virtualization of a million-row table, clipping, buffer reuse, and allocation failure recovery. |
| `make test-gl` | Surfaceless Mesa/EGL framebuffer readback, texture upload, heatmap cells and thin-line coverage at two scales, and restoration of host OpenGL state. Also requires EGL development headers, available as `libegl-dev` on Debian and Ubuntu. |
| `make smoke` | Creates a hidden GLFW window on a desktop display, renders three complete demo frames, checks for errors, and exits. |
| `make gallery-smoke` | Opens a hidden GLFW window, exercises the gallery examples at two window sizes and GUI scales, and checks the emitted geometry and OpenGL status. |

The Linux build enables `-std=c99 -Wall -Wextra -Wpedantic`. To reproduce the strict build in a fresh output directory, run `make BUILD=build/strict CFLAGS='-O2 -Werror' all test test-gl`. The core and demo also compile to Windows objects with MinGW-w64. Runtime verification covers Linux.

## Font and third-party licenses

The header embeds a proportional, antialiased 12-pixel font derived from Liberation Sans Regular 2.1.5. Its bitmap data carries the SIL Open Font License 1.1. The full notice and attribution to Google Corporation and Red Hat, Inc. appear alongside the glyph data in `w95.h`. The renderer builds the atlas from the embedded data without loading a font file. [Original font license](https://github.com/liberationfonts/liberation-fonts/blob/2.1.5/LICENSE)

The optional platform adapter links against the host’s GLFW installation. GLFW is distributed under the zlib/libpng license. [GLFW license](https://www.glfw.org/license.html)
