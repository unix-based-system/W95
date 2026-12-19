# Exporting XYZ data and triangle meshes

Use `w95_geometry_export(object, format, write, user)` to stream one source dataset as CSV or Wavefront OBJ. The function works outside a frame without a W95 context, renderer, file API or image codec. It is included unless `W95_NO_SCENE3` is defined.

| Argument | Contract |
| --- | --- |
| `const s_w95_object3 *object` | One scene object with XYZ positions in `data.points` or the three typed, strided or callback-backed `x`, `y`, `z` views. The input and referenced storage belong to the caller. Keep them valid and unchanged until the export returns. |
| `e_w95_geometry_format format` | Choose `W95_GEOMETRY_CSV` or `W95_GEOMETRY_OBJ`. Both use source coordinates in original units. Visibility, selection, clipping, camera and theme have no effect. |
| `w95_geometry_write_fn write` | Required callback with signature `bool write(void *user, const char *text, size_t bytes)`. Each call supplies a complete borrowed line including the line feed. The count excludes the terminating null byte. Copy the line to retain it. Return true to continue or false to stop immediately. |
| `void *user` | Application state passed unchanged to each callback. May be null. |

The result is true after all lines have been accepted. Invalid descriptors, unsupported geometry, malformed indices, incompatible decimal separators, formatting failures, nonfinite OBJ vertices or a rejected line return false. Index ranges and repeated vertex indices within a triangle are checked before the first write. Geometric degeneracy and manifold topology are the application's responsibility. A late failure can leave partial output, so publish the destination only after success.

W95 uses a bounded line buffer and makes no heap allocations of its own. Numeric output uses C99 `%.17g` for binary64 round trips. Use the C numeric locale with a period as the decimal separator. W95 leaves the process locale unchanged.

* **CSV** starts with `x,y,z,scalar` and emits one record per source position, in logical order. The scalar is the corresponding `object->scalar` value when provided and otherwise the original Z. Empty point sets emit the header only. Nonfinite samples retain the C library's textual representation, preserving row alignment. For arrows or bars, these rows contain the supplied positions, without generated tips or box corners.
* **OBJ** accepts nonempty `W95_3D_SURFACE`, `W95_3D_WIREFRAME`, `W95_3D_TRIANGLES` and `W95_3D_QUADS` geometry. It writes one `v` line per position followed by one-based triangular `f` lines. Indexed meshes preserve winding and vertex sharing. Quads and row-major grids use the renderer's diagonal. Output includes geometry only, without textures, normals, colors or materials.

## Runnable C99 example

Save this as `export.c` beside `w95.h`. Run `cc -std=c99 export.c -lm -o export`, then `./export > sample.csv` or `./export obj > sample.obj`. Only the example's callback accesses the output stream.

```c
#define W95_IMPLEMENTATION
#include "w95.h"
#include <stdio.h>
#include <string.h>

/*========================================================================*/

static bool write_line(void *user, const char *text, size_t bytes){
    return fwrite(text, 1, bytes, user) == bytes;
}

/*========================================================================*/

int main(int argc, char **argv){
    const s_w95_point3 points[] = {{0, 0, 0}, {2, 0, 0}, {0, 1, 0.5}};
    const double temperatures[] = {298.15, 299.0, 302.25};
    const s_w95_object3 sample = {
        .data = {.kind = W95_3D_TRIANGLES, .points = points, .count = 3},
        .scalar = w95_values(temperatures, 3)
    };
    e_w95_geometry_format format = argc > 1 && !strcmp(argv[1], "obj") ? W95_GEOMETRY_OBJ : W95_GEOMETRY_CSV;
    bool ok = w95_geometry_export(&sample, format, write_line, stdout);

    return ok && fflush(stdout) == 0 ? 0 : 1;
}
```

See [the export tests](../tests/geometry_export.c) for a bounded memory writer, interleaved data, index validation and callback cancellation.
