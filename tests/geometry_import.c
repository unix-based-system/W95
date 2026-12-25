#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>

#if !defined(W95_NO_SCENE3) && !defined(W95_NO_GEOMETRY_IMPORT)
typedef struct{
    char bytes[512];
    size_t used;
} s_geometry_text;

/*========================================================================*/

static bool write_text(void *user, const char *line, size_t bytes){
    s_geometry_text *text = user;

    if(bytes > sizeof(text->bytes) - text->used){
        return false;
    }

    memcpy(text->bytes + text->used, line, bytes);
    text->used += bytes;

    return true;
}

/*========================================================================*/

static void round_trip(e_w95_geometry_format format){
    const s_w95_point3 original[] = {{DBL_MAX, DBL_MIN, 0}, {-2, nextafter(1, 2), 34.1}, {0, 0, -0.5}, {1, 1, 1}};
    const double values[] = {7.52, NAN, -INFINITY, INFINITY};
    const uint32_t faces[] = {2, 1, 0, 1, 2, 3};
    s_w95_object3 object = {
        .data = {.kind = W95_3D_SURFACE, .points = original, .count = 4, .indices = faces, .triangles = 2},
        .scalar = w95_values(values, 4)
    };
    s_geometry_text text = {0};
    s_w95_geometry_buffer buffer = {0};
    bool mesh = format == W95_GEOMETRY_OBJ;
    assert(w95_geometry_export(&object, format, write_text, &text));
    assert(w95_geometry_import(text.bytes, text.used, format, &buffer));
    assert(buffer.point_count == 4 && buffer.triangle_count == (mesh ? 2u : 0u));
    s_w95_point3 points[4] = {{0}};
    uint32_t indices[6] = {0};
    double scalars[4] = {0};
    buffer.points = points;
    buffer.indices = indices;
    buffer.scalars = scalars;
    buffer.point_capacity = 3;
    buffer.triangle_capacity = 2;
    assert(!w95_geometry_import(text.bytes, text.used, format, &buffer));
    assert(!points[0].x && !indices[0] && !scalars[0]);
    buffer.point_capacity = 4;

    if(mesh){
        buffer.triangle_capacity = 1;
        assert(!w95_geometry_import(text.bytes, text.used, format, &buffer));
        assert(!points[0].x && !indices[0]);
        buffer.triangle_capacity = 2;
        buffer.indices = NULL;
        assert(!w95_geometry_import(text.bytes, text.used, format, &buffer));
        buffer.indices = indices;
    }

    assert(w95_geometry_import(text.bytes, text.used, format, &buffer));

    for(size_t i = 0; i < 4; ++i){
        assert(points[i].x == original[i].x && points[i].y == original[i].y && points[i].z == original[i].z);
    }

    if(mesh){
        assert(!memcmp(indices, faces, sizeof(indices)));
    }else{
        assert(values[0] == scalars[0] && isnan(scalars[1]) && values[2] == scalars[2] && values[3] == scalars[3]);
        buffer.scalars = NULL;
        assert(w95_geometry_import(text.bytes, text.used, format, &buffer));
    }
}

/*========================================================================*/

static void invalid_geometry(void){
    static const char *const invalid_csv[] = {
        "", "x,y,z\n0,0,1", "x,y,z,scalar\n0,1,2", "x,y,z,scalar\n0,1,2,3,4",
        "x,y,z,scalar\n,1,2,3", "x,y,z,scalar\n1e309,1,2,3", "x,y,z,scalar\n1e-999,1,2,3",
        "x,y,z,scalar\n1,2,nan,4", "x,y,z,scalar\n1,2,3,0x1p02", "x,y,z,scalar\n-1,.4,1e2,1.0x",
        "x,y,z,scalar\n1,2,3,4\n5,6,7,infjunk"
    };
    static const char *const invalid_faces[] = {
        "f 1 1 3", "f 1 2", "f 1 2 3 4", "f 1 2 0", "f 1 2 4", "f 1 2 -1",
        "f 1 2 4294967297", "f 1 2 1.0", "f 1 2 3\nv 4 0 0", "f 1/1 2/2 3/3", "f 1 2 3\nf 1 2 q"
    };
    static const char valid[] = "# vertices\r\nv 0 0 1\r\nv 1 0 0\r\nv 0  1 0\r\nf 1\t2  3";
    static const char embedded[] = "x,y,z,scalar\n1,2,3,4\0a\n";
    s_w95_geometry_buffer buffer = {0};
    assert(w95_geometry_import(valid, sizeof(valid) - 1, W95_GEOMETRY_OBJ, &buffer));
    assert(buffer.point_count == 3 && buffer.triangle_count == 1);
    assert(!w95_geometry_import(valid, SIZE_MAX, W95_GEOMETRY_OBJ, &buffer));
    assert(!w95_geometry_import(NULL, 10, W95_GEOMETRY_OBJ, &buffer));
    assert(!w95_geometry_import(valid, sizeof(valid) - 1, W95_GEOMETRY_OBJ, NULL));
    assert(!w95_geometry_import(valid, sizeof(valid) - 1, (e_w95_geometry_format)99, &buffer));
    assert(!w95_geometry_import(embedded, sizeof(embedded) - 1, W95_GEOMETRY_CSV, &buffer));
    char text[512];
    memset(text, ' ', sizeof(text));
    assert(!w95_geometry_import(text, sizeof(text), W95_GEOMETRY_CSV, &buffer));

    for(size_t i = 0; i < sizeof(invalid_csv) / sizeof(invalid_csv[0]); ++i){
        assert(!w95_geometry_import(invalid_csv[i], strlen(invalid_csv[i]), W95_GEOMETRY_CSV, &buffer));
    }

    for(size_t i = 0; i < sizeof(invalid_faces) / sizeof(invalid_faces[0]); ++i){
        int n = snprintf(text, sizeof(text), "v 0 1 0\nv 0 2 0\nv 0 3 0\n%s", invalid_faces[i]);
        assert(n > 0 && (size_t)n < sizeof(text));
        assert(!w95_geometry_import(text, (size_t)n, W95_GEOMETRY_OBJ, &buffer));
    }

    for(size_t i = 0; i < sizeof(valid) - 1; ++i){
        assert(!w95_geometry_import(valid, i, W95_GEOMETRY_OBJ, &buffer));
    }
}
#endif

/*========================================================================*/

int main(void){
#if !defined(W95_NO_SCENE3) && !defined(W95_NO_GEOMETRY_IMPORT)
    round_trip(W95_GEOMETRY_OBJ);
    round_trip(W95_GEOMETRY_CSV);
    invalid_geometry();
    puts("Bounded OBJ and CSV import, capacity and round-trip checks passed.");
#endif

    return 0;
}
