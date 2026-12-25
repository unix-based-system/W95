# Exporting XYZ data and triangle meshes

Use `w95_geometry_export(object, format, write, user)` to stream one source dataset as CSV, Wavefront OBJ, ASCII STL or binary STL. See [importing geometry](geometry-import.md) for the corresponding bounded readers. The function works outside a frame without a W95 context, renderer, file API or image codec. It is included unless `W95_NO_SCENE3` is defined.

| Argument | Contract |
| --- | --- |
| `const s_w95_object3 *object` | One scene object with XYZ positions in `data.points` or the three typed, strided or callback-backed `x`, `y`, `z` views. The input and referenced storage belong to the caller. Keep them valid and unchanged until the export returns. |
| `e_w95_geometry_format format` | Choose `W95_GEOMETRY_CSV`, `W95_GEOMETRY_OBJ`, `W95_GEOMETRY_STL_ASCII` or `W95_GEOMETRY_STL_BINARY`. All use local source coordinates before `object.transform`. Visibility, selection, clipping, camera and theme have no effect. |
| `w95_geometry_write_fn write` | Required callback with signature `bool write(void *user, const char *text, size_t bytes)`. Each call supplies a borrowed text line including the line feed or a binary STL record. The count excludes the terminating null byte in text modes. Binary records can contain embedded zeros. Copy the bytes to retain them. Return true to continue or false to stop immediately. |
| `void *user` | Application state passed unchanged to each callback. May be null. |

The result is true after all records have been accepted. Invalid descriptors, unsupported geometry, malformed indices, incompatible decimal separators, formatting failures, nonfinite mesh vertices or a rejected record return false. Index ranges and repeated vertex indices within a triangle are checked before the first write. Geometric degeneracy and manifold topology are the application's responsibility. A late failure can leave partial output, so publish the destination only after success.

W95 uses a bounded line buffer and makes no heap allocations of its own. Text output uses C99 `%.17g` for binary64 round trips. Use the C numeric locale with a period as the decimal separator. W95 leaves the process locale unchanged.

* **CSV** starts with `x,y,z,scalar` and emits one record per source position, in logical order. The scalar is the corresponding `object->scalar` value when provided and otherwise the original Z. Empty point sets emit the header only. Nonfinite samples retain the C library's textual representation, preserving row alignment. For arrows or bars, these rows contain the supplied positions, without generated tips or box corners.
* **OBJ** accepts nonempty `W95_3D_SURFACE`, `W95_3D_WIREFRAME`, `W95_3D_TRIANGLES` and `W95_3D_QUADS` geometry. It writes one `v` line per position followed by one-based triangular `f` lines. Indexed meshes preserve winding and vertex sharing. Quads and row-major grids use the renderer's diagonal. Output includes geometry only, without textures, normals, colors or materials.

## STL exchange

STL accepts the same source geometry as OBJ. The exporter writes independent facets in input winding order. It derives the normal from each triangle's stored vertices, including any binary32 rounding. Nonfinite coordinates, degenerate triangles and unrepresentable cross products can cause failure. Normals, colors, index sharing and materials from the source are omitted. Units are implicit. Use binary mode when opening a file for binary STL.

* **ASCII** uses the C numeric locale. A file contains a single `solid` and matching `endsolid`. The reader accepts a title of at most 256 bytes with matching whitespace and spelling at both ends, and one or more complete `facet normal`, `outer loop`, three `vertex`, `endloop`, `endfacet` sequences. Keywords are lowercase. Coordinates and normal components must be finite decimal numbers.
* **Binary** requires the usual 32-bit IEEE float representation. The 84-byte header includes a little-endian triangle count. Each 50-byte record contains twelve little-endian binary32 values and two zero attribute bytes. A file with extra bytes, nonzero attributes, an inconsistent count, nonfinite components or an empty mesh is rejected. Output precision is limited to binary32. Use OBJ or ASCII STL for double-precision coordinates.

Both [importers](geometry-import.md) validate facets and ignore supplied normals. Each triangle produces three separate positions and three consecutive indices. No welding, closure test or unit conversion is performed. The [round-trip tests](../tests/model_viewer.c) exercise both formats, callback cancellation, truncation and malformed inputs. PLY is outside this interface. A host PLY loader can submit its positions and indices directly as a scene object.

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
