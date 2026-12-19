#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>

#ifndef W95_NO_SCENE3

/*========================================================================*/

static void test_scene_fit(void){
    const s_w95_point3 points[] = {{-1, 0, 1}, {1, 2, 0}, {0, 0, -2}, {100, 100, -90}};
    const s_w95_point3 vectors[] = {{7, -4, 8}};
    const uint32_t indices[] = {0, 1, 2, 3, 0, 9};
    const s_w95_object3 objects[] = {
        {.series = {.label = "Mesh"}, .data = {.kind = W95_3D_SURFACE, .points = points, .count = 4, .indices = indices, .triangles = 2}},
        {.series = {.label = "Arrows"}, .data = {.kind = W95_3D_ARROWS, .points = points, .vectors = vectors, .count = 1}},
        {.series = {.label = "Box"}, .data = {.kind = W95_3D_VOXELS, .points = points, .count = 1, .size = {4, 10, 4}}},
        {.series = {.label = "Bars"}, .data = {.kind = W95_3D_BARS, .points = points, .count = 1, .size = {2, 1, 0}, .baseline = -7}},
        {.series = {.label = "Stems"}, .data = {.kind = W95_3D_STEMS, .points = points, .count = 1, .baseline = -12}},
        {.series = {.label = "Hidden", .flags = W95_SERIES_HIDDEN}, .data = {.kind = W95_3D_SCATTER, .points = points + 3, .count = 1}},
        {.series = {.label = "Fixed", .flags = W95_SERIES_NO_FIT}, .data = {.kind = W95_3D_SCATTER, .points = points + 3, .count = 1}}
    };
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    size_t count = sizeof(objects) / sizeof(objects[0]);

    assert(!w95_scene3_fit(NULL, objects, count));
    assert(!w95_scene3_fit(&scene, objects + 5, 2));
    assert(w95_scene3_fit(&scene, objects, 1));
    assert(view.axes[0].range.max > 1 && view.axes[0].range.max < 2);
    assert(w95_scene3_fit(&scene, objects, 4));
    assert(view.axes[2].range.min < -7 && view.axes[2].range.min > -8);
    assert(w95_scene3_fit(&scene, objects, count));
    assert(view.axes[0].range.min < -3 && view.axes[0].range.max > 6 && view.axes[0].range.max < 7);
    assert(view.axes[1].range.min < -5 && view.axes[1].range.max > 5 && view.axes[1].range.max < 6);
    assert(view.axes[2].range.min < -12 && view.axes[2].range.max > 9 && view.axes[2].range.max < 10);

    view.perspective = true;
    view.fov = 0.1;
    view.pan.x = 2;
    view.use_target = true;
    assert(w95_scene3_fit(&scene, objects, count));
    assert(view.zoom > 0 && view.zoom < 0.2 && !view.use_target && view.pan.x == 0);

    s_w95 *ctx = w95_create(NULL);
    scene.fit = true;

    for(int i = 0; i < 2; ++i){
        w95_begin_frame(ctx, 600, 400, NULL);
        assert(w95_plot_begin(ctx, "Scope", 0));
        assert(w95_plot_scene3(ctx, &scene, objects, count));
        assert(w95_plot_set_visible(ctx, "Stems", false));
        w95_plot_end(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx) && !scene.fit);
        assert(view.axes[2].range.min < -7 && view.axes[2].range.min > -8);

        if(i){
            assert(view.pan.x == 0.25);
        }

        view.pan.x = 0.25;
    }

    w95_destroy(ctx);
}
#endif

/*========================================================================*/

int main(void){
#ifndef W95_NO_SCENE3
    test_scene_fit();
#endif

    return 0;
}
