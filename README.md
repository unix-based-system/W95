# w95

A single-header, immediate-mode GUI library written in C99. Each frame, the application submits windows and widgets to an explicit context. The core handles layout, input, focus, and window ordering, then emits clipped, textured triangles. Choose desktop OpenGL 3.3, WebGL 2 through Emscripten, a portable software framebuffer or a custom renderer.

> Five runtime themes, application tools, source editing, spreadsheets, node graphs, scientific imaging, interactive plots and report export in one C99 header.

[**Try the live demo**](https://unix-based-system.github.io/W95/) · [Framework Lab](#framework-lab) · [Backends](#backend-choices) · [Detachable windows](#detachable-mdi-windows) · [Fonts and icons](#fonts-and-icons) · [Themes](#runtime-themes) · [Focus](#focus-and-keyboard-navigation) · [Engineering](#engineering-and-scientific-visualization) · [3D plots](#inspect-a-3d-dataset) · [Node Editor](#node-editor) · [Images](#native-png-and-jpeg) · [Spreadsheet widget](#spreadsheet-widget) · [Widget showcase](#widget-showcase) · [Plot showcase](#plot-showcase) · [Build and run](#build-and-run-on-linux) · [Integration](#integrate-the-header) · [API reference](API.md)

![Desktop Explorer showing My Computer, a file table, and Display Properties](docs/desktop.png)

## Framework Lab

Run `make` and `build/demo --lab` or choose **Window → Framework Lab**. The five tabs combine the same widgets, layout, focus, styling and rendering APIs used elsewhere in Desktop Explorer. Each example accepts a direct command-line switch. A locally built web demo also accepts the corresponding query string, such as `?volume&theme=3`.

| Start here | Try this |
| --- | --- |
| [Application](docs/application.md) · `--lab` | Edit two channels together, search nested properties, save a preset, reorder stages, undo changes and open the action palette with **Ctrl+Shift+P**. |
| [Studio](docs/studio.md) · `--studio`, `--wizard` | Resize responsive cards, interrupt a transition, review notifications and advance through a validated form with conditional steps. |
| [Timeline](docs/studio.md#timeline) · `--timeline`, `--curves` | Loop a range, drag clip edges, select keys or edit constrained tangents and numerical coordinates on an ordinary plot. |
| [Assets](docs/studio.md#asset-browser) · `--assets`, `--console`, `--merge` | Filter a virtual collection, drag a resource, recall a console command and resolve a three-way conflict in the source editor. |
| [Scientific analysis](docs/analysis.md) · `--analysis`, `--volume` | Inspect control signals and distributions, pause a rolling spectrum, orbit a scalar volume, extract a threshold surface, align images and trace flow. |
| [Reports and drawing](docs/drawing.md) · `--report` | Adjust a signal in a two-page report, zoom, pan and turn pages. The desktop example saves PDF and SVG. |
| [Developer tools](docs/application.md#scheduling-memory-and-diagnostics) · `--inspect` | Select a submitted interaction, inspect its parent, bounds, effective style and clip, then open the performance window to see frame-time distributions. |

| Application settings in Modern Dark | Hermite curve in Modern Light |
| --- | --- |
| ![Multi-object editor with mixed fields, units and reset buttons](docs/lab/lab.png) | ![Gain curve with an adjustable control point and two tangent handles](docs/lab/curves.png) |
| **Maximum intensity projection** | **Report preview** |
| ![CPU-rendered volume and interactive XYZ camera](docs/lab/volume.png) | ![Two-page report preview with an embedded signal plot](docs/lab/report.png) |

The desktop option `--capture path.png` saves one framebuffer after startup and exits. For example, `build/demo --timeline --theme 3 --capture tracks.png` reproduces the [timeline example](docs/lab/timeline.png). The [widget inspector](docs/lab/inspect.png) is shown with Classic styling. Load the [high-contrast preset](docs/themes/high-contrast.ini) from the style editor's **Import / export** page for reduced motion and stronger focus indicators.

### Add an editable setting

Create a bounded history for the lifetime of an application document. Call this function inside a frame. The original callback property inspector remains available for applications that already supply their own row editors.

```c
static int sample_rate = 1000;
static int name_width;

/*========================================================================*/

static void show_settings(s_w95 *ctx, s_w95_history *history){
    const s_w95_binding rate = {
        .key = "sensor.rate", .label = "Sample rate", .unit = "Hz",
        .type = W95_PROP_INT, .data = &sample_rate,
        .bounded = true, .minimum = 1, .maximum = 50000
    };
    w95_inspector(ctx, "Sensor", &rate, 1, &name_width, NULL, history);

    if(w95_button(ctx, "Undo")){
        w95_history_undo(history);
    }
}
```

Use `w95_history_create(64, NULL)` during setup and `w95_history_destroy(history)` before releasing the model. Pass NULL to the inspector to skip recording. The [application guide](docs/application.md) covers callback values, group transactions, persistent workspace keys, native services, frame scheduling, recording and replay.

## Backend choices

The core emits a borrowed indexed draw list. Choose platform input, renderer and presentation together or implement your own adapters. Each optional module is enabled before inclusion. The default core has no windowing or graphics dependency.

| Configuration | Output and host services |
| --- | --- |
| [GLFW and OpenGL](API.md#platform-and-rendering-adapters) · `W95_GLFW_OPENGL` | Desktop OpenGL 3.3, clipboard, cursors, file drops and optional shared-context windows. GLFW 3.3+ adds monitor and attention requests. Input and GL can also be built separately. |
| [Browser](docs/presentations.md) · `make web` | Emscripten, WebGL 2, canvas input and same-origin presentation windows. File pickers, clipboard and popups depend on browser permissions. |
| [Headless](docs/software.md) · `W95_SOFTWARE` | C99 RGBA8 or BGRA8 framebuffer, clipped triangles, fonts, textures, optional supersampling and explicit damage rectangles. No display is needed. |
| [MiniFB](docs/software.md#minifb) · `W95_MINIFB` | Resizable software window, keyboard, text, mouse and DPI. Supply clipboard hooks when available. |
| [SDL3](docs/software.md#sdl3) · `W95_SDL3` | Application-owned SDL window, CPU surface, monitors, scaling, clipboard, cursors, drops, URL launch and asynchronous file and folder dialogs. |
| [Win32 and GDI](docs/win32.md) · `backends/w95_win32.h` | Optional native adapter for an application-owned Unicode window. Uses the software renderer, Windows messages, DPI, clipboard, file drops and one-shot timers. Cross-compiled and checked under Wine. Native Windows testing is pending. |
| [Documents](docs/drawing.md#pages-and-exports) · `W95_REPORT`, `W95_PDF`, `W95_SVG` | Independent page dimensions, preview and compatible vector or raster output. SVG input supports a documented icon subset. PDF uses substitute text and optional raster tiles for unsupported primitives. |

**Upgrading.** Recompile all translation units with the same options. The style, diagnostic and scientific descriptors have grown. Prefer zero initialization and designated fields in C. Existing code can continue using its own input loop and model. The new application, Studio and analysis layers default on. The software renderer, document writers and desktop integrations are opt-in. See [compile-time configuration](docs/optional.md), [statistical and sampling assumptions](docs/analysis.md), [ownership and memory](docs/application.md#scheduling-memory-and-diagnostics) and the [implementation and benchmark report](docs/framework-review.md).

## Detachable MDI windows

Run `build/demo --surfaces`, open **Window → Presentation surfaces**, or [try the browser demo](https://unix-based-system.github.io/W95/?surfaces). Select **Live waveform** and click **Pop out**. Open **Signal inspector** and change a gain while watching the plot. Pop out the model, spreadsheet or source editor as well. Each view keeps its controls and data while you move, resize or maximize its window.

![Desktop Explorer on a virtual X11 desktop with a separate model viewer and live waveform](docs/surfaces.png)

Use the arrow beside Minimize, right-click the W95 title bar, or press **Ctrl+Shift+F8** in the demo. To return, use the arrow inside the detached window, the same shortcut, or **Window → Reattach all**. Closing an external window returns its view to the main workspace by default. **Save workspace** and **Restore saved** keep a layout for the current demo session.

Applications using `w95_glfw_create` can enable this for an existing window during setup. Keep the original frame loop and window submission.

```c
w95_enable_detaching(ctx, true);
w95_window_set_detachable(ctx, "Preferences", true);
```

Alternatively, keep the global switch and add `W95_WINDOW_DETACHABLE` to that window’s flags. The default stays off. Modal windows are ineligible. GLFW 3.3+ uses decorated desktop windows with shared OpenGL resources. Wayland leaves placement to the compositor. The WebAssembly demo opens a same-origin canvas with the original application state. Allow popups and open each view with its own gesture. If the browser declines, the view remains attached.

[API and close policies](API.md#detachable-windows) · [Integration, saved layouts and limitations](docs/presentations.md) · [Tests and measurements](docs/presentations.md#validation-and-costs) · [Showcase source](demos/demo_surfaces.h)

## Runtime themes

Windows 95 Classic is the default. To change the entire application, including controls, windows and plot decorations, make one call before submitting a frame.

```c
w95_theme_apply(ctx, W95_THEME_MODERN_DARK);
```

Open **View → Theme** to switch presets at runtime. Try the [live style editor](https://unix-based-system.github.io/W95/?styles&theme=3) or run `build/demo --styles --theme 3`. **View → Style editor** also opens it over an existing workspace. Change the accent, search 219 properties, adjust spacing, try a custom switch, undo edits, and export a complete theme, an INI patch or C99 code. **Display Properties → Appearance** still offers a staged preview and the custom Spruce preset.

These are framebuffer captures of the same editor, controls and signal at 100% scale. Select a theme name to open the corresponding live example.

| [Windows 95 Classic](https://unix-based-system.github.io/W95/?styles&theme=0) | [Windows 95 Dark](https://unix-based-system.github.io/W95/?styles&theme=1) |
| --- | --- |
| ![Silver beveled controls and classic title bar](docs/themes/classic.png) | ![Dark beveled desktop and bright traces](docs/themes/dark.png) |
| **[Modern Dark](https://unix-based-system.github.io/W95/?styles&theme=3)** | **[Modern Light](https://unix-based-system.github.io/W95/?styles&theme=4)** |
| ![Charcoal controls, switches and slim scrollbars](docs/themes/modern-dark.png) | ![Light panels and rounded controls](docs/themes/modern-light.png) |

**[Windows 2000 Classic](https://unix-based-system.github.io/W95/?styles&theme=2)**

![Warm desktop, rectangular controls and a blue gradient title](docs/themes/windows-2000.png)

A theme is a copyable `s_w95_style`. Each context owns a registry and an override stack. Widgets handle layout and interaction once. The active style supplies the colors, dimensions, typography and drawing callbacks. To make a preset, register a copy once, then use its ID at frame boundaries.

```c
s_w95_style bench;
w95_theme_defaults(W95_THEME_MODERN_LIGHT, &bench);
w95_theme_accent(&bench, 0x126859ffu);
bench.button_radius = 4;
bench.type[W95_TYPE_PLOT].line_height = 18;
bench.plot_grid = 0xcddedaffu;
int id = w95_theme_add(ctx, "Bench", "Light with green highlights", &bench);

if(id >= 0){
    w95_theme_apply(ctx, id);
}
```

Use a local override around a control or a complete container. Every successful style push takes one pop. A skin can also replace a control's drawing and measurement while retaining its normal keyboard and pointer behavior.

```c
if(w95_push_color(ctx, W95_COL_ACCENT, 0xa23d24ffu)){
    w95_progress(ctx, 0.72f);
    w95_style_pop(ctx);
}
```

- [Theme API, advanced example and migration](docs/themes.md) · [Control skins](docs/skin-controls.md) · [Fonts, icons and chrome](docs/theme-typography.md)
- [Live editor, INI files and C export](docs/theme-format.md) · [Scientific views and plot overrides](docs/skin-science.md) · [Measurements and limitations](docs/theme-review.md)

Use `w95_glfw_begin_scaled(backend, 1.25f)` for 125% zoom. Style metrics stay in logical units. Use `w95_plot_style_pin(ctx, true)` to hold plot decoration across theme changes. Explicit data colors, scalar colormaps, selections and camera state stay with the application. Rebuild consumers of the enlarged public structs. The original Classic/Dark pair keeps its compatibility behavior for host sizing.

## Fonts and icons

Run `build/demo --fonts` to resize the Save button, change the icon position, inspect texture pages or load a local TrueType font. Try `build/demo --dark --font /path/to/face.ttf --scale 1.5` for a high-DPI preview. The gallery includes an original W95 Symbols font, so the preview also works offline with no font files.

![Save, Open, Print and Upload in the Fonts and Icons gallery](docs/widgets/fonts-icons.png)

`w95_image_button` already accepts a caption. For a button that grows with its grid cell, use `w95_content_button`. It keeps the icon and text centered as one control. The default icon size follows the available height and preserves the aspect ratio.

```c
s_w95_content save = w95_content(w95_stock_icon(ctx, W95_ICON_SAVE, 16, 1));
save.spacing = 6;
save.max_height = 32;
save.overflow = W95_CONTENT_ELLIPSIS;
w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});

if(w95_content_button(ctx, "Save", save, W95_BUTTON_DEFAULT)){
    save_document();
}
```

The embedded UI and editor fonts remain the defaults. To use a custom typeface, register it once and choose its size in logical pixels.

```c
s_w95_font ui = w95_font_load_file(ctx, "Interface.ttf", "Interface", 0);

if(ui != W95_FONT_INVALID){
    w95_font_set_default(ctx, ui, 14.0f);
}
```

A font scope can surround any widget or window. This example keeps the current face.

```c
if(w95_font_push(ctx, W95_FONT_CURRENT, 24.0f)){
    w95_label(ctx, "Results");
    w95_font_pop(ctx);
}
```

The header rasterizes quadratic outlines on demand and keeps cached glyphs separate from the embedded bitmap atlas. OpenGL and WebGL handle updates automatically. Custom renderers can register a texture callback. Text supports Unicode code points and pair kerning. Complex shaping, bidirectional layout, hinting and CFF outlines are outside the current implementation.

[Stock icon catalog and content controls](docs/icons.md) · [Font loading, icon merging and DPI](docs/fonts.md) · [Renderer integration](docs/fonts.md#custom-renderers) · [Measured costs](docs/font-performance.md)

## Native PNG and JPEG

Choose **File → Open image…** or click the picture icon on the toolbar. You can also [open the image gallery](https://unix-based-system.github.io/W95/?images) and choose **Load PNG/JPEG…**. Select a local `.png`, `.jpg` or `.jpeg` file. The browser reads the file on your device without uploading it.

Compare the source with the decoded output, adjust PNG compression or JPEG quality and chroma subsampling, then save the result. Run `build/demo --images` for the sample landscape or `build/demo --image path/to/photo.jpg` to open a file from the command line.

![JPEG preview, quality and chroma controls, and screenshot export](docs/widgets/image-codecs.png)

Load from memory or a file, inspect dimensions, encode to memory, save an image, or capture the framebuffer. All codecs live in `w95.h`. They need no external image libraries. The gallery exports `w95-image.png`, `w95-image.jpg` or `w95-screen.png` to the current directory on desktop and offers a browser download on the web.

```c
s_w95_image icon = {0};
s_w95_bitmap bitmap = {0};
const char *error = NULL;

if(w95_image_load("icon.png", &bitmap, NULL, &error)){
    icon = w95_glfw_image(backend, &bitmap);
    w95_bitmap_free(&bitmap);
}
```

Keep the returned `s_w95_image icon` for later frames, use it with `w95_image_button` or other image widgets, then call `w95_glfw_delete_texture(backend, icon.texture)` after the last draw. Define `W95_NO_IMAGES` to omit the subsystem or disable individual encoders, decoders or file operations. C++ applications can link the C99 implementation directly.

[Formats, configuration, ownership and examples](docs/images.md) · [Image API](API.md#native-images) · [Benchmarks against stb](docs/image-benchmarks.md)

## Resampling a viewport

Run `make demo-resample` and open `build/resample.png` at 100%. The [CPU example](demos/demo_resample.c) reduces one float image of closely spaced rings to a quarter of its original width and height. The three panels show nearest neighbor, automatic area averaging and Gaussian filtering, from left to right. Look for false rings near the edges and compare the width of the diagonal line.

`w95_resample` works directly on native scalar samples, interleaved RGB/RGBA bytes or a scalar callback. Supply the viewport's top-left **edge** and the source distance covered by one output pixel along each axis. A zero-initialized filter selects automatic sampling. This example reads a 200 × 150 region of a 640 × 480 linear image at half size.

```c
s_w95_resampler cache = {0};
s_w95_source source = {.width = 640, .height = 480, .data = intensity, .format = W95_SAMPLE_F32, .revision = 1};
s_w95_sampling view = {.width = 100, .height = 75, .x = 21.25, .y = 6.5, .step_x = 2, .step_y = 2};
double output[100 * 75];

if(w95_resample(&cache, &source, &view, output)){
    display_samples(output, view.width, view.height);
}

w95_resampler_free(&cache);
```

Keep the cache between frames and change the nonzero revision whenever source values change. Use revision zero for mutable sources without a change counter. Apply display windowing, gamma and palettes to the output. Read measurements from the original values. See the [resampling API](API.md#cpu-image-resampling) and [numerical checks and performance measurements](docs/resampling.md).

## Engineering and scientific visualization

[Open the engineering demo](https://unix-based-system.github.io/W95/?engineering) or run `build/demo --engineering`. In Desktop Explorer, choose **Window → Engineering and Scientific Visualization**. Switch to **Linked views** and click a layer in the model, drawing, stack, scan or table. The other views follow the selection and the plot shows its thickness profile.

![Linked views of a laminate in the W95 engineering demo](docs/engineering.png)

| Tab | What to try | Guide |
| --- | --- | --- |
| 2D canvas | Drag the pin, snap to a bore, Shift-drag to zoom and Ctrl-click to select several features. | [Coordinates, primitives and tools](docs/canvas.md) |
| 3D model | Pick a component, switch projection, change the rendering mode and move the section plane. | [Model viewer](docs/model-viewer.md) · [Geometry import](docs/geometry-import.md) |
| Layers | Compare PCB, coating and composite sections. Inspect tolerances and change the spacing. | [Stacks, contours and legends](docs/layers.md) |
| Scientific image | Inspect original samples, compare exposures, adjust sampling and measure a region. | [Image viewer, statistics and export](docs/scientific-image.md) |
| Navigation | Select a cube face, edge or corner and watch a surface plot and a point cloud share a camera. | [Navigation gizmo](docs/gizmo.md) |
| Linked views | Use a shared selection to inspect the synthetic assembly. | [Custom widgets and synchronization](docs/visualization.md) |

The widgets are part of `w95.h`. The host supplies geometry, calibrated samples, identities and persistent state. The existing scene rasterizer and image resampler serve the new views. The bundled renderers manage viewport textures automatically. Run `make test-engineering`, `make engineering-smoke` with a display and `make bench-engineering` for the focused checks. See the [implementation review](docs/visualization-review.md), [API reference](API.md#engineering-and-scientific-visualization) and [simulator migration assessment](docs/simulator-migration.md).

## Node Editor

[Open the Node Editor](https://unix-based-system.github.io/W95/?nodes) or choose **Window → Node Editor** in Desktop Explorer. You can also use the **Node Editor** toolbar button or launch `build/demo --nodes` on desktop.

Use **Studio patch** to edit the wiring and **File delivery (read only)** to inspect a conversion chain. Both tabs start at 100% zoom and keep their own zoom and selection. Closing and reopening the window preserves your edits for the session. Zoom to **100%** or higher to use the controls inside the devices. The patch models routing without playing audio.

Run `make demo-nodes` to see both diagrams together in the standalone desktop example. Use the **Dark** checkbox or run `build/demo-nodes --dark`. [Compare the two themes](docs/widgets/node-themes.png)

![Editable signal routing with grouped source devices, a mixer, a clock and two outputs above a read-only file delivery graph](docs/widgets/node-editor.png)

1. Select the cable entering **Studio monitors** and press Delete. Drag from the mixer's **Aux** port to the monitors' **Input**. Round blue ports carry audio. Diamond ports accept clock signals.
2. Change the oscillator waveform or move the mixer slider. Right-click a blank spot to insert a gain stage. Ctrl+D duplicates selected devices and their settings with the ports disconnected.
3. Switch to **Layout only**, turn on **Snap** and move a title bar. Click the fold button on **Source rack** to collapse both sources. Their cables still reach the mixer.
4. Select **Studio monitors**, choose **All inputs** and turn on **Map** to inspect the upstream path. Switch to **Read only** to lock positions. Try searching for `440 Hz` and pressing **Find next** to reveal the oscillator inside the folded rack.

![Layout-only view with the source rack folded, input dependencies highlighted and minimap enabled](docs/widgets/node-trace.png)

Drag empty space to pan and turn the wheel to zoom around the pointer. Shift-drag selects a rectangle. **Fit all** frames the graph and **100%** restores the starting viewport. **Arrange** recomputes the layout on demand, with **Vertical** choosing top-to-bottom placement.

[Node Editor API](API.md#node-editor) · [Shared example code](demos/demo_nodes.h) · [Standalone example](demos/demo_nodes.c) · [Model and interaction tests](tests/nodes.c)

## Hierarchical layouts

Run `build/demo --layouts` to open the layout showcase. Resize its window, add a channel, change its alignment, or switch to **Output** and drag the divider between the plot and table.

Every window, tab page, group and panel has a client layout. Controls use a vertical box by default. Choose a horizontal box or grid to share space, span cells or align controls across rows. The C API also supports constructing and measuring a layout tree before submitting the first frame. [Layout guide and migration examples](docs/layout.md) · [Showcase source](demos/widgets/demo_widget_layouts.h)

![Signal setup with nested groups, a spanning source panel and resizable channel controls](docs/widgets/hierarchical-layouts.png)

## Project workspace and extended controls

Run `build/demo --workspace` to open a project tree beside the C source editor. Drag a tab to another edge, hold Ctrl while dragging to detach it, or activate **Splitters** to resize three columns and two nested rows. **Save layout** and **Restore** also preserve the splitter positions.

![Project tree with Build and Notes columns docked beside the C source editor](docs/widgets/docked-workspace.png)

The Widget Gallery includes a 500,000-row virtual list, editable market selectors with 4,096 symbols, and a standalone calendar with marked and disabled dates. Try `EUR` in **Search and completion** to match `BTC-EUR`, `ETH-EUR` and `PEPE-EUR`. **Toolbox and commands** includes dials, shortcut capture and a keyboard-accessible link. **Standard dialogs** demonstrates text, numeric and item input, progress, cancellation and directory selection. Open **Source editor** for find and replace.

[Docking and splitters](docs/arrangement.md) · [Hierarchy views and lists](docs/hierarchy.md) · [Code editor](docs/code-editor.md) · [Extended controls](docs/extended-controls.md) · [Changelog](CHANGELOG.md)

## Callback tables

For existing data models, the [callback table](API.md#tables) takes a row count and column descriptors, then calls the application for visible cells. It supports scrolling, fixed headings, resizing, sort requests and custom cell contents. It requires no spreadsheet allocation. The [order sheet](https://unix-based-system.github.io/W95/?sheet) illustrates the alternative of letting W95 manage a sparse, editable cell model.

## Spreadsheet widget

Build interactive, Excel-style tables with the same Windows 95 look as the rest of the library. The spreadsheet combines typed cells and formatting with selection, editing, clipboard support, and a sparse model for large datasets.

![Interactive supply-order spreadsheet with frozen headers, checkboxes, currency formatting, and colored cells](docs/widgets/spreadsheet.png)

- **Select and edit** cells, rectangular ranges, rows, and columns using the mouse or keyboard. Use F2, double-click, or type to edit.
- **Copy, cut, and paste** tab-separated ranges with spreadsheet applications. Undo and redo user edits.
- **Format and protect** cells with text, numbers, percentages, currency, colors, images, tooltips, and editable, read-only, disabled, or hidden states.
- **Navigate large sheets** with frozen rows and columns, resizable headers, sorting, and rendering limited to visible cells.
- **Embed existing widgets** and add custom rendering, conditional styles, and validation callbacks.

Try the supply-order example, which has **1,000,000 logical rows**:

```sh
make
build/demo --sheet
```

[Spreadsheet API, keyboard shortcuts, and examples](docs/spreadsheet.md) · [Demo source](demos/widgets/demo_widget_sheet.h)

## Build and run on Linux

The demo requires a C99 compiler, Make, pkg-config, GLFW 3.3 or newer, and desktop OpenGL 3.3. On Debian and Ubuntu the development packages are `libglfw3-dev` and `libgl-dev`. The GUI core builds with a C99 compiler and the standard C and math libraries.

```sh
make
make run
```

Run `make release` to build the desktop demo in the project root with `-O2` by default and assertions disabled. Launch it with `./demo`. The usual `make` and `make run` commands still use `build/demo`.

Run `build/demo --scale 2` for two physical pixels per logical pixel. The initial window is 960 × 652. The demo starts with a Marine Blue desktop and window shadows off. Its MDI workspace follows the client area as the application is resized. You can drag or resize a restored child across any workspace edge. Select its button on the task strip above the status bar to restore it or bring an off-screen title bar back into reach.

### Configure the library

Copy `w95.h` into the project. Compile the implementation once as C99 and link the standard math library where required. C++11 clients can include the declarations and link that C object. Rebuild all translation units when upgrading. Several public structs have new fields. Prefer zero initialization and designated initializers in C.

Define `W95_NO_APPLICATION`, `W95_NO_STUDIO`, `W95_NO_ANALYSIS`, `W95_NO_SCENE3`, `W95_NO_GEOMETRY_IMPORT`, `W95_NO_NODES`, `W95_NO_RESAMPLE` or `W95_NO_IMAGES` consistently before inclusion to omit independent subsystems. The smaller orthographic plot and low-level raster APIs remain available without interactive scenes. The [configuration guide](docs/optional.md) describes the combinations and narrower codec switches. Build the full gallery with the defaults.

A custom backend supplies input, a texture for the shared `W95_FONT_WIDTH` × `W95_FONT_HEIGHT` atlas and a consumer for the clipped indexed triangles. TrueType users also supply [dynamic page handling](docs/fonts.md#custom-renderers). Depth-tested scenes and scientific images use CPU buffers. Register a [surface callback](docs/visualization.md#custom-renderer-contract) for large views or use the ordinary filled-span fallback. [Backend contract](API.md#platform-and-rendering-adapters)

## Run the demo in a browser

The browser runs the same C demo as the desktop executable. Open **Widget Gallery** to edit the spreadsheet or source code, or **Plot Gallery** to explore the charts. A WebGL 2 browser with a mouse and keyboard works best. Demo files and settings last until the page reloads. Add `?surfaces`, `?fonts`, `?focus`, `?gallery`, `?engineering`, `?scene`, `?axes`, `?widgets`, `?images`, `?sheet` or `?nodes` to open an example directly. Combine with `dark` as in [the dark Widget Gallery](https://unix-based-system.github.io/W95/?widgets&dark). Browser exports use downloads. The standalone node and resampling programs are separate desktop examples. [Launch Desktop Explorer](https://unix-based-system.github.io/W95/)

To build locally, activate the Emscripten SDK (the Pages build uses 4.0.22), then run the following commands. [Emscripten installation guide](https://emscripten.org/docs/getting_started/downloads.html)

```sh
make web
python3 -m http.server 8000 --bind 127.0.0.1 --directory build/web
```

Open [localhost:8000](http://localhost:8000/) to try the build. The Pages workflow builds on pushes to `main`, runs an interactive Chrome smoke test, and publishes the contents of `build/web`. To deploy a fork, select **Settings → Pages → Build and deployment → Source → GitHub Actions**, then run **Publish WebAssembly demo** from the Actions tab. [Pages workflow](.github/workflows/pages.yml)

## Explore the demo

- **My Computer** uses the [PNG icon sheet](assets/demo-icons.png) shared by the toolbar, file dialogs and drive views. W95 decodes it once at startup and selects 16, 24 or 32 pixel icons for the display scale. Double-click an icon to open it, or right-click for Open and Properties.
- **Local Disk (C:)** contains 4,096 generated records. Select a folder in the tree to filter the table and drag the divider to resize the panes. Click a heading to sort or drag its edge to resize the column. Switch to **Large Icons** to browse the same files in a grid.
- **Display Properties** has a desktop preview, a scrollable pattern list, and a theme selector with six color swatches. On the Appearance tab, toggle **Show window shadows** and choose **Apply** to change the setting for all windows. The other tabs demonstrate numeric fields, a slider and progress bar, checkboxes, radio buttons, a toggle, disabled controls, and single-line and multiline editors.
- **Widget Gallery** opens from the toolbar, the Window menu, or `build/demo --widgets`. Pick a family to edit its live examples. Under Lists, enable Multiple selection to try Ctrl-click and Shift-click. Menus and dialogs includes a Yes/No/Cancel prompt. Trees and splitters lets you switch between side-by-side and stacked panes. Other pages demonstrate scroll panels, icon views, editable combos, split buttons, date pickers, range sliders and level meters. Under **Open and save files**, edit a document and use **Save As** and **Open** to try the file dialogs. Demo documents and settings last for the session.
- **Window → Plot Gallery** includes scalar and vector fields, statistical and spectral analysis, map projections, and 3D scenes with camera controls. The Layouts tab includes streamgraphs, event rasters, packed bubbles and Sankey diagrams. Start directly in the gallery with `build/demo --gallery`. **Plot style → Smooth lines** controls stroke antialiasing and starts enabled. The depth raster samples at pixel centers. The Performance tab lets you compare 1,000 through 1,000,000 samples, switch downsampling on and off, and zoom into a slice.
- **View → Diagnostics** shows frame rate, CPU time for GUI construction and render submission, draw batches, vertices, indices, and allocator-tracked GUI memory. The file catalog and settings live in memory for the session.

The Widget Gallery's **Properties and time** page lets you edit the sample window, reset individual properties, and enter a time or duration. **Toolbars and paths** demonstrates command buttons and breadcrumb navigation. In **Reordering and logs**, drag rows or move them with Ctrl+Up/Down, then try severity filters, text search, and follow mode in the log viewer.

## Focus and keyboard navigation

Run `build/demo --focus`, choose **Widget Gallery → Focus management** or [try it in the browser](https://unix-based-system.github.io/W95/?focus). Press **Alt+N**, type a name, then enable Phone or reverse the field order. Open **Contact Notes** and cycle through the windows. The form shows which field has focus, counts visits and displays mouse capture during a drag. **Reset contact** opens a modal confirmation. [Showcase source](demos/widgets/demo_widget_focus.h)

Each context tracks one keyboard target, its owning surface and one captured mouse button. Clicking a title, client or control raises the window. Returning to a child or floating window restores its last eligible control. Closing, minimizing or omitting the front window exposes the next available one. A popup takes priority over its parent, and the top modal blocks the desktop and earlier windows. A tab strip is one stop. Arrow keys stay on the strip, while returning to a page by mouse or changing pages from an editor can restore its last field.

| Keys | Action |
| --- | --- |
| Tab / Shift+Tab | Move forward / backward through the active window, desktop or popup. Traversal wraps. Leaving a dropdown list dismisses it without committing a highlighted choice. |
| Ctrl+Tab / Ctrl+Shift+Tab | Leave an editable code editor or spreadsheet that uses Tab internally. A shortcut editor in recording mode takes the combination itself. |
| Ctrl+F6 / Ctrl+Shift+F6 | Cycle through non-minimized MDI windows in creation slot order, forward / backward. |
| Enter / Space | Activate a focused button or choice. Enter in a single-line field can invoke the default button. Multiline and inline editors keep their editing keys. |
| Escape | Dismiss a popup or submenu, cancel an inline edit or invoke a dialog's cancel button. |
| Alt, F10, Alt+letter | Open the menu bar, select a menu mnemonic or invoke a control's assigned mnemonic. Arrow keys navigate menus. |
| Shift+F10 | Open a context menu whose target contains the focused control, or open a focused plot's options. |
| Arrows, Home / End | Change tabs, adjust values, resize a splitter or navigate lists, trees, tables and scrollbars. Radio arrows cycle through choices sharing the same selection variable in that window. |
| Arrows, Page Up / Page Down | Pan a focused 2D plot or node canvas and zoom in / out. F fits a plot by default. Arrows nudge focused plot handles. Home / F fit all / selected nodes, Enter requests Open and Space folds or unfolds a selected node. |
| 3D arrows, Shift+arrows, Page Up / Page Down, Home | Rotate, pan, zoom or reset the focused camera, subject to camera locks. |

### Focus API

| Calls | Use |
| --- | --- |
| `w95_focused_window(ctx)`, `w95_window_id(title)`, `w95_window_is_active(ctx, title)` | Compare an MDI window's stable ID or query its active state by full title. Zero denotes the desktop or no active window. |
| `w95_set_window_focus(ctx, title)`, `w95_window_raise(ctx, title)` | Restore and raise a known window. The setter returns success and accepts `NULL` to clear window focus. Active modal and popup boundaries still apply. |
| `w95_last_widget_id(ctx)`, `w95_focused_widget(ctx)`, `w95_widget_is_focused(ctx, id)` | Save the last submitted focus target's ID, get the current ID or test a specific ID. Zero means no widget. Use `w95_plot_id(ctx)` during a plot for its canvas. |
| `w95_set_widget_focus(ctx, id)` | Focus a registered target and activate its window. Returns false for unavailable targets. Pass zero to clear just the widget. |
| `w95_focus_next(ctx)`, `w95_request_focus(ctx, id)` | Focus the next control submitted this frame, or request an ID for the next frame. A pending request lasts one frame. |
| `w95_set_next_focusable(ctx, enabled)`, `w95_set_next_tab_order(ctx, order)` | Configure the next control. A mouse-only button still clicks. Lower integer orders come first, with zero by default and submission order breaking ties. |
| `w95_set_keyboard_navigation(ctx, enabled)` | Persistently enable or disable automatic Tab traversal, MDI cycling and radio / tab-strip arrow traversal for this context. |
| `w95_set_next_mnemonic(ctx, key)`, `w95_accelerator(ctx, shortcut)` | Assign Alt+A through Alt+Z or check and consume an exact `s_w95_shortcut` in the active surface. Menu shortcut strings are display captions. |
| `w95_focus_gained(ctx, id)`, `w95_focus_lost(ctx, id)`, `w95_window_focus_gained(ctx, title)`, `w95_window_focus_lost(ctx, title)` | Compare current focus with the previous completed frame. Query after `w95_end_frame` for the final outcome, including omissions and late window changes. |
| `w95_clear_focus(ctx)`, `w95_restore_focus(ctx)` | Close the popup, cancel capture and clear focus while retaining any modal barrier. Restore returns whether the previous target is available. |
| `w95_mouse_capture(ctx)`, `w95_wants_mouse(ctx)`, `w95_wants_keyboard(ctx)` | Inspect the captured ID or zero, and decide which host events belong to the GUI after submission. Hover can request the mouse without capturing a button. |

### A keyboard-accessible form

Submit this function inside the active window each frame. Keep the text buffer in application state. The shortcut and default button share one save path. A failed validation queues a return to the field.

```c
/*========================================================================*/

static bool contact_form(s_w95 *ctx, char *name, size_t capacity, bool appearing, bool *open){
    if(appearing){
        w95_focus_next(ctx);
    }

    w95_label(ctx, "Name (Alt+N)");
    w95_set_next_mnemonic(ctx, W95_KEY_N);
    w95_set_next_tab_order(ctx, -1);
    w95_edit(ctx, "Name##contact", name, capacity, false);
    s_w95_id field = w95_last_widget_id(ctx);

    bool save = w95_button_ex(ctx, "Save", W95_BUTTON_DEFAULT);
    save |= w95_accelerator(ctx, (s_w95_shortcut){.key = W95_KEY_S, .ctrl = true, .assigned = true});

    if(w95_button_ex(ctx, "Cancel", W95_BUTTON_CANCEL)){
        *open = false;
        return false;
    }

    if(save && !name[0]){
        w95_request_focus(ctx, field);
        return false;
    }

    return save;
}
```

Generate each custom ID once. Calling `w95_id` again consumes another occurrence. Equal labels are distinct in submission order. Use `w95_push_id` with a stable application key when rows can move, or use distinct hidden suffixes such as `"Edit##account"`. Use unique full window titles, including a suffix when captions repeat.

Tab uses the previous frame's eligible controls in nested submission order across grids, groups and splitter panes. Disabled controls, hidden pages and controls clipped out of non-scrollable regions are excluded. Submitting offscreen controls in scrollable content lets W95 reveal them. Allow another frame when `w95_layout_pending(ctx)` is true. Virtualized controls handle their own row selection and scrolling.

A custom backend sets `input.unfocused = true` while the host is inactive. W95 cancels drags without generating clicks, dismisses popups, hides focus indicators and stops requesting input. A still-eligible field resumes on return. The GLFW adapter supplies this state. Rebuild all translation units for the extended `s_w95_input`. See [routing and frame timing](API.md#focus-and-capture), [review and coverage](docs/focus.md) and [frame-by-frame tests](tests/focus.c).

## Widget showcase

Open the live gallery and try the controls directly.

```sh
build/demo --widgets
build/demo --widgets --scale 2
```

The gallery contains **28 widget families**. Application values live in ordinary C variables, so the same controls can drive a settings dialog, file browser, instrument panel, editor, or data viewer.

### Widget screenshots

Captured from the current renderer with the embedded antialiased font and gradient window captions. Each image includes the Widget Gallery window. Click an image to inspect it at full size.

| Buttons and choices | Inputs and ranges |
| --- | --- |
| ![Buttons and choices in the Widget Gallery](docs/widgets/widget-01.png) | ![Text editors, numeric steppers, slider and progress bar](docs/widgets/widget-03.png) |
| Trees and splitters | Properties and time |
| ![Expandable tree and split panes](docs/widgets/widget-08.png) | ![Property inspector and time fields](docs/widgets/widget-13.png) |

<details>
<summary>Browse all 28 widget families in classic and dark</summary>

#### Display

| Classic | Dark |
| --- | --- |
| ![Display in classic](docs/widgets/widget-00.png) | ![Display in dark](docs/widgets/widget-00-dark.png) |

#### Buttons and choices

| Classic | Dark |
| --- | --- |
| ![Buttons and choices in classic](docs/widgets/widget-01.png) | ![Buttons and choices in dark](docs/widgets/widget-01-dark.png) |

#### Layout

| Classic | Dark |
| --- | --- |
| ![Layout in classic](docs/widgets/widget-02.png) | ![Layout in dark](docs/widgets/widget-02-dark.png) |

#### Inputs and ranges

| Classic | Dark |
| --- | --- |
| ![Inputs and ranges in classic](docs/widgets/widget-03.png) | ![Inputs and ranges in dark](docs/widgets/widget-03-dark.png) |

#### Lists

| Classic | Dark |
| --- | --- |
| ![Lists in classic](docs/widgets/widget-04.png) | ![Lists in dark](docs/widgets/widget-04-dark.png) |

#### Tables

| Classic | Dark |
| --- | --- |
| ![Tables in classic](docs/widgets/widget-05.png) | ![Tables in dark](docs/widgets/widget-05-dark.png) |

#### Menus and dialogs

| Classic | Dark |
| --- | --- |
| ![Menus and dialogs in classic](docs/widgets/widget-06.png) | ![Menus and dialogs in dark](docs/widgets/widget-06-dark.png) |

#### Windows

| Classic | Dark |
| --- | --- |
| ![Windows in classic](docs/widgets/widget-07.png) | ![Windows in dark](docs/widgets/widget-07-dark.png) |

#### Trees and splitters

| Classic | Dark |
| --- | --- |
| ![Trees and splitters in classic](docs/widgets/widget-08.png) | ![Trees and splitters in dark](docs/widgets/widget-08-dark.png) |

#### Combos, commands and dates

| Classic | Dark |
| --- | --- |
| ![Combos, commands and dates in classic](docs/widgets/widget-09.png) | ![Combos, commands and dates in dark](docs/widgets/widget-09-dark.png) |

#### Range and level meters

| Classic | Dark |
| --- | --- |
| ![Range and level meters in classic](docs/widgets/widget-10.png) | ![Range and level meters in dark](docs/widgets/widget-10-dark.png) |

#### Scroll panels and icons

| Classic | Dark |
| --- | --- |
| ![Scroll panels and icons in classic](docs/widgets/widget-11.png) | ![Scroll panels and icons in dark](docs/widgets/widget-11-dark.png) |

#### Open and save files

| Classic | Dark |
| --- | --- |
| ![Open and save files in classic](docs/widgets/widget-12.png) | ![Open and save files in dark](docs/widgets/widget-12-dark.png) |

#### Properties and time

| Classic | Dark |
| --- | --- |
| ![Properties and time in classic](docs/widgets/widget-13.png) | ![Properties and time in dark](docs/widgets/widget-13-dark.png) |

#### Toolbars and paths

| Classic | Dark |
| --- | --- |
| ![Toolbars and paths in classic](docs/widgets/widget-14.png) | ![Toolbars and paths in dark](docs/widgets/widget-14-dark.png) |

#### Reordering and logs

| Classic | Dark |
| --- | --- |
| ![Reordering and logs in classic](docs/widgets/widget-15.png) | ![Reordering and logs in dark](docs/widgets/widget-15-dark.png) |

#### Spreadsheet

| Classic | Dark |
| --- | --- |
| ![Spreadsheet in classic](docs/widgets/widget-16.png) | ![Spreadsheet in dark](docs/widgets/widget-16-dark.png) |

#### Hierarchies and virtual lists

| Classic | Dark |
| --- | --- |
| ![Hierarchies and virtual lists in classic](docs/widgets/widget-17.png) | ![Hierarchies and virtual lists in dark](docs/widgets/widget-17-dark.png) |

#### Source editor

| Classic | Dark |
| --- | --- |
| ![Source editor in classic](docs/widgets/widget-18.png) | ![Source editor in dark](docs/widgets/widget-18-dark.png) |

#### Docked workspace

| Classic | Dark |
| --- | --- |
| ![Docked workspace in classic](docs/widgets/widget-19.png) | ![Docked workspace in dark](docs/widgets/widget-19-dark.png) |

#### Search and completion

| Classic | Dark |
| --- | --- |
| ![Search and completion in classic](docs/widgets/widget-20.png) | ![Search and completion in dark](docs/widgets/widget-20-dark.png) |

#### Calendar

| Classic | Dark |
| --- | --- |
| ![Calendar in classic](docs/widgets/widget-21.png) | ![Calendar in dark](docs/widgets/widget-21-dark.png) |

#### Toolbox and commands

| Classic | Dark |
| --- | --- |
| ![Toolbox and commands in classic](docs/widgets/widget-22.png) | ![Toolbox and commands in dark](docs/widgets/widget-22-dark.png) |

#### Standard dialogs

| Classic | Dark |
| --- | --- |
| ![Standard dialogs in classic](docs/widgets/widget-23.png) | ![Standard dialogs in dark](docs/widgets/widget-23-dark.png) |

#### Hierarchical layouts

| Classic | Dark |
| --- | --- |
| ![Hierarchical layouts in classic](docs/widgets/widget-24.png) | ![Hierarchical layouts in dark](docs/widgets/widget-24-dark.png) |

#### PNG and JPEG

| Classic | Dark |
| --- | --- |
| ![PNG and JPEG in classic](docs/widgets/widget-25.png) | ![PNG and JPEG in dark](docs/widgets/widget-25-dark.png) |

#### Focus management

| Classic | Dark |
| --- | --- |
| ![Contact form with Name focused in classic](docs/widgets/focus.png) | ![Contact form with Name focused in dark](docs/widgets/focus-dark.png) |

#### Fonts and Icons

| Classic buttons | Dark font preview |
| --- | --- |
| ![Buttons with stock icons](docs/widgets/fonts-icons.png) | ![Merged symbol font](docs/widgets/fonts-preview-dark.png) |

</details>

### Text, buttons, and choices

| Widget | What you can build |
| --- | --- |
| Labels | UTF-8 captions, left/center/right alignment, explicit line breaks, word wrapping, and foreground/background colors. |
| Value labels | Bold numeric readouts with whole-pixel scaling that adapts to the available space. |
| Image labels | Texture-backed pictures with optional captions, alignment, and proportional fitting. |
| Push buttons | Ordinary, default-action, and text buttons. |
| Image buttons | Commands with stock icons, font glyphs or application pictures and an optional label on any side. |
| Toggle buttons | Latched on/off actions bound to a Boolean. |
| Checkboxes | Two-state settings and three-state checks with a mixed value. |
| Radio buttons | Mutually exclusive choices sharing a selected value. |
| Status lights | Red, orange, yellow, green, blue, indigo, and violet indicators with optional labels. |
| Tooltips | Delayed hover explanations attached to interactive controls. |

### Editors, numbers, and dates

| Widget | What you can build |
| --- | --- |
| Single-line editor | UTF-8 text entry with selection, navigation, deletion, and clipboard shortcuts. |
| Multiline editor | Notes and documents with line navigation and scrolling. |
| Password field | Masked UTF-8 input with selection, replacement, deletion, and paste. |
| Integer and float fields | Typed numeric entry that commits complete values within range. |
| Integer and float steppers | Numeric fields with bounded arrow steps and keyboard adjustment. |
| Slider | A floating-point value between a minimum and maximum. |
| Range slider | Two independently focusable thumbs for selecting an interval. |
| Time field | A 24-hour time with editable hours, minutes, and optional seconds. |
| Duration field | Bounded elapsed time, including negative values and durations longer than a day. |
| Date picker | A popup calendar with day/week navigation and month/year changes. |
| Color picker | Preset swatches, numeric RGB channels, and optional alpha editing. |
| Editable combo | Filtered suggestions with optional free-form entry. |
| Combo box | A compact single-choice dropdown with keyboard selection. |

### Lists, tables, and navigation

| Widget | What you can build |
| --- | --- |
| List box | A scrolling, keyboard-navigable single selection. |
| Multiple-selection list | Ctrl-click toggles, Shift ranges, Ctrl+A, and keyboard focus independent of selection. |
| Reorder list | Drag rows or move them with Ctrl+Up/Down; the application applies the reported move. |
| Tree | Expandable hierarchies with disclosure boxes and Left/Right navigation. |
| Icon view | Large-icon browsing with selection, optional multiple selection, double-click, and Enter activation. |
| Table | Visible-row callbacks, fixed/automatic/weighted columns, sortable and resizable headings, row or cell selection, grid lines, and striped rows. |
| Spreadsheet | Typed cells, range selection, clipboard editing, frozen panes, permissions, formatting and custom cell rendering. |
| Editable table cells | Place ordinary editors, buttons, labels, or images inside a cell's scoped layout. |
| Property inspector | Categorized properties, expandable sections, custom value editors, modified-value reset actions, and a resizable name column. |
| Log viewer | Severity filters, text search, follow mode, source-index selection, and copying the selected message. |
| Breadcrumb bar | Root-to-current navigation, sibling menus, and overflow handling for long paths. |

The desktop's file browser contains **4,096 generated records**. The table regression suite also exercises a **million-row table** by visiting only visible rows.

### Layout, meters, and commands

| Widget | What you can build |
| --- | --- |
| Groups | Titled frames or plain recessed containers with scoped child layouts. |
| Tabs | Selectable pages, optional close buttons, and arrows for overflowing tab strips. |
| Splitter | Side-by-side or stacked panes, mouse resizing, arrow keys, and minimum pane sizes. |
| Scroll panel | Two-axis content scrolling with nested wheel handling. |
| Scrollbar | A standalone horizontal or vertical viewport control. |
| Progress bar | Completion as a fraction from zero to one. |
| Level meter | Horizontal or vertical level display with warning/critical thresholds and an optional peak marker. |
| Separator and status | Recessed dividers and status text in ordinary layout flow. |
| Toolbar | Command images, tooltips, checked/disabled states, split menus, separators, and overflow commands. |
| Split button | A default command alongside a dropdown of alternatives. |
| Menu bar and context menu | Nested choices, check marks, disabled items, separators, shortcut captions, and keyboard mnemonics. |
| Custom popup | Application-defined overlay content anchored to a control or rectangle. |

### Windows and complete dialogs

- **MDI windows** support moving, resizing, minimizing, maximizing, closing, Z-order, and modal input. Active title bars use a navy-to-light-blue gradient. Window shadows are optional.
- **Task strips** activate children, restore minimized windows, and recover titles dragged outside the workspace. Cascade and tile commands arrange the workspace.
- **Message boxes** and **Yes/No/Cancel prompts** provide complete modal interactions.
- **Open and Save dialogs** include folder navigation, breadcrumbs, icon/details browsing, filename entry, and overwrite confirmation. A provider callback supplies the files; the application performs storage operations.
- **Display Properties** combines a desktop preview, pattern list, scheme selection, tabs, and live appearance controls.

The gallery's Open and save files page includes an editable document and session-local storage. Properties and time edits a sample window. Toolbars and paths demonstrates navigation, and Reordering and logs combines movable rows with filtered diagnostics.

[Widget gallery source](demos/demo_widgets.h) · [Controls API](API.md#controls) · [Window API](API.md#mdi-windows-menus-and-popups)

## Integrate the header

Copy `w95.h` into your project. Put the implementation in exactly one C translation unit. Set adapter macros before the first include in each file that uses those adapters.

```c
#define W95_IMPLEMENTATION
#define W95_GLFW_OPENGL
#include "w95.h"
```

For a smaller Linux executable, compile the implementation with `-ffunction-sections -fdata-sections` and link the application with `-Wl,--gc-sections`. With GCC and the GNU linker, this discards unused widget and plotting functions. To try it on the gallery, build in a separate directory so Make picks up the new flags.

```sh
make BUILD=build/compact CFLAGS="-O2 -ffunction-sections -fdata-sections" LDFLAGS="-Wl,--gc-sections"
```

Other translation units can include the declarations and submit UI through the same context. Application values survive across frames in ordinary C variables.

```c
#include "w95.h"

typedef struct{
    bool open;
    bool grid;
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
s_w95_rect desktop = w95_client_rect(ctx);
w95_fill(ctx, desktop, w95_style(ctx)->desktop);
w95_workspace(ctx, desktop);
show_preferences(ctx, prefs);
w95_end_frame(ctx);
w95_glfw_render(backend);
glfwSwapBuffers(window);
```

Release application textures, destroy the adapter with `w95_glfw_destroy`, then call `w95_destroy` before tearing down the host window. The demo contains the complete startup, failure, and teardown paths. [Demo source](demos/demo.c)

The API reference covers identity scopes, input ownership, theme settings, layout, the widget families, and the draw format. It includes a custom widget that works through the public API and instructions for implementing platform and rendering backends. [API reference and extension guide](API.md)

## Draw a plot

![The Plot Gallery showing aligned daily candlestick prices and traded volume](docs/plots.png)

Submit a plot anywhere a widget can occupy a layout slot. The plot expands to fill its assigned cell. This example uses the sample indices as X coordinates and lets both axes fit the data.

```c
void show_temperature(s_w95 *ctx){
    static const double readings[] = {18.4, 19.1, 21.7, 20.8, 19.6};

    if(w95_plot_begin(ctx, "Temperature", W95_PLOT_CROSSHAIR | W95_PLOT_TOOLTIPS)){
        w95_plot_axis(ctx, true, 0, (s_w95_axis){.label = "Degrees C"});
        w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Probe A", .marker = W95_MARKER_CIRCLE}, w95_xy(NULL, readings, 5), (s_w95_plot_options){0});
        w95_plot_end(ctx);
    }
}
```

Drag to pan, turn the wheel to zoom at the pointer, Shift-drag to zoom to a rectangle, or double-click to fit. Click a legend entry to toggle a series. The plot uses the ordinary draw buffer and works with a custom renderer. See the [plotting API and custom series example](API.md#plotting) and the [feature comparison with ImPlot](docs/implot-comparison.md).

## Inspect a 3D dataset

[Try Axes and interaction](https://unix-based-system.github.io/W95/?axes) or run `build/demo --axes`. Every 3D example uses the same camera. **Drag** to rotate, **Shift-drag** to pan, and use the **wheel** or **middle drag** to zoom. **Fit** recenters the visible datasets at the current angle. **Reset** or double-click to return to the starting orientation and zoom. Click X, Y or Z to look along that axis. Shift-click looks from the other side.

While you rotate the plot, each scale follows a visible edge of the box. If two numbers would overlap, their text can shift slightly while the tick marks stay at the projected values. An axis viewed end-on can show its range in the corner.

Choose **Data ranges** to switch between a 0–100 cube, signed coordinates, submillimeter dimensions, two mixed-scale datasets and a logarithmic surface. Choose **Visibility**, **Ticks**, **Limits**, **Format** or **Scale** and then X, Y or Z. To see the effect of physical proportions, select the 1000 × 100 × 0.01 example and toggle **Equal XYZ**. The shallow dimension almost disappears at equal scale. Switch it off to inspect variation along Z.

![Axes and interaction with a 0–100 surface and numerical ticks](docs/plots/plot-13-17.png)

[Open the Surface survey](https://unix-based-system.github.io/W95/?scene) or run `build/demo --scene --dark`. Toggle perspective, equal scaling, lighting, wireframe or a moving section. Click two visible samples or faces to compare coordinates and distance. Turn lighting off to read unmodified scalar colors. When space is tight, choose **View**, **Style** or **Section** from the control list. Enlarge the window for more tick labels and frame statistics.

![Survey terrain with samples, a path, a shaded reference sphere and an XYZ label](docs/plots/plot-13-11-dark.png)

Keep the camera and scene in application state. Initialize them once at their final addresses.

```c
s_w95_view3 view = w95_view3_default();
s_w95_scene3 scene = {.view = &view, .fit = true};
view.indicator = true;
view.equal = true;
view.axes[2].label = "Height (m)";
view.axes[2].flags = W95_AXIS_DECIMAL;
view.axes[2].precision = 2;
view.minor_ticks[2] = 3;
view.minor_grid = 4u;
```

In each frame, supply the objects before ending the plot. Each dataset gets its own legend entry. Borrowed arrays and descriptors must live through `w95_plot_end`.

```c
const s_w95_point3 points[] = {{-0.8, -0.5, 0.1}, {0, 0.7, 0.4}, {0.6, -0.4, -0.2}};
s_w95_color_scale scale = {.range = {-1, 1}, .map = w95_colormap(W95_MAP_VIRIDIS)};
const s_w95_object3 objects[] = {
    {.series = {.label = "Path"}, .data = {.kind = W95_3D_LINE, .points = points, .count = 3}},
    {.series = {.label = "Height", .scale = &scale, .marker_size = 5},
     .data = {.kind = W95_3D_SCATTER, .points = points, .count = 3}}
};

if(w95_plot_begin(ctx, "Survey", 0)){
    w95_plot_scene3(ctx, &scene, objects, 2);
    w95_plot_end(ctx);
}
```

The scene consumes `fit` once during plot end. Set it again when the data changes or the user requests a fit. Each scene can share a view or keep an independent camera. See [tick intervals and formats](docs/ticks.md) for units, custom labels and precision. The [camera guide](docs/camera.md) covers arcball controls, fitting, lenses, locks, scale transforms, label formats and measurement. Equal scaling preserves the relative lengths of equal data units on linear axes. Widget dimensions control the available screen space. A perspective lens still foreshortens distant objects.

### Colors, legends and export

For a read-only color key, use `w95_color_scale(ctx, label, minimum, maximum)`. Both this key and the interactive `w95_colorbar` show a solid midpoint color for a constant range.

Before capturing a plot in a scroll panel, compare the plot bounds with `w95_clip_rect(ctx)` while the panel is open. The clip gives the drawing area in desktop pixels even when the content canvas extends beyond the viewport.

- **Fields → Scalar color scales** has 16 maps, custom stops, log normalization and wheel zoom around the cursor. Click the colorbar to reverse the ramp. Share one scale across datasets or give each its own. The scientific palettes use compact samples or approximations. Supply reference stops when exact color matching matters. [Maps, markers and legends](docs/colormaps.md)
- **Plot style** demonstrates marker outlines and legend layout. Click to toggle a dataset, Ctrl-click to isolate and right-click for visibility controls. Stable keys preserve choices across frames. Outside legends reserve space and oversized legends scroll.
- **Save PNG** and **Save JPEG** crop the last submitted plot from the displayed frame. That includes visible decorations and overlapping windows. Render just the scene geometry at a chosen resolution for a transparent PNG. The C API can also stream source XYZ and scalar samples as CSV or triangulated geometry as OBJ. [Plot capture](docs/images.md#save-an-individual-plot) · [Geometry export](docs/geometry-export.md)

[Scene API and examples](docs/plots3d.md) · [3D comparison and limitations](docs/implot3d-comparison.md) · [Interactive source](demos/plots/demo_plot_scene.h) · [Performance](docs/plot-performance.md)

## Plot showcase

![3D surface plot in the Plot Gallery](docs/plots/plot-13-06.png)

Open the gallery to explore **97 examples across 15 tabs**, from a simple trace to vector fields, spectral estimates, projected maps and mixed orthographic or perspective scenes.

```sh
build/demo --gallery
build/demo --gallery --scale 2
```

Plots share the GUI's layout, clipping, textures, and triangle buffers. Mix them with editors and tables, put them in tabs, or arrange linked views in a dashboard.

### Screenshots of every plot

All 97 examples below are rendered inside the Plot Gallery window. Expand a category to see each example with its axes, legends, controls, and window frame.

| Filled contours | 3D surface |
| --- | --- |
| ![Filled contour bands in the Plot Gallery window](docs/plots/plot-12-01.png) | ![3D surface mesh in the Plot Gallery window](docs/plots/plot-13-06.png) |
| Sankey flows | Spectrogram |
| ![Sankey flows in the Plot Gallery window](docs/plots/plot-10-08.png) | ![Spectrogram in the Plot Gallery window](docs/plots/plot-14-04.png) |

<details>
<summary>Standard — 7 examples</summary>

#### Mixed traces

| Classic | Dark |
| --- | --- |
| ![Mixed traces in classic](docs/plots/plot-00-00.png) | ![Mixed traces in dark](docs/plots/plot-00-00-dark.png) |

#### Grouped columns

![Standard: Grouped columns in the Plot Gallery window](docs/plots/plot-00-01.png)

#### Horizontal bars

![Standard: Horizontal bars in the Plot Gallery window](docs/plots/plot-00-02.png)

#### Stems and error bars

![Standard: Stems and error bars in the Plot Gallery window](docs/plots/plot-00-03.png)

#### Horizontal uncertainty

![Standard: Horizontal uncertainty in the Plot Gallery window](docs/plots/plot-00-04.png)

#### Computed envelope

![Standard: Computed envelope in the Plot Gallery window](docs/plots/plot-00-05.png)

#### Single-series bars

![Standard: Single-series bars in the Plot Gallery window](docs/plots/plot-00-06.png)

</details>

<details>
<summary>Statistical — 7 examples</summary>

#### Histogram

![Statistical: Histogram in the Plot Gallery window](docs/plots/plot-01-00.png)

#### Cumulative distribution

![Statistical: Cumulative distribution in the Plot Gallery window](docs/plots/plot-01-01.png)

#### Probability density

![Statistical: Probability density in the Plot Gallery window](docs/plots/plot-01-02.png)

#### Joint histogram

![Statistical: Joint histogram in the Plot Gallery window](docs/plots/plot-01-03.png)

#### Heatmap

![Statistical: Heatmap in the Plot Gallery window](docs/plots/plot-01-04.png)

#### Pie and donut

![Statistical: Pie and donut in the Plot Gallery window](docs/plots/plot-01-05.png)

#### Box and whisker

![Statistical: Box and whisker in the Plot Gallery window](docs/plots/plot-01-06.png)

</details>

<details>
<summary>Specialized — 6 examples</summary>

#### Logic analyzer

![Specialized: Logic analyzer in the Plot Gallery window](docs/plots/plot-02-00.png)

#### Texture and text

![Specialized: Texture and text in the Plot Gallery window](docs/plots/plot-02-01.png)

#### Polar response

![Specialized: Polar response in the Plot Gallery window](docs/plots/plot-02-02.png)

#### Radar comparison

![Specialized: Radar comparison in the Plot Gallery window](docs/plots/plot-02-03.png)

#### Sparklines

![Specialized: Sparklines in the Plot Gallery window](docs/plots/plot-02-04.png)

#### Polygons and bubbles

![Specialized: Polygons and bubbles in the Plot Gallery window](docs/plots/plot-02-05.png)

</details>

<details>
<summary>Financial — 1 example</summary>

#### Price and traded volume

![Financial: Price and traded volume in the Plot Gallery window](docs/plots/plot-03-00.png)

</details>

<details>
<summary>Engineering — 2 examples</summary>

#### Control limits

![Engineering: Control limits in the Plot Gallery window](docs/plots/plot-04-00.png)

#### Pareto analysis

![Engineering: Pareto analysis in the Plot Gallery window](docs/plots/plot-04-01.png)

</details>

<details>
<summary>Real-time — 1 example</summary>

#### Scrolling acquisition

![Real-time: Scrolling acquisition in the Plot Gallery window](docs/plots/plot-05-00.png)

</details>

<details>
<summary>Interactive — 6 examples</summary>

#### Editable measurement

![Interactive: Editable measurement in the Plot Gallery window](docs/plots/plot-06-00.png)

#### Logarithmic

![Interactive: Logarithmic in the Plot Gallery window](docs/plots/plot-06-01.png)

#### Symmetric logarithmic

![Interactive: Symmetric logarithmic in the Plot Gallery window](docs/plots/plot-06-02.png)

#### Custom transform

![Interactive: Custom transform in the Plot Gallery window](docs/plots/plot-06-03.png)

#### Secondary axes

![Interactive: Secondary axes in the Plot Gallery window](docs/plots/plot-06-04.png)

#### Custom ticks

![Interactive: Custom ticks in the Plot Gallery window](docs/plots/plot-06-05.png)

</details>

<details>
<summary>Subplots — 1 example</summary>

#### Linked channels

![Subplots: Linked channels in the Plot Gallery window](docs/plots/plot-07-00.png)

</details>

<details>
<summary>Performance — 5 examples</summary>

#### 1,000 samples

![Performance: 1,000 samples in the Plot Gallery window](docs/plots/plot-08-00.png)

#### 10,000 samples

![Performance: 10,000 samples in the Plot Gallery window](docs/plots/plot-08-01.png)

#### 100,000 samples

![Performance: 100,000 samples in the Plot Gallery window](docs/plots/plot-08-02.png)

#### 1,000,000 samples

![Performance: 1,000,000 samples in the Plot Gallery window](docs/plots/plot-08-03.png)

#### 3D zoom stress test

![A shaded surface at 4× with the Performance window showing frame times, face rejection and allocations](docs/plots/plot-08-04.png)

</details>

<details>
<summary>Plot style — 1 example</summary>

#### Trace appearance

![Plot style: Trace appearance in the Plot Gallery window](docs/plots/plot-09-00.png)

</details>

<details>
<summary>Layouts — 9 examples</summary>

#### Stacked areas

![Layouts: Stacked areas in the Plot Gallery window](docs/plots/plot-10-00.png)

#### Streamgraph

![Layouts: Streamgraph in the Plot Gallery window](docs/plots/plot-10-01.png)

#### Event raster

![Layouts: Event raster in the Plot Gallery window](docs/plots/plot-10-02.png)

#### Broken horizontal bars

![Layouts: Broken horizontal bars in the Plot Gallery window](docs/plots/plot-10-03.png)

#### Confidence ellipse

![Layouts: Confidence ellipse in the Plot Gallery window](docs/plots/plot-10-04.png)

#### Polar bars

![Layouts: Polar bars in the Plot Gallery window](docs/plots/plot-10-05.png)

#### Nested donut

![Layouts: Nested donut in the Plot Gallery window](docs/plots/plot-10-06.png)

#### Packed bubbles

![Layouts: Packed bubbles in the Plot Gallery window](docs/plots/plot-10-07.png)

#### Sankey flows

![Layouts: Sankey flows in the Plot Gallery window](docs/plots/plot-10-08.png)

</details>

<details>
<summary>Projections — 8 examples</summary>

#### Equirectangular

![Projections: Equirectangular in the Plot Gallery window](docs/plots/plot-11-00.png)

#### Aitoff

![Projections: Aitoff in the Plot Gallery window](docs/plots/plot-11-01.png)

#### Hammer

![Projections: Hammer in the Plot Gallery window](docs/plots/plot-11-02.png)

#### Mollweide

![Projections: Mollweide in the Plot Gallery window](docs/plots/plot-11-03.png)

#### Lambert azimuthal

![Projections: Lambert azimuthal in the Plot Gallery window](docs/plots/plot-11-04.png)

#### Mercator

![Projections: Mercator in the Plot Gallery window](docs/plots/plot-11-05.png)

#### Skew-T / log-P

![Projections: Skew-T / log-P in the Plot Gallery window](docs/plots/plot-11-06.png)

#### Curvilinear grid

![Projections: Curvilinear grid in the Plot Gallery window](docs/plots/plot-11-07.png)

</details>

<details>
<summary>Fields — 12 examples</summary>

#### Contour lines

![Fields: Contour lines in the Plot Gallery window](docs/plots/plot-12-00.png)

#### Filled contour bands

![Fields: Filled contour bands in the Plot Gallery window](docs/plots/plot-12-01.png)

#### Triangular contours

![Fields: Triangular contours in the Plot Gallery window](docs/plots/plot-12-02.png)

#### Triangular contour bands

![Fields: Triangular contour bands in the Plot Gallery window](docs/plots/plot-12-03.png)

#### Variable-width quadmesh

![Fields: Variable-width quadmesh in the Plot Gallery window](docs/plots/plot-12-04.png)

#### Curvilinear quadmesh

![Fields: Curvilinear quadmesh in the Plot Gallery window](docs/plots/plot-12-05.png)

#### Triangular mesh outlines

![Fields: Triangular mesh outlines in the Plot Gallery window](docs/plots/plot-12-06.png)

#### Triangular mesh colors

![Fields: Triangular mesh colors in the Plot Gallery window](docs/plots/plot-12-07.png)

#### Quiver

![Fields: Quiver in the Plot Gallery window](docs/plots/plot-12-08.png)

#### Wind barbs

![Fields: Wind barbs in the Plot Gallery window](docs/plots/plot-12-09.png)

#### Streamlines

![Fields: Streamlines in the Plot Gallery window](docs/plots/plot-12-10.png)

#### Scalar color scales

| Classic | Dark |
| --- | --- |
| ![Scalar color scales in classic](docs/plots/plot-12-11.png) | ![Scalar color scales in dark](docs/plots/plot-12-11-dark.png) |

</details>

<details>
<summary>3D — 18 examples</summary>

#### XYZ trajectory

| Classic | Dark |
| --- | --- |
| ![XYZ trajectory in classic](docs/plots/plot-13-00.png) | ![XYZ trajectory in dark](docs/plots/plot-13-00-dark.png) |

#### Point cloud

| Classic | Dark |
| --- | --- |
| ![Point cloud in classic](docs/plots/plot-13-01.png) | ![Point cloud in dark](docs/plots/plot-13-01-dark.png) |

#### 3D columns

| Classic | Dark |
| --- | --- |
| ![3D columns in classic](docs/plots/plot-13-02.png) | ![3D columns in dark](docs/plots/plot-13-02-dark.png) |

#### 3D stems

| Classic | Dark |
| --- | --- |
| ![3D stems in classic](docs/plots/plot-13-03.png) | ![3D stems in dark](docs/plots/plot-13-03-dark.png) |

#### Vector field

| Classic | Dark |
| --- | --- |
| ![Vector field in classic](docs/plots/plot-13-04.png) | ![Vector field in dark](docs/plots/plot-13-04-dark.png) |

#### Wireframe mesh

| Classic | Dark |
| --- | --- |
| ![Wireframe mesh in classic](docs/plots/plot-13-05.png) | ![Wireframe mesh in dark](docs/plots/plot-13-05-dark.png) |

#### Surface mesh

| Classic | Dark |
| --- | --- |
| ![Surface mesh in classic](docs/plots/plot-13-06.png) | ![Surface mesh in dark](docs/plots/plot-13-06-dark.png) |

#### Contour lines

| Classic | Dark |
| --- | --- |
| ![Contour lines in classic](docs/plots/plot-13-07.png) | ![Contour lines in dark](docs/plots/plot-13-07-dark.png) |

#### Filled contour bands

| Classic | Dark |
| --- | --- |
| ![Filled contour bands in classic](docs/plots/plot-13-08.png) | ![Filled contour bands in dark](docs/plots/plot-13-08-dark.png) |

#### Voxels

| Classic | Dark |
| --- | --- |
| ![Voxels in classic](docs/plots/plot-13-09.png) | ![Voxels in dark](docs/plots/plot-13-09-dark.png) |

#### Triangulated terrain

| Classic | Dark |
| --- | --- |
| ![Triangulated terrain in classic](docs/plots/plot-13-10.png) | ![Triangulated terrain in dark](docs/plots/plot-13-10-dark.png) |

#### Surface survey

| Classic | Dark |
| --- | --- |
| ![Surface survey in classic](docs/plots/plot-13-11.png) | ![Surface survey in dark](docs/plots/plot-13-11-dark.png) |

#### Image and section planes

| Classic | Dark |
| --- | --- |
| ![Image and section planes in classic](docs/plots/plot-13-12.png) | ![Image and section planes in dark](docs/plots/plot-13-12-dark.png) |

#### Solid geometry

| Classic | Dark |
| --- | --- |
| ![Solid geometry in classic](docs/plots/plot-13-13.png) | ![Solid geometry in dark](docs/plots/plot-13-13-dark.png) |

#### Linked cameras

| Classic | Dark |
| --- | --- |
| ![Linked cameras in classic](docs/plots/plot-13-14.png) | ![Linked cameras in dark](docs/plots/plot-13-14-dark.png) |

#### 100,000 samples

| Classic | Dark |
| --- | --- |
| ![100,000 samples in classic](docs/plots/plot-13-15.png) | ![100,000 samples in dark](docs/plots/plot-13-15-dark.png) |

#### Elevation study

| Classic | Dark |
| --- | --- |
| ![Elevation study in classic](docs/plots/plot-13-16.png) | ![Elevation study in dark](docs/plots/plot-13-16-dark.png) |

#### Axes and interaction

| Classic | Dark |
| --- | --- |
| ![Axes and interaction in classic](docs/plots/plot-13-17.png) | ![Axes and interaction in dark](docs/plots/plot-13-17-dark.png) |

</details>

<details>
<summary>Analysis — 13 examples</summary>

#### Violin density

![Analysis: Violin density in the Plot Gallery window](docs/plots/plot-14-00.png)

#### Hexagonal binning

![Analysis: Hexagonal binning in the Plot Gallery window](docs/plots/plot-14-01.png)

#### Empirical distribution

![Analysis: Empirical distribution in the Plot Gallery window](docs/plots/plot-14-02.png)

#### Weighted histogram

![Analysis: Weighted histogram in the Plot Gallery window](docs/plots/plot-14-03.png)

#### Spectrogram

![Analysis: Spectrogram in the Plot Gallery window](docs/plots/plot-14-04.png)

#### Magnitude spectrum

![Analysis: Magnitude spectrum in the Plot Gallery window](docs/plots/plot-14-05.png)

#### Angle spectrum

![Analysis: Angle spectrum in the Plot Gallery window](docs/plots/plot-14-06.png)

#### Unwrapped phase spectrum

![Analysis: Unwrapped phase spectrum in the Plot Gallery window](docs/plots/plot-14-07.png)

#### Power spectral density

![Analysis: Power spectral density in the Plot Gallery window](docs/plots/plot-14-08.png)

#### Cross spectral density

![Analysis: Cross spectral density in the Plot Gallery window](docs/plots/plot-14-09.png)

#### Magnitude-squared coherence

![Analysis: Magnitude-squared coherence in the Plot Gallery window](docs/plots/plot-14-10.png)

#### Autocorrelation

![Analysis: Autocorrelation in the Plot Gallery window](docs/plots/plot-14-11.png)

#### Cross-correlation

![Analysis: Cross-correlation in the Plot Gallery window](docs/plots/plot-14-12.png)

</details>

### Traces, bars, and measurement

| Plot | Variants and combinations |
| --- | --- |
| Line | Connected traces, separate segments, closed loops, optional markers, baseline fills, and solid/dashed/dotted strokes. |
| Scatter | Point clouds and per-sample styling on supported XY items. |
| Stairs | Pre-step and post-step traces, including filled steps. |
| Shaded region | Fill to a baseline or between two curves sharing X coordinates. |
| Bars | Vertical and horizontal bars with a configurable baseline and width. |
| Grouped and stacked bars | Multiple series per category, with independent positive and negative stacks. |
| Stems | Discrete measurements rising from a baseline. |
| Error bars | Horizontal or vertical uncertainty with symmetric or asymmetric distances. |
| Reference lines | Horizontal and vertical limits spanning the viewport. |
| Bubbles | XY positions with radii expressed in plot units. |
| Polygons | Filled convex shapes and simple concave outlines. |
| Digital signals | Logic-analyzer lanes with automatically stacked channels. |
| Sparklines | Compact standalone traces for tables and status panels. |
| Image and text overlays | Application textures, UV selection, tint, text offsets, vertical labels, annotations, and axis tags. |

### Statistics, finance, and quality

| Plot | What it shows |
| --- | --- |
| Histogram | Explicit or statistically chosen bins, counts, density, cumulative values, and horizontal orientation. |
| Weighted histogram | Explicit unequal-width bins with optional observation weights. |
| Two-dimensional histogram | Paired observations accumulated into count or density cells. |
| Heatmap | A rectangular scalar array with a colormap and optional cell labels. |
| Box and whisker | Precomputed median, quartiles, and whisker summaries. |
| Violin | Mirrored Gaussian kernel density estimates. |
| Hexbin | Dense paired observations accumulated into hexagonal cells. |
| ECDF | Exact empirical or complementary cumulative distributions. |
| Confidence ellipse | Mean and covariance of paired observations at a chosen Gaussian probability contour. |
| Candlesticks and volume | OHLC prices combined with traded volume and aligned time axes. |
| Control chart | Measurements, center line, control limits, and specification limits. |
| Pareto | Descending bars with a cumulative curve, optionally using a secondary percentage axis. |

### Radial charts and chart layouts

| Plot | What it shows |
| --- | --- |
| Pie and donut | Weighted slices, optional labels/borders, hover explosion, and configurable starting angle. |
| Nested donut | Independently normalized rings for grouped categories. |
| Polar curve | Radius against angle. |
| Radar | Multiple profiles around named spokes. |
| Polar bars | Angular sectors with radial heights. |
| Stacked area | Positive and negative layers around a zero baseline. |
| Streamgraph | Centered or wiggle-baseline stacked layers. |
| Event raster | Discrete occurrences arranged in lanes. |
| Broken bars | Start-and-duration intervals for schedules, activity, and timing traces. |
| Packed bubbles | A disk-packing layout with area proportional to each positive value. |
| Sankey | Weighted flow ribbons through a directed acyclic graph. |

### Scalar fields, meshes, and flow

| Plot | Supported geometry |
| --- | --- |
| Contour lines | Scalar levels on rectangular grids, including saddle handling. |
| Filled contour bands | Color intervals between scalar levels. |
| Triangular contours | Lines or filled bands on indexed triangular meshes. |
| Quadmesh | Per-cell colors on variable-width rectangular or curvilinear grids, with optional outlines. |
| Triangular mesh | Indexed edges or scalar-colored triangles. |
| Quiver | Vector arrows positioned at XY origins. |
| Wind barbs | Meteorological wind symbols, including calm circles, feathers, and pennants. |
| Streamlines | Seeded integration through a rectilinear vector field, with optional tracing in both directions. |

### Signals and spectral analysis

| Plot | Analysis |
| --- | --- |
| Magnitude spectrum | One-sided amplitude corrected for window gain. |
| Angle spectrum | Fourier angles between −π and π. |
| Unwrapped phase | Phase along increasing frequency. |
| Power spectral density | Welch-averaged power per hertz. |
| Cross spectral density | Averaged two-channel cross spectrum, shown as magnitude, real part, or imaginary part. |
| Coherence | Magnitude-squared coherence between two channels. |
| Spectrogram | Time/frequency colormap of segment power spectral density. |
| Autocorrelation | A signal's similarity to delayed copies of itself. |
| Cross-correlation | Similarity and delay between two signals. |

The spectral API accepts real-valued sample views, sample rate, transform length, hop size, mean removal, and Hann or rectangular windows. The gallery includes a two-tone signal, delayed impulses, paired sensor channels, and a frequency sweep.

### Maps and projected coordinates

Choose **equirectangular, Aitoff, Hammer, Mollweide, Lambert azimuthal, or Mercator** projection for geographic paths and coordinate grids. The gallery also includes **skew-T/log-pressure** soundings and a **custom curvilinear grid**. Projected paths and graticules participate in the ordinary plot pipeline.

### 3D scenes

| Layer | Example |
| --- | --- |
| XYZ line | A helical trajectory in space. |
| Scatter | A point cloud with markers. |
| Columns | Heights above or below a Z baseline. |
| Stems | Discrete XYZ samples connected to a baseline. |
| Arrows | A spatial vector field. |
| Wireframe | Rows/columns of a terrain grid or indexed triangular edges. |
| Surface | A filled grid or indexed triangular terrain. |
| Contours | Elevation lines cut through a surface. |
| Filled bands | Surface regions colored by elevation interval. |
| Voxels | Occupied boxes in a sparse volume. |
| Triangles and quads | Independently styled faces or arbitrary section planes. |
| Text and image | Upright text at visible XYZ anchors and perspective-correct RGBA planes. |
| Indexed solids | Spheres, discs, cones, cylinders and frusta with optional normals. |

The first eleven examples use `w95_plot_spatial` with a Z-up orthographic camera and CPU depth ordering. Its ordering can be approximate for intersecting surfaces. The final six use `w95_plot_scene3` for per-pixel opaque depth tests, independent dataset styles, scalar inspection and selection. Meshes can use flat or interpolated lighting, per-face or per-vertex colors, outlines and backface culling.

**Limits.** The interactive raster uses stipple coverage for transparency. Thick strokes and face picks have finite pixel resolution. Use the original vertices for exact measurements. The clipping box and up to six additional planes cut visible geometry without constructing caps. Volumetric ray marching, isosurface extraction, analytic ray queries and automatic 3D mesh reduction are outside the current API. See the [capability matrix](docs/implot3d-comparison.md).

### Interaction and dashboards

| Action | Default control |
| --- | --- |
| Pan | Left-drag inside the plot. |
| Zoom around the pointer | Mouse wheel. |
| Zoom to a rectangle | Shift-drag. |
| Restrict to X / Y | Ctrl / Alt. |
| Fit data | Double-click, or F with the plot focused. |
| Plot menu | Right-click. |
| Show or hide a series | Click its legend entry. |

Enable crosshairs, pointer coordinates, nearest-sample feedback, and tooltips. Add draggable points, reference lines, and rectangles. Use up to three X and three Y axes, with linear, logarithmic, symmetric-log, UTC-time, categorical, or custom transforms.

Subplot grids offer adjustable row/column proportions, shared margins, linked primary axes, shared crosshairs, and an optional common legend. Series support colormaps, opacity, markers, and drawing order. The Plot style tab exposes line appearance and antialiasing controls.

### Streaming and large datasets

Numeric views accept floats, doubles, signed/unsigned integers, byte strides, circular offsets, and computed getters. The real-time example follows a ring-buffer acquisition stream. The performance page compares **1,000, 10,000, 100,000, and 1,000,000 samples**, with optional downsampling and zooming into individual sections. Sorted X sources can use binary search and line envelopes preserve first/minimum/maximum/last samples per pixel column.

Dense float and double circular buffers are scanned in contiguous sections, including independently wrapped channels. Downsampled markers honor the overhang option, and line plots preserve connections across skipped NaN samples. Grid layouts reuse automatic cell positions across frames, while fully visible captions share draw batches with nearby controls.

[Plot API and custom-series example](API.md#plotting) · [Plot gallery source](demos/demo_gallery.h) · [Feature comparison with ImPlot](docs/implot-comparison.md)

### Measured performance

Run `build/demo --stress` or choose **Plot Gallery → Performance → 3D zoom stress test**. Select a magnification from 1× through 100,000×. Toggle **Orbit** for camera movement, **Edges** for mesh strokes or **Cache** for reuse when the view is stationary. **Diagnostics** opens the frame history and reports GUI and backend times, clipped interaction regions, 3D face rejections, cache hits and memory. Applications can opt in with [`W95_DIAGNOSTICS`](API.md#frame-diagnostics).

The [rendering review and reproducible benchmarks](docs/performance.md) cover fresh scene renders, full-resolution 2D traces, scientific images, layers, editors and all five themes. At 32× zoom, an edged mesh with 73,728 triangles took **25.84 ms per CPU redraw**, down from 70.79 ms on the same machine. At 100,000× the shaded surface took 13.51 ms, down from 18.28 ms. In the 1,024-label grid, shared clipping reduced draw commands from 1,024 to 16 with the same vertex count. The expanded 100,000-node tree used 512 KiB less scratch memory.

In an earlier Linux x86-64 comparison, rejecting offscreen geometry before sorting reduced CPU frame construction for a mostly clipped million-point orthographic cloud from 309.804 to 23.571 ms. Retained W95 memory fell from 135,168,202 to 2,000,106 bytes. A separate scrolling table test used 26.2% less retained memory. Node graph setup made 24.6% fewer allocations but retained 41,536 additional bytes. These measurements exclude GPU rendering. The 2D line and general UI timings varied. See [plot workloads and reproduction](docs/plot-performance.md) and [UI benchmarks](docs/ui-performance.md).

For a stationary depth-tested scene, set a nonzero data revision and increment it whenever borrowed data changes. The [scene cache](docs/scene-cache.md) trades roughly 16 bytes per pixel per plot for reuse of color, depth and IDs. Keep revision zero for continuously changing data. Fixed gallery datasets reuse the last image after you stop zooming. The [voxel benchmark](docs/scene-cache.md#zoom-and-redraw-cost) measures the cost of a fresh render at several magnifications.

When a window closes, release its cached scene without drawing the window again. Save the plot ID in the window state during submission. The application still owns any uploaded texture.

```c
if(w95_plot_begin(ctx, "Survey", 0)){
    window->plot_id = w95_plot_id(ctx);
    w95_plot_scene3(ctx, &scene, objects, count);
    w95_plot_end(ctx);
}

if(closing){
    w95_scene3_drop_cache(ctx, window->plot_id);
}
```

### Every live plot-gallery example

The following names match the gallery's selectors.

| Gallery tab | Examples |
| --- | --- |
| Standard | Mixed traces; Grouped columns; Horizontal bars; Stems and error bars; Horizontal uncertainty; Computed envelope; Single-series bars |
| Statistical | Histogram; Cumulative distribution; Probability density; Joint histogram; Heatmap; Pie and donut; Box and whisker |
| Specialized | Logic analyzer; Texture and text; Polar response; Radar comparison; Sparklines; Polygons and bubbles |
| Financial | Price and traded volume |
| Engineering | Control limits; Pareto analysis |
| Real-time | Scrolling acquisition |
| Interactive | Editable measurement; Logarithmic; Symmetric logarithmic; Custom transform; Secondary axes; Custom ticks |
| Subplots | Linked channels |
| Performance | 1,000 samples; 10,000 samples; 100,000 samples; 1,000,000 samples and 3D zoom stress test |
| Plot style | Trace appearance |
| Layouts | Stacked areas; Streamgraph; Event raster; Broken horizontal bars; Confidence ellipse; Polar bars; Nested donut; Packed bubbles; Sankey flows |
| Projections | Equirectangular; Aitoff; Hammer; Mollweide; Lambert azimuthal; Mercator; Skew-T / log-P; Curvilinear grid |
| Fields | Contour lines; Filled contour bands; Triangular contours; Triangular contour bands; Variable-width quadmesh; Curvilinear quadmesh; Triangular mesh outlines; Triangular mesh colors; Quiver; Wind barbs; Streamlines; Scalar color scales |
| 3D | XYZ trajectory; Point cloud; 3D columns; 3D stems; Vector field; Wireframe mesh; Surface mesh; Contour lines; Filled contour bands; Voxels; Triangulated terrain; Surface survey; Image and section planes; Solid geometry; Linked cameras; 100,000 samples; Elevation study; Axes and interaction |
| Analysis | Violin density; Hexagonal binning; Empirical distribution; Weighted histogram; Spectrogram; Magnitude spectrum; Angle spectrum; Unwrapped phase spectrum; Power spectral density; Cross spectral density; Magnitude-squared coherence; Autocorrelation; Cross-correlation |

## Verification

| Target | What it exercises |
| --- | --- |
| `make test` | Backend-independent image, GUI and plotting tests. Covers transforms, projection seams, 3D depth ordering, contour boundaries, spectral normalization, fitting, tick generation, clipping, histogram boundaries, strides, ring offsets, peak-preserving downsampling, subplot layout, input capture, focus, window management, popups, menus, UTF-8 editing, virtualization of a million-row table, clipping, buffer reuse, and allocation failure recovery. |
| `make test-styles` | Presets, scoped overrides, callbacks, font roles, engineering colors, theme files and editor interactions. Included in `make test`. |
| `make themes-smoke` | Render the desktop and style editor with all five presets at six zoom levels. Requires a GLFW display. |
| `make bench-styles` | Time 100,000 preset switches with a live plot style. |
| `make test-science` | Themes, colors, legends, cameras, depth, clipping, picking, cache invalidation and image, CSV and OBJ exports. Included in `make test`. |
| `make test-optional` | 26 C99 and C++11 configurations covering feature exclusions, font combinations and scalar fallback. |
| `make test-application`, `make test-studio` | Transactions, validation, presets, input replay, actions, controls, timeline, curves, console, assets and merge decisions. Included in `make test`. |
| `make test-analysis`, `make bench-history` | Statistical and engineering checks, numerical sampling, mesh reuse and rolling texture updates. |
| `make test-drawing`, `make bench-drawing` | Software pixel tests, split and full repaints, theme references, transformed paths, SVG icons, PDF and page export. The benchmark times framebuffer rendering. |
| `make lab-smoke` | Render all 16 Framework Lab pages at two scales in every built-in theme. |
| `make test-sdl3`, `make test-minifb` | Optional adapter tests. See [dependencies and build flags](docs/software.md#desktop-presentation). |
| `make bench-plots`, `make bench-ui` | CPU times and allocations for dense plots, simultaneous plots, meshes, cached scenes and 15 UI workloads including all themes. |
| `make bench-zoom` | Measure fresh 3D renders, median and tail times, coverage and checksums from 1× to 100,000×. No display required. |
| `make test-nodes` | Graph mutations, layout, cycles, nested groups, dependency traversal, input restrictions, independent canvases, export and culling in a 10,000-node chain. Included in `make test`. |
| `make nodes-smoke` | Render both studio diagrams in a hidden GLFW window. Run `build/demo-nodes --capture editor.png trace.png` to save both views. |
| `make test-images` | Native PNG and JPEG tests, including malformed inputs, allocation failures, padded rows, transparency and file handling. |
| `make test-resample` | Fractional coverage, reconstruction kernels, zoom and pan, format conversion, missing data, allocation recovery and residual aliasing. Included in `make test`. |
| `make bench-resample` | Single-threaded viewport measurements from a 4300 × 4300 double image. |
| `make bench-resample-large` | Compare area averaging with and without a cache for a value computed from multichannel samples. Requires about 1.2 GiB free memory. |
| `make test-image-config` | Build and run 33 combinations with a C99 compiler, C++11 linker and Python 3. |
| `make test-image-interop` | Independent decoding and encoding checks using Python and Pillow. Use `IMAGE_FILES="photo.png photo.jpg"` to include local inputs. |
| `make test-gl` | Surfaceless Mesa/EGL framebuffer readback, texture upload, heatmap cells and thin-line coverage at two scales, and restoration of host OpenGL state. Also requires EGL development headers, available as `libegl-dev` on Debian and Ubuntu. |
| `make test-presentations` | Run portable frame, focus, docking, close and saved-layout tests. Included in `make test`. |
| `make test-glfw-presentations` | Check native windows, focus, shared textures, framebuffer pixels and cleanup on a graphical desktop with a window manager. |
| `make surfaces-smoke` | Detach ten example windows together, change theme, restore the layout and verify retained state. |
| `make bench-presentations` | Measure UI work, GL submission and swaps with stationary and moving content. Opens native windows. |
| `make test-glfw-focus` | Optional headless GLFW 3.4 check for lost focus, rapid regain, drag cancellation and host callback restoration. |
| `make smoke` | Renders three frames each of Desktop Explorer and the integrated Node Editor in hidden GLFW windows and checks for errors. |
| `make widgets-smoke` | Renders all widget families in a hidden GLFW window at two GUI scales, including the combined workspace. |
| `make gallery-smoke` | Opens a hidden GLFW window, exercises the gallery examples at two window sizes and GUI scales, and checks the emitted geometry and OpenGL status. Also starts a compact dark survey at 2× scale. |
| `make clean` | Remove the root `demo` executable and known Makefile outputs from the selected build directory. |
| `make distclean` | Delete the root `demo` executable and the entire default `build/` directory, including any local files inside it. Refuses custom `BUILD` paths. |

The Linux build enables `-std=c99 -Wall -Wextra -Wpedantic`. To reproduce the strict build in a fresh output directory, run `make BUILD=build/strict CFLAGS='-O2 -Werror' all test test-gl`. The [focus review](docs/focus.md) covers the input tests and Windows x86 and x86-64 object builds. The [earlier verification record](docs/verification.md) covers GCC, Clang, WebAssembly and WebGL 2. Windows runtime, macOS and ARM remain unverified.

For memory-safety checks on a supported C compiler, build the public-header suite with instrumentation.

```sh
make BUILD=build/sanitize CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined' test
```

The extended tests exercise a 160,000-level hierarchy, variable-height virtual lists with up to `INT_MAX` rows, 100,000-line source files, stable selection across suggestion reordering, and allocation failures during model changes.

The two reference libraries [ImPlot](docs/implot-comparison.md) and [ImPlot3D](docs/implot3d-comparison.md) guided the capability review. The W95 plotting code is native C99 and requires neither library nor Dear ImGui. See [palette attribution](docs/colormaps.md#choose-a-map) for the scalar color sources.

## License

The project is licensed under the [MIT License](LICENSE), except for the third-party components described below.

## Font and third-party licenses

The shared 256 × 512 alpha atlas embeds a proportional Liberation Sans Regular font for GUI controls and a fixed-advance Liberation Mono Regular font for source text. Both are pre-rasterized at 12 pixels. The font texture is generated from `w95.h` at startup. Both sets of glyphs carry the SIL Open Font License 1.1 and the original copyright notices. [Embedded font license and attribution](docs/font-license.md)

The optional platform adapter links against the host’s GLFW installation. GLFW is distributed under the zlib/libpng license. [GLFW license](https://www.glfw.org/license.html)
