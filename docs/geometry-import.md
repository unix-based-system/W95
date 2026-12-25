# Importing geometry from memory

`w95_geometry_import(data, bytes, format, &buffer)` validates a memory span and can fill caller-owned XYZ positions, triangle indices and optional CSV scalars. It uses no W95 context, file API or internal mesh allocation. The [model viewer](model-viewer.md) and scene plots borrow the resulting arrays. Keep them alive until the last submission that uses them has completed.

Define `W95_NO_GEOMETRY_IMPORT` before including the header to omit all importers while retaining the [export API](geometry-export.md). `W95_NO_SCENE3` omits both. The default `W95_GEOMETRY_MAX_BYTES` is 256 MiB. Lower it for smaller devices. The caller must enforce a memory budget when reading input files and allocating output arrays. An ASCII representation can expand substantially in memory.

## Size query and bounded loading

Select the format explicitly. Pass the exact payload byte count, excluding any string terminator. Keep the input immutable and disjoint from the output arrays and descriptor for the whole call. The output arrays must also be disjoint from each other.

```c
static const char part[] =
    "v 0 0 0\n"
    "v 1 0 0\n"
    "v 0 1 0\n"
    "f 1 2 3\n";
s_w95_geometry_buffer mesh = {0};
s_w95_point3 vertices[3];
uint32_t faces[3];

if(w95_geometry_import(part, sizeof(part) - 1, W95_GEOMETRY_OBJ, &mesh)){
    mesh.points = vertices;
    mesh.point_capacity = 3;
    mesh.indices = faces;
    mesh.triangle_capacity = 1;

    if(w95_geometry_import(part, sizeof(part) - 1, W95_GEOMETRY_OBJ, &mesh)){
        s_w95_object3 object = {
            .id = 1, .series = {.label = "Plate"},
            .data = {.kind = W95_3D_SURFACE, .points = vertices, .count = mesh.point_count,
                     .indices = faces, .triangles = mesh.triangle_count}
        };
        w95_model_viewer(ctx, "Plate", &model, &object, 1);
    }
}
```

This small example assumes an active frame and an initialized model with its camera. For production data perform the import once on load, then submit the retained object each frame. With all array pointers null the function validates the entire input and sets `point_count` and `triangle_count` on success. A fill call makes a validation pass before writing any output. Every fill needs `points` with `point_capacity` entries. If triangles are present, provide `indices` with space for **three** `uint32_t` values per unit of `triangle_capacity`. CSV scalar storage, if provided, must hold `point_capacity` doubles. Check the boolean result before using either count. Invalid records, unsupported syntax, overflows, excessive input size or insufficient capacity return false.

## Accepted data

* `W95_GEOMETRY_OBJ` reads a triangle mesh with one `v x y z` line per position followed by `f i j k` lines. Vertex references must be positive one-based decimal integers, within range and distinct within a triangle. Output indices are zero-based. Blank lines, whole-line comments beginning with `#`, repeated spaces and tabs are accepted. At least one face is required. Material libraries, groups, slash indices, negative indices and non-triangular faces require conversion by the host. Coincident vertices, collinear faces and manifold topology remain application concerns.
* `W95_GEOMETRY_CSV` reads the exact header `x,y,z,scalar`, followed by comma-separated rows of four numbers, without quoted fields or internal whitespace. A header alone represents an empty point set. Rows retain their order. The last field may also be lowercase `nan` or `inf`, with an optional sign. Omit `scalars` to discard this column. Use `W95_3D_SCATTER` and `w95_values(mesh.scalars, mesh.point_count)` for scalar-colored points when supplying that array.
* `W95_GEOMETRY_STL_ASCII` and `W95_GEOMETRY_STL_BINARY` read independent triangles. Each triangle produces three vertices and three consecutive indices. See [STL exchange details](geometry-export.md) for precision and attribute restrictions.

OBJ and CSV use the C numeric locale with a period decimal separator. Coordinates must be finite even when exporting a CSV from a source containing missing coordinates. Reject or filter those samples before importing. Both formats accept LF, CRLF and a final line without a newline. A record is limited to 255 bytes before LF and a decimal token to 95 bytes. Embedded nulls, numeric overflow and nonzero decimal values that round to zero are rejected. There is no automatic conversion of units, registration or topology repair.

The [text import tests](../tests/geometry_import.c) cover exporter round trips, missing scalars, capacity errors, malformed records and truncation.
