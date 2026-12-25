# Optional subsystems

The default build includes the portable core, CPU image facilities, plots and node editor. Define exclusions before the first include in each translation unit. Keep configuration consistent across C and C++ sources. Compile the implementation once as C99.

```c
#define W95_NO_NODES
#define W95_NO_RESAMPLE
#define W95_NO_SCENE3
#define W95_IMPLEMENTATION
#include "w95.h"
```

| Exclusion | Removed | Still available |
| --- | --- | --- |
| `W95_NO_NODES` | Retained node graph, node editor, graph layout and graph exports | Other widgets, including the 2D drawing canvas and layer viewer |
| `W95_NO_RESAMPLE` | CPU resampler, scientific image viewer, ROI analysis and related exports | Basic image transforms, texture widgets, native encoders and decoders |
| `W95_NO_SCENE3` | Interactive scene camera, depth-rendered scenes, model viewer, gizmo and geometry exchange | Orthographic `w95_plot_spatial`, `w95_project3`, caller-owned raster primitives and 2D plotting |
| `W95_NO_GEOMETRY_IMPORT` | OBJ, CSV and STL readers | Scene rendering, model viewer and geometry writers |
| `W95_NO_IMAGES` | Native bitmap/codec API, image encoding helpers and associated capture adapters | Texture widgets, managed RGBA surfaces, CPU resampling, scientific viewer and CSV data writers |

Each switch removes the corresponding declarations and implementation. Guard calls and optional type references in the application as well. The showcase applications use the features they demonstrate. Build them with the defaults. The narrower [codec switches](images.md) can omit file access or individual PNG and JPEG directions. Disabling image file helpers does not remove independent file operations such as SVG node export.

Two additional font switches preserve the public selection API. `W95_NO_TRUETYPE` omits the outline parser and rasterizer. External registration returns `W95_FONT_INVALID`. `W95_NO_EMBEDDED_FONTS` excludes the two bitmap collections, leaving a small replacement box and the white brush. Select a custom UI font and set a face for the code editor before drawing. The renderer still needs the static coverage texture. `W95_NO_IMAGES` and `W95_NO_PNG_DECODE` omit compressed registration. The ordinary memory and file loaders are independent of image support.

From the repository root, run `python3 tests/optional.py` to compile the C99 implementation and link a C++11 caller in 21 configurations. These cover all 16 combinations of the nodes, resampling, image codec and scene switches, one without geometry import and four additional font configurations. The caller creates a GUI context, exercises the remaining optional facilities, submits a button and a scatter plot, and checks the draw buffer. `make test-image-config` separately covers codec configurations. Set `CC` and `CXX` to select a compiler pair.
