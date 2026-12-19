#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>

#ifndef W95_NO_SCENE3
static const s_w95_rect area = {0, 0, 640, 480};

/*========================================================================*/

static void test_flat_dimensions(void){
    const s_w95_point3 plane[] = {{0, 0, 5}, {1e12, 1, 5}};
    s_w95_view3 view = w95_view3_default();
    s_w95_projection3 p;

    view.axes[0].flags = W95_AXIS_MANUAL;
    assert(w95_view3_fit(&view, plane, 2));
    assert(w95_view3_prepare(&p, &view, area));
    assert(view.axes[0].range.min == -1 && view.axes[0].range.max == 1);
    assert(p.extent[0] > 1 && p.extent[1] > 0.5 && p.extent[2] < 0.2);

    view.axes[0].flags = W95_AXIS_LOCK;
    view.axes[0].range = (s_w95_range){0, 100};
    assert(w95_view3_fit(&view, plane, 2));
    assert(view.axes[2].range.min < 2 && view.axes[2].range.max > 8);
    assert(view.axes[2].range.max < 9);

    view.axes[0] = (s_w95_axis){.limits = {-1, 1}};
    assert(w95_view3_fit(&view, plane, 2));
    assert(w95_view3_prepare(&p, &view, area));
    assert(p.extent[0] > 1 && p.extent[1] > 0.5 && p.extent[2] < 0.2);

    double smallest = nextafter(0, 1);
    const s_w95_point3 tiny[] = {{0, 0, 0}, {smallest * 4, 0, 0}};
    view = w95_view3_default();
    assert(w95_view3_fit(&view, tiny, 2));
    assert(w95_view3_prepare(&p, &view, area));
    assert(p.extent[0] > 1 && p.extent[1] > 0 && p.extent[2] > 0);
}

/*========================================================================*/

static void test_logarithms(void){
    const s_w95_point3 points[] = {{1, 0, 0}, {2, 1, 0}, {-1, 1e10, 0}};
    s_w95_view3 view = w95_view3_default();
    s_w95_projection3 p;
    const s_w95_range *x = &view.axes[0].range;

    view.axes[0] = (s_w95_axis){.scale = W95_SCALE_LOG, .min_span = 10};
    assert(w95_view3_fit(&view, points, 3));
    assert(x->min > 0 && x->min <= 1 && x->max - x->min >= 10);
    assert(view.axes[1].range.max < 2);
    assert(w95_view3_prepare(&p, &view, area));

    view.axes[0].limits = (s_w95_range){0.1, 5};
    assert(w95_view3_fit(&view, points, 2));
    assert(x->min >= 0.1 && x->min < 1 && x->max == 5);

    const s_w95_point3 narrow[] = {{1e12, 0, 0}, {1e12 + 0.001, 1, 1}};
    view.axes[0] = (s_w95_axis){.scale = W95_SCALE_LOG};
    assert(w95_view3_fit(&view, narrow, 2));
    assert(x->min <= narrow[0].x && x->max >= narrow[1].x);
    assert(log10(x->min) < log10(x->max));
    assert(w95_view3_prepare(&p, &view, area));

    const s_w95_point3 single[] = {{nextafter(0, 1), 0, 0}, {DBL_MAX, 0, 0}};

    for(int i = 0; i < 2; ++i){
        assert(w95_view3_fit(&view, &single[i], 1));
        assert(x->min > 0 && x->min <= single[i].x && x->max >= single[i].x);
        assert(w95_view3_prepare(&p, &view, area));
    }
}

/*========================================================================*/

static void test_atomic_fit(void){
    const s_w95_point3 extreme[] = {{0, 0, 0}, {1e300, 1e-300, 0}};
    s_w95_view3 view = w95_view3_default();
    s_w95_projection3 p;
    view.pan.x = 0.75;
    view.zoom = 3;
    view.use_target = true;

    assert(!w95_view3_fit(&view, extreme, 2));
    assert(view.pan.x == 0.75 && view.zoom == 3 && view.use_target);
    assert(view.axes[0].range.min == -1 && view.axes[0].range.max == 1);
    assert(w95_view3_prepare(&p, &view, area));
    view.equal = false;
    assert(w95_view3_fit(&view, extreme, 2));
    assert(w95_view3_prepare(&p, &view, area));
}

/*========================================================================*/

static void test_incomplete_primitives(void){
    const s_w95_point3 points[] = {{0, 0, 0}, {1, 0, 0}, {1, 1, 1}, {NAN, 1, 0}, {1e10, 0, 0}, {2e10, 1, 1}};
    const uint32_t indices[] = {3, 4, 5, 0, 1, 2};
    const s_w95_point3 vector[] = {{INFINITY, 0, 0}};
    s_w95_object3 objects[] = {
        {.data = {.kind = W95_3D_SURFACE, .points = points, .count = 6, .indices = indices, .triangles = 1}},
        {.data = {.kind = W95_3D_TRIANGLES, .points = points + 3, .count = 3}},
        {.data = {.kind = W95_3D_LINE, .points = points + 3, .count = 2}},
        {.data = {.kind = W95_3D_LINE, .points = points + 5, .count = 1}},
        {.data = {.kind = W95_3D_ARROWS, .points = points + 4, .count = 1, .vectors = vector}}
    };
    s_w95_view3 view = w95_view3_default();
    s_w95_scene3 scene = {.view = &view};
    size_t count = sizeof(objects) / sizeof(objects[0]);

    assert(!w95_scene3_fit(&scene, objects, count));
    objects[0].data.triangles = 2;
    assert(w95_scene3_fit(&scene, objects, count));
    assert(view.axes[0].range.max > 1 && view.axes[0].range.max < 2);

    view.axes[0].scale = W95_SCALE_LOG;
    assert(!w95_scene3_fit(&scene, objects, count));
    scene.clip_box = true;
    assert(w95_scene3_fit(&scene, objects, count));
    assert(view.axes[0].range.min > 0 && view.axes[0].range.max < 4);
}
#endif

/*========================================================================*/

int main(void){
#ifndef W95_NO_SCENE3
    test_flat_dimensions();
    test_logarithms();
    test_atomic_fit();
    test_incomplete_primitives();
#endif

    return 0;
}
