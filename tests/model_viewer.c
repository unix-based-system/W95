#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>

typedef struct{
    int live;
    int uploads;
    s_w95_color center;
    s_w95_id id;
} s_display;

/*========================================================================*/

static bool upload(void *user, s_w95_texture *texture, int width, int height, const uint8_t *rgba, s_w95_rect dirty){
    s_display *display = user;

    if(!rgba){
        assert(*texture > W95_FONT_TEXTURE);
        --display->live;
        *texture = 0;

        return true;
    }

    assert(dirty.w == width && dirty.h == height && !dirty.x && !dirty.y);

    if(!*texture){
        ++display->live;
        *texture = 3u + display->live;
    }

    ++display->uploads;
    const uint8_t *p = rgba + 4 * ((size_t)(height / 2) * width + width / 2);
    display->center = W95_RGBA(p[0], p[1], p[2], p[3]);

    return true;
}

/*========================================================================*/

static void transformations(void){
    s_w95_point3 position = {1, 3, 5};
    s_w95_quat3 rotation = {0, 0, 1, 1};
    s_w95_transform3 parent, child;
    assert(!w95_transform3(&parent, NULL, position, rotation, (s_w95_point3){1, 0, 1}));
    assert(w95_transform3(&parent, NULL, position, rotation, (s_w95_point3){2, 1, 1}));
    assert(w95_transform3(&child, &parent, (s_w95_point3){1, 0, 0}, (s_w95_quat3){0, 0, 0, 1}, (s_w95_point3){2, 1, 1}));
    s_w95_point3 p = w95_transform3_point(&child, (s_w95_point3){1, 0, 0});
    assert(w95_distance3(p, (s_w95_point3){1, 9, 5}, NULL) < 1e-12);

    const s_w95_point3 origin = {0};
    s_w95_object3 box = {.data = {.kind = W95_3D_VOXELS, .points = &origin, .count = 1, .size = {2, 4, 6}}, .transform = &child};
    s_w95_range bounds[3];
    assert(w95_object3_bounds(&box, bounds));
    assert(fabs(bounds[0].min + 1) < 1e-12 && fabs(bounds[0].max - 3) < 1e-12);
    assert(fabs(bounds[1].min - 1) < 1e-12 && fabs(bounds[1].max - 9) < 1e-12);
    assert(bounds[2].min == 2 && bounds[2].max == 8);

    s_w95_measure3 span = {.a = {3, 4, 12}, .b = {0, 0, 0}, .c = {-4, 3, 0}};
    assert(w95_measure3_value(&span) == 13);
    span.kind = W95_MEASURE3_XY;
    assert(w95_measure3_value(&span) == 5);
    span.kind = W95_MEASURE3_ANGLE;
    assert(fabs(w95_measure3_value(&span) - 1.5707963267948966) < 1e-12);
    span.a.x = NAN;
    assert(isnan(w95_measure3_value(&span)));
    child.linear[0][0] = NAN;
    assert(!w95_object3_bounds(&box, bounds));
}

/*========================================================================*/

