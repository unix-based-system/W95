#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>

#ifndef W95_NO_SCENE3
typedef struct{
    char bytes[1024];
    size_t used;
    int calls;
    int stop;
} s_export_buffer;

/*========================================================================*/

static bool export_line(void *user, const char *line, size_t length){
    s_export_buffer *buffer = user;
    assert(line && length && line[length - 1] == '\n' && !memchr(line, '\0', length));

    if(++buffer->calls == buffer->stop){
        return false;
    }

    assert(length < sizeof(buffer->bytes) - buffer->used);
    memcpy(buffer->bytes + buffer->used, line, length);
    buffer->used += length;
    buffer->bytes[buffer->used] = '\0';

    return true;
}

/*========================================================================*/

static double export_scalar(const void *user, size_t i){
    const int *values = user;
    assert(i < 2);

    return values[i];
}

/*========================================================================*/

static void export_csv(void){
    const float samples[] = {1, 2, 3, 4, 5, 6};
    const int values[] = {-4, 7};
    s_w95_object3 object = {
        .data = {.kind = W95_3D_SCATTER, .count = 2},
        .x = {.type = W95_F32, .data = samples, .count = 2, .stride = 3 * sizeof(float), .offset = 1},
        .y = {.type = W95_F32, .data = samples + 1, .count = 2, .stride = 3 * sizeof(float), .offset = 1},
        .z = {.type = W95_F32, .data = samples + 2, .count = 2, .stride = 3 * sizeof(float), .offset = 1},
        .scalar = {.data = values, .count = 2, .get = export_scalar}
    };
    s_export_buffer buffer = {0};
    assert(w95_geometry_export(&object, W95_GEOMETRY_CSV, export_line, &buffer));
    assert(!strcmp(buffer.bytes, "x,y,z,scalar\n4,5,6,-4\n1,2,3,7\n"));
    assert(buffer.calls == 3);

    buffer = (s_export_buffer){0};
    object.scalar = (s_w95_values){0};
    assert(w95_geometry_export(&object, W95_GEOMETRY_CSV, export_line, &buffer));
    assert(!strcmp(buffer.bytes, "x,y,z,scalar\n4,5,6,6\n1,2,3,3\n"));

    const s_w95_point3 point = {nextafter(1.0, 2.0), DBL_MIN, -DBL_MAX};
    object.data = (s_w95_spatial_layer){.kind = W95_3D_SCATTER, .points = &point, .count = 1};
    buffer = (s_export_buffer){0};
    assert(w95_geometry_export(&object, W95_GEOMETRY_CSV, export_line, &buffer));
    double x, y, z, scalar;
    assert(sscanf(buffer.bytes, "x,y,z,scalar\n%lf,%lf,%lf,%lf", &x, &y, &z, &scalar) == 4);
    assert(x == point.x && y == point.y && z == point.z && scalar == z);

    buffer = (s_export_buffer){.stop = 1};
    assert(!w95_geometry_export(&object, W95_GEOMETRY_CSV, export_line, &buffer));
    assert(!buffer.used && buffer.calls == 1);
    object.data.count = 0;
    buffer = (s_export_buffer){0};
    assert(w95_geometry_export(&object, W95_GEOMETRY_CSV, export_line, &buffer));
    assert(!strcmp(buffer.bytes, "x,y,z,scalar\n"));
}

/*========================================================================*/

static void export_mesh(void){
    static const s_w95_point3 points[] = {{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}};
    static const uint32_t indices[] = {0, 1, 2, 0, 2, 3};
    static const char square[] = "v 0 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\nf 1 2 3\nf 1 3 4\n";
    s_w95_object3 object = {.data = {.kind = W95_3D_SURFACE, .points = points, .count = 4, .indices = indices, .triangles = 2}};
    s_export_buffer buffer = {0};
    assert(w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    assert(!strcmp(buffer.bytes, square));

    object.data = (s_w95_spatial_layer){.kind = W95_3D_QUADS, .points = points, .count = 4};
    buffer = (s_export_buffer){0};
    assert(w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    assert(!strcmp(buffer.bytes, square));

    object.data = (s_w95_spatial_layer){.kind = W95_3D_TRIANGLES, .points = points, .count = 3};
    buffer = (s_export_buffer){0};
    assert(w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    assert(!strcmp(buffer.bytes, "v 0 0 0\nv 1 0 0\nv 1 1 0\nf 1 2 3\n"));

    const s_w95_point3 grid[] = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {1, 1, 0}};
    object.data = (s_w95_spatial_layer){.kind = W95_3D_WIREFRAME, .points = grid, .count = 4, .rows = 2, .cols = 2};
    buffer = (s_export_buffer){0};
    assert(w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    assert(!strcmp(buffer.bytes, "v 0 0 0\nv 1 0 0\nv 0 1 0\nv 1 1 0\nf 1 2 4\nf 1 4 3\n"));

    for(int stop = 1; stop <= 6; ++stop){
        buffer = (s_export_buffer){.stop = stop};
        assert(!w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
        assert(buffer.calls == stop);
    }
}

/*========================================================================*/

static void export_rejections(void){
    const s_w95_point3 points[] = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}};
    uint32_t indices[] = {0, 1, 2, 0, 1, 3};
    s_w95_object3 object = {.data = {.kind = W95_3D_SURFACE, .points = points, .count = 3, .indices = indices, .triangles = 2}};
    s_export_buffer buffer = {0};
    assert(!w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    assert(!w95_geometry_export(&object, W95_GEOMETRY_CSV, export_line, &buffer));
    indices[5] = 0;
    assert(!w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    object.data.triangles = SIZE_MAX;
    assert(!w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    object.data = (s_w95_spatial_layer){.kind = W95_3D_LINE, .points = points, .count = 3};
    assert(!w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    assert(!w95_geometry_export(&object, (e_w95_geometry_format)99, export_line, &buffer));
    assert(!w95_geometry_export(NULL, W95_GEOMETRY_CSV, export_line, &buffer));
    assert(!w95_geometry_export(&object, W95_GEOMETRY_CSV, NULL, NULL));
    assert(!buffer.calls);

    object.data = (s_w95_spatial_layer){.kind = W95_3D_TRIANGLES, .points = (s_w95_point3[]){{NAN, 1, 2}, {0, 1, 2}, {1, 0, 1}}, .count = 3};
    assert(!w95_geometry_export(&object, W95_GEOMETRY_OBJ, export_line, &buffer));
    assert(w95_geometry_export(&object, W95_GEOMETRY_CSV, export_line, &buffer));
    assert(buffer.calls == 4);
}
#endif

/*========================================================================*/

int main(void){
#ifndef W95_NO_SCENE3
    export_csv();
    export_mesh();
    export_rejections();
#endif

    return 0;
}
