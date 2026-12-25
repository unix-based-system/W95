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
| `W95_NO_NODES` | Retained node graph, canvas, layout and graph exports | Other widgets, including hierarchy, trees and plots |
| `W95_NO_RESAMPLE` | CPU resampler, source and sampling descriptors, filter planning and cache | Image widgets, raw textures, native encoders and decoders |
| `W95_NO_SCENE3` | Interactive scene camera and depth-rendered scene API | Orthographic `w95_plot_spatial`, `w95_project3`, caller-owned raster primitives and 2D plotting |
| `W95_NO_IMAGES` | Native bitmap/codec API and associated renderer upload and capture adapters | Texture widgets, raw texture upload and the separate CPU resampler |

Each switch removes the corresponding declarations and implementation. Guard calls and optional type references in the application as well. The showcase applications use the features they demonstrate. Build them with the defaults. The narrower [codec switches](images.md) can omit file access or individual PNG and JPEG directions. Disabling image file helpers does not remove independent file operations such as SVG node export.

Two additional font switches preserve the public selection API. `W95_NO_TRUETYPE` omits the outline parser and rasterizer. External registration returns `W95_FONT_INVALID`. `W95_NO_EMBEDDED_FONTS` excludes the two bitmap collections, leaving a small replacement box and the white brush. Select a custom UI font and set a face for the code editor before drawing. The renderer still needs the static coverage texture. `W95_NO_IMAGES` and `W95_NO_PNG_DECODE` omit compressed registration. The ordinary memory and file loaders are independent of image support.

From the repository root, run `python3 tests/optional.py` to compile the C99 implementation and link a C++11 caller in all 16 combinations of these four switches and four additional font configurations. The caller creates a GUI context, exercises the remaining optional facilities, submits a button and a scatter plot, and checks the draw buffer. `make test-image-config` separately covers codec configurations. Set `CC` and `CXX` to select a compiler pair.
