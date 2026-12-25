#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"

/*========================================================================*/

static bool drew(const s_w95 *ctx, s_w95_color color){
    s_w95_draw_data draw = w95_draw_data(ctx);

    for(size_t i = 0; i < draw.vertex_count; ++i){
        const s_w95_vertex *v = draw.vertices + i;

        if(W95_RGBA(v->r, v->g, v->b, v->a) == color){
            return true;
        }
    }

    return false;
}

/*========================================================================*/

static bool paint_canvas(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    int *calls = user;
    ++*calls;
    assert(item->kind == W95_SKIN_CANVAS && item->read_only);
    assert(item->value == 1 && item->id && item->text);
    assert(w95_font_line(ctx) == 23);
    w95_fill(ctx, item->bounds, W95_COLOR_ORANGE);

    return true;
}

/*========================================================================*/

static void test_canvas(s_w95 *ctx){
    int calls = 0;
    s_w95_canvas c = w95_canvas_default();
    c.flags = W95_CANVAS_GRID | W95_CANVAS_AXES | W95_CANVAS_SNAP_GRID | W95_CANVAS_READ_ONLY;
    s_w95_shape shape = {.kind = W95_SHAPE_LINE, .a = {-80, 14}, .b = {50, 11}, .stroke = 0x9966bbffu};
    s_w95_style isolated = *w95_style(ctx);
    isolated.canvas_background = 0x213658ffu;
    isolated.canvas_axis = 0x5886eaffu;
    isolated.canvas_grid = 0x375692ffu;
    isolated.plot_annotation = 0xffe1baffu;
    isolated.type[W95_TYPE_ANNOTATION].line_height = 23;
    s_w95_color face = w95_style(ctx)->face;
    isolated.face = 0;
    assert(w95_visual_style_push(ctx, &isolated));
    assert(w95_style(ctx)->face == face && w95_plot_style(ctx)->annotation == isolated.plot_annotation);

    for(int pass = 0; pass < 2; ++pass){
        w95_begin_frame(ctx, 360, 240, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 360, 240});

        if(pass){
            assert(w95_push_skin(ctx, W95_SKIN_CANVAS, (s_w95_skin){.draw = paint_canvas, .user = &calls}));
        }

        assert(w95_canvas_begin(ctx, "Scope", &c));
        assert(w95_font_line(ctx) == 23 && c.step.x > 0 && c.step.y > 0);
        assert(w95_canvas_draw(ctx, &c, NULL, &shape, 1));
        w95_canvas_end(ctx, &c);
        assert(w95_font_line(ctx) == W95_FONT_LINE);

        if(pass){
            assert(w95_style_pop(ctx));
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx) && drew(ctx, shape.stroke));
        assert(drew(ctx, isolated.canvas_grid) == !pass);
        assert(drew(ctx, isolated.canvas_axis) == !pass);
        assert(drew(ctx, pass ? W95_COLOR_ORANGE : isolated.canvas_background));
    }

    assert(calls == 1 && w95_style_pop(ctx));
    assert(!w95_style(ctx)->canvas_grid && !w95_plot_style(ctx)->annotation);
}

/*========================================================================*/

static void test_image(s_w95 *ctx){
    const uint16_t data[] = {101, 302, 3072, 65000};
    s_w95_scientific_image image = {.source = {.data = data, .format = W95_SAMPLE_U16, .width = 2, .height = 2, .revision = 7}, .spacing = {.05, .02}};
    s_w95_image_viewer v = {.flags = W95_IMAGE_CROSSHAIR, .marked = true, .crosshair = {.5, .5}};
    uint8_t original[96 * 72 * 4];
    s_w95_style style = *w95_style(ctx);
    style.image_background = 0x393c7affu;
    style.image_highlight = 0xffa725ffu;

    for(int pass = 0; pass < 2; ++pass){
        if(pass){
            assert(w95_visual_style_push(ctx, &style));
        }

        w95_begin_frame(ctx, 96, 72, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 96, 72});
        assert(w95_image_viewer(ctx, "Scan", &v, &image));
        w95_end_frame(ctx);

        if(!pass){
            memcpy(original, v.rgba, sizeof(original));
        }else{
            assert(drew(ctx, style.image_background) && drew(ctx, style.image_highlight));
            assert(v.reused && !memcmp(original, v.rgba, sizeof(original)));
            assert(w95_style_pop(ctx));
        }
    }

    assert(v.scale.range.min == 101 && v.scale.range.max == 65000);
    w95_image_viewer_free(&v);
}

/*========================================================================*/

