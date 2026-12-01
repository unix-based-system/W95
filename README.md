# w95

A single-header, immediate-mode GUI library written in C99. Each frame, the application submits windows and widgets to an explicit context. The core handles layout, input, focus, and window ordering, then emits clipped, textured triangles. The bundled GLFW and desktop OpenGL adapters can be enabled independently.

> Classic desktop controls, scientific plotting, live data, and 3D scenes in one C99 header.

[Widget showcase](#widget-showcase) · [Plot showcase](#plot-showcase) · [Build and run](#build-and-run-on-linux) · [Integration](#integrate-the-header) · [API reference](API.md)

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

## Widget showcase

Open the live gallery and try the controls directly.

```sh
build/demo --widgets
build/demo --widgets --scale 2
```

The gallery contains **16 widget families**. Application values live in ordinary C variables, so the same controls can drive a settings dialog, file browser, instrument panel, editor, or data viewer.

### Text, buttons, and choices

| Widget | What you can build |
| --- | --- |
| Labels | UTF-8 captions, left/center/right alignment, explicit line breaks, word wrapping, and foreground/background colors. |
| Value labels | Bold numeric readouts with whole-pixel scaling that adapts to the available space. |
| Image labels | Texture-backed pictures with optional captions, alignment, and proportional fitting. |
| Push buttons | Ordinary, default-action, and text buttons. |
| Image buttons | Commands with application-supplied icons or pictures. |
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

[Widget gallery source](demo_widgets.h) · [Controls API](API.md#controls) · [Window API](API.md#mdi-windows-menus-and-popups)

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

## Plot showcase

![Financial plotting with aligned candlesticks and volume](docs/plots.png)

Open the gallery to explore **88 examples across 15 tabs**, from a simple trace to vector fields, spectral estimates, projected maps, and orthographic 3D scenes.

```sh
build/demo --gallery
build/demo --gallery --scale 2
```

Plots share the GUI's layout, clipping, textures, and triangle buffers. Mix them with editors and tables, put them in tabs, or arrange linked views in a dashboard.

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

Orbit with the gallery's azimuth and elevation controls, choose a view, and combine layers within one scene. The orthographic Z-up camera projects into the existing 2D triangle renderer. Geometry is depth ordered; heavily intersecting surfaces can have approximate occlusion within the scene's work limits.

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

[Plot API and custom-series example](API.md#plotting) · [Plot gallery source](demo_gallery.h) · [Feature comparison with ImPlot](docs/implot-comparison.md)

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
| Performance | 1,000 samples; 10,000 samples; 100,000 samples; 1,000,000 samples |
| Plot style | Trace appearance |
| Layouts | Stacked areas; Streamgraph; Event raster; Broken horizontal bars; Confidence ellipse; Polar bars; Nested donut; Packed bubbles; Sankey flows |
| Projections | Equirectangular; Aitoff; Hammer; Mollweide; Lambert azimuthal; Mercator; Skew-T / log-P; Curvilinear grid |
| Fields | Contour lines; Filled contour bands; Triangular contours; Triangular contour bands; Variable-width quadmesh; Curvilinear quadmesh; Triangular mesh outlines; Triangular mesh colors; Quiver; Wind barbs; Streamlines |
| 3D | XYZ trajectory; Point cloud; 3D columns; 3D stems; Vector field; Wireframe mesh; Surface mesh; Contour lines; Filled contour bands; Voxels; Triangulated terrain |
| Analysis | Violin density; Hexagonal binning; Empirical distribution; Weighted histogram; Spectrogram; Magnitude spectrum; Angle spectrum; Unwrapped phase spectrum; Power spectral density; Cross spectral density; Magnitude-squared coherence; Autocorrelation; Cross-correlation |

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