static void sections(s_w95 *ctx){
    enum{
        SIDE = 120,
        PIXELS = SIDE * SIDE
    };

    static uint8_t rgba[4 * PIXELS];
    static double depth[PIXELS];
    static uint32_t ids[PIXELS];
    s_w95_raster3 raster = {SIDE, SIDE, rgba, depth, ids};
    const s_w95_point3 data[] = {{-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, {-1, 1, 0}};
    const uint32_t indices[] = {0, 1, 2, 2, 3, 0};
    s_w95_object3 mesh = {.data = {.kind = W95_3D_SURFACE, .points = data, .count = 4, .indices = indices, .triangles = 2}, .normal_colors = true};
    s_w95_view3 camera = w95_view3_default();
    w95_view3_preset(&camera, W95_VIEW3_TOP);
    s_w95_plane3 planes[] = {{{1, 0, 0}, 0}, {{0, 1, 0}, 0}};
    s_w95_scene3 scene = {.view = &camera, .planes = planes, .plane_count = 2, .section_color = 0xff0000ffu};

    assert(w95_scene3_render(ctx, &scene, &mesh, 1, &raster, 0));
    assert(w95_raster3_pick(&raster, 50, 50) == 0);
    assert(w95_raster3_pick(&raster, 70, 70) == 0);
    assert(w95_raster3_pick(&raster, 70, 50) != 0);

    const uint8_t *pixel = rgba + 4 * (50 * SIDE + 70);
    assert(pixel[0] == 128 && pixel[1] == 128 && pixel[2] == 255);
    size_t red = 0;

    for(size_t i = 0; i < PIXELS; ++i){
        red += rgba[4 * i] == 255 && !rgba[4 * i + 1];
    }

    assert(red > 32);
    s_w95_hit3 hit;
    assert(w95_scene3_pick(&scene, &mesh, 1, &raster, 70, 50, &hit));
    assert(hit.point.x > 0 && hit.point.y > 0 && fabs(hit.point.z) < 1e-12);
    planes[0].normal.x = 0;
    assert(!w95_scene3_render(ctx, &scene, &mesh, 1, &raster, 0));

    s_w95_point3 vertices[66], normals[66];
    uint32_t triangles[192];
    size_t count, faces;
    s_w95_solid3 cylinder = {.kind = W95_SOLID_FRUSTUM, .a = {0, 0, -1}, .b = {0, 0, 1}, .radius = 1, .top_radius = 1, .slices = 16};
    assert(w95_revolve3(cylinder, vertices, normals, 66, triangles, 64, &count, &faces));
    s_w95_object3 solid = {.data = {.kind = W95_3D_SURFACE, .points = vertices, .count = count, .indices = triangles, .triangles = faces}, .cap = 0xfe5897ffu};
    planes[0] = (s_w95_plane3){{0, 0, -1}, 0.25};
    scene.plane_count = 1;
    assert(w95_scene3_render(ctx, &scene, &solid, 1, &raster, 0));
    assert(w95_scene3_pick(&scene, &solid, 1, &raster, 69, 66, &hit));
    assert(hit.element == SIZE_MAX && isnan(hit.scalar) && fabs(hit.point.z - 0.25) < 1e-12);
    pixel = rgba + 4 * (66 * SIDE + 69);
    assert(pixel[0] == 254 && pixel[1] == 88 && pixel[2] == 151);
    scene.plane_count = 2;
    assert(w95_scene3_render(ctx, &scene, &solid, 1, &raster, 0));
    assert(!w95_scene3_pick(&scene, &solid, 1, &raster, 69, 66, &hit));
    assert(w95_scene3_pick(&scene, &solid, 1, &raster, 69, 54, &hit));
    assert(hit.element == SIZE_MAX && fabs(hit.point.z - 0.25) < 1e-12);
    const s_w95_point3 center = {0};
    s_w95_object3 cube = {.data = {.kind = W95_3D_VOXELS, .points = &center, .count = 1, .size = {2, 2, 2}}, .cap = 0x00ff00ffu};
    assert(w95_scene3_render(ctx, &scene, &cube, 1, &raster, 0));
    pixel = rgba + 4 * (54 * SIDE + 69);
    assert(!pixel[0] && pixel[1] == 255 && !pixel[2]);
}

/*========================================================================*/

static bool frame(s_w95 *ctx, s_display *display, s_w95_model3 *viewer, const s_w95_object3 *objects, size_t count, s_w95_input input, int width){
    w95_begin_frame(ctx, width, 240, &input);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
    bool ok = w95_model_viewer(ctx, "Fixture", viewer, objects, count);
    display->id = w95_last_widget_id(ctx);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return ok;
}

/*========================================================================*/

static void interaction(s_w95 *ctx, s_display *display){
    const s_w95_point3 surface[] = {{-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, {-1, 1, 0}};
    s_w95_transform3 pose;
    assert(w95_transform3(&pose, NULL, (s_w95_point3){0, 0, 0.5}, (s_w95_quat3){0, 0, 0, 1}, (s_w95_point3){1, 1, 1}));
    s_w95_object3 objects[] = {
        {.id = 753, .series = {.label = "Near", .color = 0xffaa11ffu}, .data = {.kind = W95_3D_QUADS, .points = surface, .count = 4}, .transform = &pose},
        {.id = 377, .series = {.label = "Far", .color = 0x22bb11ffu}, .data = {.kind = W95_3D_QUADS, .points = surface, .count = 4}}
    };
    s_w95_view3 camera = w95_view3_default();
    w95_view3_preset(&camera, W95_VIEW3_TOP);
    uint64_t ids[2] = {0};
    s_w95_selection selection = {.ids = ids, .capacity = 2};
    s_w95_model3 viewer = {.scene = {.view = &camera, .revision = 1}, .selection = &selection};
    s_w95_input input = {.mx = 160, .my = 120};
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(viewer.hovered_id == 753 && display->center == 0xffaa11ffu);
    assert(!viewer.scene.cache_hit && display->uploads == 1);

    static const uint8_t blank[320 * 240 * 4] = {0};
    w95_begin_frame(ctx, 320, 240, NULL);
    assert(w95_surface_present(ctx, display->id, viewer.scene.area, blank, false));
    w95_end_frame(ctx);
    assert(!display->center && display->uploads == 2);
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(viewer.scene.cache_hit && viewer.hovered_id == 753 && display->center == 0xffaa11ffu && display->uploads == 3);

    input.pressed[0] = input.down[0] = true;
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(w95_mouse_capture(ctx) == display->id && w95_focused_widget(ctx) == display->id);
    assert(viewer.scene.cache_hit && display->uploads == 3);
    input.pressed[0] = input.down[0] = false;
    input.released[0] = true;
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(viewer.changed && viewer.selected_id == 753 && w95_selection_has(&selection, 753));
    assert(fabs(viewer.scene.selected.point.z - 0.5) < 1e-12);

    objects[0].unselectable = true;
    assert(w95_selection_set(&selection, 377, false));
    input = (s_w95_input){.mx = 160, .my = 120, .time = 1, .pressed = {true}, .down = {true}};
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    input.pressed[0] = input.down[0] = false;
    input.released[0] = true;
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(!viewer.changed && viewer.selected_id == 377 && viewer.hovered_id == 753);
    objects[0].unselectable = false;
    input = (s_w95_input){.mx = 160, .my = 120, .time = 2, .ctrl = true, .pressed = {true}, .down = {true}};
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    input.pressed[0] = input.down[0] = false;
    input.released[0] = true;
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(viewer.changed && selection.count == 2 && viewer.selected_id == 753);

    pose.position.z = -0.5;
    input = (s_w95_input){.mx = 160, .my = 120};
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(!viewer.scene.cache_hit && viewer.hovered_id == 377);
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(viewer.scene.cache_hit);

    objects[1].series.flags = W95_SERIES_HIDDEN;
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(!viewer.scene.cache_hit && viewer.hovered_id == 753);
    assert(w95_model3_fit(&viewer, objects, 2, true));
    assert(camera.axes[2].range.max < 0);
    viewer.axes = viewer.grid = viewer.boxes = viewer.dimensions = viewer.labels = viewer.legend = true;
    viewer.ground = 0x9a867344u;
    camera.perspective = true;

    for(int i = W95_MODEL_SOLID; i <= W95_MODEL_DEPTH; ++i){
        viewer.mode = (e_w95_model_mode)i;
        assert(frame(ctx, display, &viewer, objects, 2, input, 320 + i));
        assert(display->live == 1);
    }

    input.wheel_y = 2;
    double zoom = camera.zoom;
    assert(frame(ctx, display, &viewer, objects, 2, input, 320));
    assert(camera.zoom > zoom);
    assert(w95_scene3_drop_cache(ctx, display->id));
    assert(!display->live);
    viewer.max_pixels = 64;
    assert(!frame(ctx, display, &viewer, objects, 2, input, 320));
    viewer.max_pixels = 0;
    objects[1].data.count = 1;
    assert(!frame(ctx, display, &viewer, objects, 2, input, 320));
}

/*========================================================================*/

static double coordinate(const void *user, size_t index){
    size_t *calls = (size_t *)user;
    ++*calls;

    return (double)index + 1000;
}

/*========================================================================*/

static void linked_views(void){
    s_w95 *contexts[] = {w95_create(NULL), w95_create(NULL)};
    s_display displays[2] = {{0}};
    size_t calls = 0;
    s_w95_values x = {.count = 1, .get = coordinate, .data = &calls};
    double zero = 0;
    s_w95_range bounds[] = {{1000, 1000}, {0, 0}, {0, 0}};
    s_w95_object3 dot = {.data = {.kind = W95_3D_SCATTER, .count = 1}, .x = x, .y = w95_values(&zero, 1), .z = w95_values(&zero, 1), .bounds = bounds};
    s_w95_view3 camera = w95_view3_default();
    w95_view3_preset(&camera, W95_VIEW3_TOP);
    s_w95_model3 viewers[] = {{.scene = {.view = &camera, .revision = 1}}, {.scene = {.view = &camera, .revision = 1}}};
    s_w95_layout_hint hint = {.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING};

    for(int i = 0; i < 2; ++i){
        s_w95 *ctx = contexts[i];
        w95_surface_renderer(ctx, upload, displays + i);

        for(int frame_index = -1; frame_index < 4; ++frame_index){
            s_w95_input input = {.mx = 80, .my = 90, .wheel_y = frame_index == 2};
            double zoom = camera.zoom;
            w95_begin_frame(ctx, 360, 240, &input);
            w95_layout_grid(ctx, 2);

            for(int j = 0; j < 2; ++j){
                w95_layout_next_hint(ctx, hint);
                bool visible = w95_model_viewer(ctx, j ? "Right" : "Left", viewers + j, &dot, 1);

                if(frame_index >= 0){
                    assert(visible);
                }

                if(frame_index > 0){
                    assert(viewers[j].scene.cache_hit == (frame_index % 2 == 1));
                }
            }

            w95_end_frame(ctx);
            assert(!w95_error(ctx));
            if(frame_index >= 0){
                assert(displays[i].live == 2);
            }

            assert((camera.zoom > zoom) == (frame_index == 2));
            assert(!calls);
        }

        dot.bounds = NULL;
        assert(frame(ctx, displays + i, viewers, &dot, 1, (s_w95_input){0}, 360));
        assert(calls);
        dot.bounds = bounds;
        calls = 0;
    }

    for(int i = 0; i < 2; ++i){
        assert(displays[i].live == 3);
        w95_destroy(contexts[i]);
        assert(!displays[i].live);
    }
}

/*========================================================================*/

static void stress(s_w95 *ctx, s_display *display, bool benchmark){
    enum{
        SIDE = 256,
        COUNT = SIDE * SIDE
    };

    static s_w95_point3 points[COUNT];

    for(int i = 0; i < COUNT; ++i){
        points[i] = (s_w95_point3){i % SIDE, i / SIDE, sin((i % SIDE) * 0.04) * 32};
    }

    s_w95_view3 view = w95_view3_default();
    s_w95_model3 viewer = {.scene = {.view = &view, .revision = 123, .fit = true}};
    s_w95_object3 object = {.data = {.kind = W95_3D_SCATTER, .points = points, .count = COUNT, .rows = SIDE, .cols = SIDE}};
    s_w95_input input = {0};

    for(int i = 0; i < 2; ++i){
        clock_t start = clock();
        assert(frame(ctx, display, &viewer, &object, 1, input, 320));
        assert(!viewer.scene.cache_hit);
        clock_t drawn = clock();

        int frames = benchmark ? 1024 : 32;

        for(int j = 0; j < frames; ++j){
            assert(frame(ctx, display, &viewer, &object, 1, input, 320));
            assert(viewer.scene.cache_hit);
        }

        if(benchmark){
            printf("%s %d: render %.3f ms, warm mean %.5f ms, context %llu bytes\n", i ? "triangles" : "points",
                i ? 2 * (SIDE - 1) * (SIDE - 1) : COUNT, 1000.0 * (drawn - start) / CLOCKS_PER_SEC,
                1000.0 * (clock() - drawn) / ((double)frames * CLOCKS_PER_SEC), (unsigned long long)w95_memory_used(ctx));
        }

        object.data.kind = W95_3D_SURFACE;
    }
}

/*========================================================================*/

typedef struct{
    char bytes[1024];
    size_t size;
} s_stl_output;

/*========================================================================*/

static bool write_stl(void *user, const char *bytes, size_t count){
    s_stl_output *out = user;

    if(count > sizeof(out->bytes) - out->size){
        return false;
    }

    memcpy(out->bytes + out->size, bytes, count);
    out->size += count;

    return true;
}

/*========================================================================*/

static void stl(void){
    s_w95_point3 data[] = {{-1, 0, 0}, {1, 1, 0}, {0, 0, 1}, {-1, -1, 0}};
    s_w95_object3 object = {.data = {.kind = W95_3D_QUADS, .points = data, .count = 4}};

    for(int i = 0; i < 2; ++i){
        e_w95_geometry_format format = i ? W95_GEOMETRY_STL_BINARY : W95_GEOMETRY_STL_ASCII;
        s_stl_output out = {0};
        assert(w95_geometry_export(&object, format, write_stl, &out));
        s_w95_geometry_buffer buffer = {0};
        assert(w95_geometry_import(out.bytes, out.size, format, &buffer));
        assert(buffer.point_count == 6 && buffer.triangle_count == 2);

        for(size_t n = 0; n + 1 < out.size; ++n){
            assert(!w95_geometry_import(out.bytes, n, format, &buffer));
        }

        s_w95_point3 points[6] = {{0}};
        uint32_t indices[6] = {0};
        buffer.points = points;
        buffer.indices = indices;
        buffer.point_capacity = 5;
        buffer.triangle_capacity = 2;
        assert(!w95_geometry_import(out.bytes, out.size, format, &buffer));
        assert(points[0].x == 0);
        buffer.point_capacity = 6;
        assert(w95_geometry_import(out.bytes, out.size, format, &buffer));
        assert(points[0].x == -1 && points[5].y == -1 && points[4].z == 1);

        for(size_t k = 0; k < 6; ++k){
            assert(indices[k] == k);
        }

        if(i){
            assert(out.size == 184);
            out.bytes[80] = 3;
            assert(!w95_geometry_import(out.bytes, out.size, format, &buffer));
            out.bytes[80] = 2;
            out.bytes[133] = 1;
            assert(!w95_geometry_import(out.bytes, out.size, format, &buffer));
            out.bytes[133] = 0;
            memset(out.bytes + 96, 255, 4);
        }else{
            memcpy(out.bytes + 10, "bad", 3);
        }

        assert(!w95_geometry_import(out.bytes, out.size, format, &buffer));
        assert(!w95_geometry_import(out.bytes, SIZE_MAX, format, &buffer));
        out.size = sizeof(out.bytes);
        assert(!w95_geometry_export(&object, format, write_stl, &out));
    }

    s_stl_output out = {0};
    data[2].x = NAN;
    assert(!w95_geometry_export(&object, W95_GEOMETRY_STL_ASCII, write_stl, &out));
    data[2].x = DBL_MAX;
    assert(!w95_geometry_export(&object, W95_GEOMETRY_STL_BINARY, write_stl, &out));
    data[2] = data[0];
    assert(!w95_geometry_export(&object, W95_GEOMETRY_STL_BINARY, write_stl, &out));
}

/*========================================================================*/

int main(int argc, char **argv){
    s_display display = {0};
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    w95_surface_renderer(ctx, upload, &display);
    transformations();
    stl();
    sections(ctx);
    interaction(ctx, &display);
    linked_views();
    stress(ctx, &display, argc == 2 && !strcmp(argv[1], "--bench"));
    w95_destroy(ctx);
    assert(!display.live);
    puts("Model transformations, section outlines, inspection, selection and resource management passed.");

    return 0;
}