static void test_models(s_w95 *ctx){
    s_w95_view3 camera = w95_view3_default();
    s_w95_gizmo3 gizmo = w95_gizmo3_default();
    s_w95_model3 model = {.scene = {.view = &camera, .fit = true, .revision = 42, .gizmo = &gizmo}, .boxes = true};
    const s_w95_point3 position = {0, 0, 0};
    const s_w95_object3 object = {
        .id = 5, .series.color = 0x11aaffffu, .data = {.kind = W95_3D_VOXELS, .size = {4, 6, 8}, .count = 1, .points = &position},
        .light = {1, 0, 0}
    };
    s_w95_style style = *w95_style(ctx);
    style.scene_background = 0x544e38ffu;
    style.scene_box = 0x68ff91ffu;
    style.gizmo_x = 0xa82d65ffu;
    s_w95_quat3 rotation = camera.rotation;

    for(int i = 0; i < 4; ++i){
        if(i == 2){
            style.scene_ambient = .75f;
        }

        assert(w95_visual_style_push(ctx, &style));
        w95_begin_frame(ctx, 420, 320, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 420, 320});
        assert(w95_model_viewer(ctx, "Assembly", &model, &object, 1));
        w95_end_frame(ctx);
        assert(model.scene.cache_hit == (i % 2 == 1));
        assert(drew(ctx, style.scene_background) && drew(ctx, style.scene_box) && drew(ctx, style.gizmo_x));
        assert(!memcmp(&rotation, &camera.rotation, sizeof(rotation)));
        assert(w95_style_pop(ctx) && !w95_error(ctx));
    }
}

/*========================================================================*/

static void test_layers(s_w95 *ctx){
    s_w95_layer data = {.id = 1, .thickness = 2, .has_limits = true, .lower = 1, .upper = 3, .color = W95_COLOR_BLUE};
    s_w95_layer_stack stack = {.layers = &data, .count = 1};
    s_w95_layer_view v = w95_layer_defaults();
    v.coloring = W95_LAYER_STATUS;
    s_w95_style style = *w95_style(ctx);
    style.layer_within = 0x13df92ffu;
    assert(w95_visual_style_push(ctx, &style));
    assert(w95_layer_color(&v, &data) == v.within);

    for(int i = 0; i < 3; ++i){
        if(i == 1){
            v.within = 0xff3293ffu;
        }else if(i == 2){
            v.coloring = W95_LAYER_MATERIAL;
        }

        w95_begin_frame(ctx, 320, 240, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 320, 240});
        assert(w95_layer_view(ctx, "Layers", &v, &stack, 1));
        w95_end_frame(ctx);
        assert(drew(ctx, i == 0 ? style.layer_within : i == 1 ? v.within : data.color));
    }

    assert(w95_style_pop(ctx));
}

/*========================================================================*/

static void test_nodes(s_w95 *ctx){
    s_w95_nodes *nodes = w95_nodes_create(NULL);
    assert(nodes && w95_nodes_set_node(nodes, (s_w95_node){.id = 1, .title = "Station"}));
    assert(w95_nodes_set_node(nodes, (s_w95_node){.id = 2, .title = "Gauge", .x = 220}));
    assert(w95_nodes_set_port(nodes, (s_w95_port){.node = 1, .id = 1, .output = true}));
    assert(w95_nodes_set_port(nodes, (s_w95_port){.node = 2, .id = 2}));
    assert(w95_nodes_set_link(nodes, (s_w95_link){.id = 1, .from = 1, .to = 2}));
    s_w95_style style = *w95_style(ctx);
    style.node_link = 0xc41c71ffu;
    style.type[W95_TYPE_UI] = (s_w95_typeface){.size = 19, .spacing = 1};
    assert(w95_style_push(ctx, &style));

    for(int i = 0; i < 2; ++i){
        w95_begin_frame(ctx, 600, 360, NULL);
        test_layout_fixture(ctx, (s_w95_rect){0, 0, 600, 360});
        w95_node_editor(ctx, "Graph", nodes);
        w95_end_frame(ctx);
        assert(nodes->line == 19 + 4 * i && drew(ctx, style.node_link));
        w95_style(ctx)->type[W95_TYPE_UI].line_height = 23;
    }

    assert(!w95_nodes_link(nodes, 1)->color);
    assert(w95_style_pop(ctx));
    w95_nodes_destroy(nodes);
}

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx && !w95_visual_style_push(ctx, NULL));
    test_nodes(ctx);
    test_canvas(ctx);
    test_image(ctx);
    test_models(ctx);
    test_layers(ctx);
    w95_destroy(ctx);

    return 0;
}
