#include "demo_gizmo.h"
#include "demo_model.h"
#include "demo_scientific.h"

#define ENGINEERING_TITLE "Engineering and Scientific Visualization"

enum{
    DEMO_CANVAS,
    DEMO_MODEL,
    DEMO_LAYERS,
    DEMO_SCIENTIFIC,
    DEMO_GIZMO,
    DEMO_LINKED,
    DEMO_ENGINEERING_COUNT
};

typedef struct{
    int page;
    bool open;
    s_w95_scroll scroll[DEMO_ENGINEERING_COUNT];
#ifndef W95_NO_RESAMPLE
    s_w95_image_viewer image;
#endif
} s_demo_engineering;

typedef struct{
    s_w95_canvas canvas;
    s_w95_selection selection;
    uint64_t ids[16];
    s_w95_point cursor;
    s_w95_point saved;
    int client_width;
    bool dimensions;
    bool holes;
    bool snap;
    bool locked;
} s_demo_drawing;

/*========================================================================*/

static void demo_canvas(s_w95 *ctx){
    s_demo_drawing *d = w95_state(ctx, w95_id(ctx, "Plate drawing"), sizeof(*d));

    if(!d){
        return;
    }

    s_w95_canvas *c = &d->canvas;

    if(!c->zoom_step){
        *c = w95_canvas_default();
        d->selection = (s_w95_selection){.ids = d->ids, .capacity = 16};
        d->holes = d->dimensions = d->snap = true;
        c->selection = &d->selection;
        c->fit = true;
        c->units = "mm";
        c->grid = 5;
        c->highlight = 0xff7946ffu;
    }

    if(demo_row_begin(ctx, "Drafting")){
        if(w95_button(ctx, "Fit")){
            c->fit = true;
        }

        if(w95_button(ctx, "Fit selection")){
            c->fit_selected = true;
        }

        w95_checkbox(ctx, "Holes", &d->holes);
        w95_checkbox(ctx, "Dimensions", &d->dimensions);
        w95_checkbox(ctx, "Snap", &d->snap);
        w95_checkbox(ctx, "Read only", &d->locked);
        w95_end_container(ctx);
    }

    c->flags = W95_CANVAS_GRID | W95_CANVAS_MINOR | W95_CANVAS_AXES | W95_CANVAS_ORIGIN | W95_CANVAS_RULERS | W95_CANVAS_READOUT;

    if(d->snap){
        c->flags |= W95_CANVAS_SNAP_GRID | W95_CANVAS_SNAP_POINT | W95_CANVAS_SNAP_EDGE;
    }

    if(d->locked){
        c->flags |= W95_CANVAS_READ_ONLY;
    }

    if(d->client_width != w95_client_rect(ctx).w){
        d->client_width = w95_client_rect(ctx).w;
        c->fit = true;
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});

    if(w95_canvas_begin(ctx, "Drilling jig", c)){
        s_w95_color ink = w95_style(ctx)->text;
        s_w95_color field = w95_style(ctx)->field;
        s_w95_canvas_layer base = {.id = 1, .name = "Plate"};
        s_w95_canvas_layer holes = {.id = 2, .name = "Bores", .hidden = !d->holes};
        s_w95_canvas_layer measures = {.id = 3, .name = "Dimensions", .hidden = !d->dimensions, .locked = true};
        const s_w95_point slot[] = {{-51, -7}, {-23, -7}, {-17, 0}, {-23, 7}, {-51, 7}};
        const s_w95_point curve[] = {{-36, 16}, {-20, 35}, {20, 35}, {36, 16}};
        const s_w95_shape plate[] = {
            {.id = 1, .kind = W95_SHAPE_RECT, .a = {-65, -32}, .b = {65, 32}, .radius = 7, .stroke = ink, .fill = 0x478fb950u, .thickness = 2, .tooltip = "Aluminium plate"},
            {.id = 2, .kind = W95_SHAPE_POLYGON, .points = slot, .count = 5, .stroke = ink, .fill = field, .tooltip = "Keyway"},
            {.id = 3, .kind = W95_SHAPE_ELLIPSE, .a = {-14, -14}, .b = {14, 14}, .stroke = ink, .fill = field, .tooltip = "Central bore"},
            {.id = 4, .kind = W95_SHAPE_BEZIER, .points = curve, .count = 4, .stroke = ink, .pattern = W95_PATTERN_DASH},
            {.kind = W95_SHAPE_LINE, .a = {-72, 0}, .b = {72, 0}, .stroke = ink, .pattern = W95_PATTERN_DASH},
            {.kind = W95_SHAPE_LINE, .a = {0, -39}, .b = {0, 39}, .stroke = ink, .pattern = W95_PATTERN_DASH},
            {.kind = W95_SHAPE_TEXT, .a = {0, -28}, .text = "JIG   /   01", .align = W95_CENTER, .stroke = ink}
        };
        w95_canvas_draw(ctx, c, &base, plate, sizeof(plate) / sizeof(plate[0]));

        for(int i = 0; i < 4; ++i){
            double x = i & 1 ? 53 : -53;
            double y = i & 2 ? 21 : -21;
            s_w95_shape hole = {.id = 10u + i, .kind = W95_SHAPE_ELLIPSE, .a = {x - 4, y - 4}, .b = {x + 4, y + 4}, .fill = field, .stroke = ink, .tooltip = "Mounting bore, diameter 8 mm"};
            w95_canvas_draw(ctx, c, &holes, &hole, 1);
        }

        s_w95_shape locator = {
            .kind = W95_SHAPE_ELLIPSE, .id = 20, .a = {24, -6}, .b = {36, 6}, .offset = d->cursor,
            .fill = 0xf6b343ffu, .stroke = ink, .thickness = 2, .draggable = true, .tooltip = "Drag the locating pin"
        };
        w95_canvas_draw(ctx, c, &holes, &locator, 1);
        const s_w95_shape dims[] = {
            {.kind = W95_SHAPE_DISTANCE, .a = {-65, 32}, .b = {65, 32}, .dimension_offset = 22},
            {.kind = W95_SHAPE_DISTANCE, .a = {65, -32}, .b = {65, 32}, .dimension_offset = -24},
            {.kind = W95_SHAPE_ARROW, .a = {29, -21}, .b = {10, -10}, .stroke = ink},
            {.kind = W95_SHAPE_TEXT, .a = {29, -25}, .text = "Ø 28", .stroke = ink}
        };
        w95_canvas_draw(ctx, c, &measures, dims, 4);
        w95_canvas_end(ctx, c);

        if(c->viewport.action.pressed){
            d->saved = d->cursor;
        }

        if(c->dragged == locator.id){
            d->cursor = (s_w95_point){d->saved.x + c->drag_delta.x, d->saved.y + c->drag_delta.y};
        }
    }

    w95_status(ctx, w95_client_rect(ctx).w < 650 ? "Drag the pin. Wheel to zoom. Ctrl-click adds a selection." : "Drag the gold pin or pan the plate. Wheel to zoom. Shift-drag to zoom. Ctrl+Shift-drag to select.");
}

/*========================================================================*/

static void demo_laminate(s_w95_layer *layers, int example){
    static const char *names[][5] = {
        {"Mask", "Copper", "Core", "Copper", "Mask"},
        {"Skin", "Film", "Foam", "Film", "Skin"},
        {"Topcoat", "Primer", "Glass", "Oxide", "Backing"}
    };
    static const double values[][5] = {
        {.02, .035, .34, .035, .02}, {.08, .02, .21, .02, .08}, {.0004, .001, .01, .0002, .003}
    };
    static const s_w95_color colors[] = {0x39a68affu, 0xe79650ffu, 0x6695caffu, 0xe79650ffu, 0x39a68affu};
    static const double errors[] = {-.08, .018, -.012, .075, .003};

    for(int i = 0; i < 5; ++i){
        double t = values[example][i];
        layers[i] = (s_w95_layer){
            .id = i + 1u, .name = names[example][i], .thickness = t, .color = colors[i], .hatch = i == 2,
            .nominal = t, .measured = t * (1 + errors[i]), .lower = t * .95, .upper = t * 1.05,
            .has_nominal = true, .has_measured = true, .has_limits = true
        };
    }
}

typedef struct{
    s_w95_layer_view view;
    s_w95_layer layers[5];
    s_w95_selection selection;
    uint64_t ids[5];
    int example;
    int color;
    float spacing;
    bool repeat;
    bool contour;
} s_demo_layers;

/*========================================================================*/

static void demo_layers(s_w95 *ctx){
    static const char *const names[] = {"PCB", "Composite", "Coating"};
    static const char *const modes[] = {"Material", "Tolerance", "Deviation"};
    static const s_w95_point interface[] = {{0, 0}, {1, 0}, {.93, .4}, {.96, .7}, {.8, 1}, {.06, 1}};
    s_demo_layers *d = w95_state(ctx, w95_id(ctx, "Layup settings"), sizeof(*d));

    if(!d){
        return;
    }

    s_w95_layer_view *v = &d->view;
    s_w95_layer_stack stack = {.layers = d->layers, .count = 5};

    if(!v->exaggeration){
        *v = w95_layer_defaults();
        v->auto_metric = v->perspective = true;
        v->precision = 2;
        d->selection = (s_w95_selection){.ids = d->ids, .capacity = 5};
        v->canvas.selection = &d->selection;
        v->canvas.highlight = 0xea256effu;
        d->spacing = 6;
        demo_laminate(d->layers, 0);
    }

    if(demo_row_begin(ctx, "Layup")){
        if(w95_combo(ctx, "##Structure", names, 3, &d->example)){
            demo_laminate(d->layers, d->example);
            v->canvas.reset = true;
        }

        w95_combo(ctx, "##Layer colors", modes, 3, &d->color);
        w95_checkbox(ctx, "Schematic", &v->schematic);
        w95_checkbox(ctx, "Vertical", &v->vertical);
        w95_checkbox(ctx, "Repeat", &d->repeat);
        w95_checkbox(ctx, "Contour", &d->contour);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Spacing")){
        w95_label(ctx, "Explode");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_slider(ctx, "##Explode", &d->spacing, 0, 24);

        if(w95_button(ctx, "Fit")){
            v->canvas.reset = true;
        }

        if(w95_button(ctx, "Isolate") && d->selection.count){
            w95_layer_isolate(&stack, d->ids[d->selection.count - 1]);
        }

        if(w95_button(ctx, "Show all")){
            w95_layer_isolate(&stack, 0);
        }

        w95_end_container(ctx);
    }

    d->layers[2].contour = d->contour ? interface : NULL;
    d->layers[2].vertices = 6;
    stack.repeat = d->repeat ? 3 : 1;
    v->spacing = d->spacing;
    v->coloring = (e_w95_layer_color)d->color;
    double limit = d->example == 2 ? .00012 : .004;
    v->scale.range = (s_w95_range){-limit, limit};
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
    w95_layer_view(ctx, "Process section", v, &stack, 1);

    if(d->color == W95_LAYER_DEVIATION){
        w95_colorbar(ctx, "Measured minus nominal", &v->scale, v->units);
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = w95_client_rect(ctx).h < 320 ? 52 : 116, .policy = W95_SIZE_FIXED}});
    w95_layer_legend(ctx, "Layup legend", v, &stack);
    w95_status(ctx, w95_client_rect(ctx).w < 650 ? "Toggle [x] or Ctrl-click a layer to add it." : "Click [x] for visibility. Ctrl-click adds a layer. Blue is below tolerance, green within limits, red above.");
}

typedef struct{
    s_w95_layer layers[5];
    s_w95_selection selection;
    uint64_t ids[5];
    s_w95_canvas drawing;
    s_w95_layer_view layers_view;
    s_w95_table_state table;
    s_w95_column columns[3];
#ifndef W95_NO_SCENE3
    s_w95_model3 model;
    s_w95_view3 camera;
#endif
#ifndef W95_NO_RESAMPLE
    uint16_t data[50][150];
#endif
} s_demo_linked;

/*========================================================================*/

static void demo_layer_cell(s_w95 *ctx, int row, int column, void *user){
    const s_demo_linked *d = user;
    const s_w95_layer *l = &d->layers[row];
    char text[64];

    if(!column){
        snprintf(text, sizeof(text), "%d  %s", row + 1, l->name);
    }else{
        snprintf(text, sizeof(text), "%.2f", 1000 * (column == 1 ? l->nominal : l->measured));
    }

    w95_label(ctx, text);
}

/*========================================================================*/

static void demo_linked_init(s_demo_linked *d){
    demo_laminate(d->layers, 1);
    d->selection = (s_w95_selection){.ids = d->ids, .capacity = 5};
    w95_selection_set(&d->selection, 3, false);
    d->layers_view = w95_layer_defaults();
    d->layers_view.canvas.selection = &d->selection;
    d->layers_view.vertical = d->layers_view.perspective = true;
    d->layers_view.dimensions = false;
    d->layers_view.spacing = 4;
    d->layers_view.minimum = 6;
    d->layers_view.canvas.highlight = 0xff2777ffu;
    d->drawing = w95_canvas_default();
    d->drawing.selection = &d->selection;
    d->drawing.fit = true;
    d->drawing.highlight = 0xff2777ffu;
    d->columns[0] = (s_w95_column){"Layer", W95_COL_WEIGHT, 1, 0};
    d->columns[1] = (s_w95_column){"Ref µm", W95_COL_FIXED, 66, 0};
    d->columns[2] = (s_w95_column){"Read µm", W95_COL_FIXED, 72, 0};
    d->table = (s_w95_table_state){-1, -1, -1, false};
#ifndef W95_NO_SCENE3
    d->camera = w95_view3_default();
    d->model = (s_w95_model3){.scene = {.view = &d->camera, .fit = true, .revision = 1}, .selection = &d->selection, .highlight = 0xff2777ffu};
#endif
#ifndef W95_NO_RESAMPLE
    for(int y = 0; y < 50; ++y){
        for(int x = 0; x < 150; ++x){
            d->data[y][x] = (uint16_t)(10000 * (1 + y / 10) + 6000 * sin(.4 * x + .8 * y) + 3000 * cos(y));
        }
    }
#endif
}

/*========================================================================*/

static void demo_linked(s_w95 *ctx, s_demo_engineering *app){
    s_demo_linked *d = w95_state(ctx, w95_id(ctx, "Bond inspection"), sizeof(*d));

    if(!d){
        return;
    }

    if(!d->selection.ids){
        demo_linked_init(d);
    }

    s_w95_layer_stack stack = {.layers = d->layers, .count = 5};
    s_w95_layout_hint expand = {.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING};
    w95_label(ctx, "Select a layer to inspect its measured thickness profile.");
    w95_layout_next_hint(ctx, expand);

    if(!w95_panel_begin(ctx, "Inspection grid", 0)){
        return;
    }

    bool wide = w95_client_rect(ctx).w > 650;
    w95_layout_grid(ctx, wide ? 3 : 2);
    expand.y.minimum = wide ? 160 : 135;
    expand.y.preferred = expand.y.minimum;
    expand.y.maximum = (w95_client_rect(ctx).h - 8) / (wide ? 2 : 3);
#ifndef W95_NO_SCENE3
    s_w95_object3 objects[5];
    s_w95_point3 centers[5];

    for(int i = 0; i < 5; ++i){
        centers[i] = (s_w95_point3){0, 0, 12 * (2 - i)};
        objects[i] = (s_w95_object3){
            .id = i + 1u, .series = {.label = d->layers[i].name, .color = d->layers[i].color},
            .data = {.kind = W95_3D_VOXELS, .points = &centers[i], .count = 1, .size = {96, 64, 8}},
            .light = {.4, -.7, 1}
        };
    }

    w95_layout_next_hint(ctx, expand);
    w95_model_viewer(ctx, "Exploded composite", &d->model, objects, 5);
#endif
    w95_layout_next_hint(ctx, expand);

    if(w95_canvas_begin(ctx, "Section A", &d->drawing)){
        for(int i = 0; i < 5; ++i){
            s_w95_point section[] = {{0, i * 10}, {95, i * 10}, {90, i * 10 + 9}, {5, i * 10 + 9}};
            s_w95_shape layer = {.kind = W95_SHAPE_POLYGON, .id = i + 1u, .points = section, .count = 4, .fill = d->layers[i].color, .tooltip = d->layers[i].name};
            w95_canvas_draw(ctx, &d->drawing, NULL, &layer, 1);
        }

        w95_canvas_end(ctx, &d->drawing);
    }

    w95_layout_next_hint(ctx, expand);
    w95_layer_view(ctx, "Laminate", &d->layers_view, &stack, 1);
    int index = d->selection.count ? (int)d->ids[d->selection.count - 1] - 1 : -1;
#ifndef W95_NO_RESAMPLE
    s_w95_scientific_image image = {
        .source = {.data = d->data, .width = 150, .height = 50, .format = W95_SAMPLE_U16, .revision = 1},
        .spacing = {.01, .01}, .units = "mm"
    };
    s_w95_image_viewer *scan = &app->image;
    scan->flags = W95_IMAGE_CROSSHAIR | W95_IMAGE_SCALE | W95_IMAGE_INSPECT;
    scan->scale.map = w95_colormap(W95_MAP_VIRIDIS);
    scan->marked = index >= 0;

    if(scan->marked && (scan->crosshair.x <= 0 || (int)(scan->crosshair.y / 10) != index)){
        scan->crosshair = (s_w95_point){75.5, 10 * index + 5.5};
    }

    w95_layout_next_hint(ctx, expand);

    if(w95_image_viewer(ctx, "Section scan", scan, &image) && scan->picked){
        index = (int)(scan->crosshair.y / 10);
        w95_selection_set(&d->selection, index + 1u, false);
    }
#else
    (void)app;
#endif
    d->table.selected_row = index;
    w95_layout_next_hint(ctx, expand);
    w95_table(ctx, "Measurements", d->columns, 3, 5, 22, W95_TABLE_HEADER | W95_TABLE_SELECT_ROW | W95_TABLE_HLINES, &d->table, demo_layer_cell, d);

    if(index != d->table.selected_row){
        index = d->table.selected_row;
        w95_selection_set(&d->selection, index + 1, false);
    }

    w95_layout_next_hint(ctx, expand);

    if(w95_plot_begin(ctx, "Thickness along strip (µm)", W95_PLOT_NO_LEGEND | W95_PLOT_TOOLTIPS)){
        double curve[150];

        if(index >= 0 && index < 5){
            const s_w95_layer *l = &d->layers[index];

            for(int i = 0; i < 150; ++i){
                curve[i] = l->measured * 1000 + .6 * sin(i * .15 + index) + .09 * cos(i * .8);
            }

            w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = l->name, .color = l->color, .thickness = 2}, w95_xy(NULL, curve, 150), (s_w95_plot_options){0});
        }

        w95_plot_end(ctx);
    }

    w95_end_container(ctx);
}

/*========================================================================*/

static void demo_engineering(s_w95 *ctx, s_demo_engineering *app, s_w95_rect workspace){
    if(!app->open){
        return;
    }

    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.x + 10, workspace.y + 4, 1010, 640});

    if(!w95_begin_window(ctx, ENGINEERING_TITLE, initial, &app->open, W95_WINDOW_DEFAULT)){
        return;
    }

    static const s_w95_tab tabs[] = {
        {.label = "2D canvas"}, {.label = "3D model"}, {.label = "Layers"}, {.label = "Scientific image"}, {.label = "Navigation"}, {.label = "Linked views"}
    };

    if(w95_tabs_begin(ctx, "Engineering pages", tabs, DEMO_ENGINEERING_COUNT, &app->page)){
        static const int minimum[] = {270, 328, 365, 365, 300, 455};
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});

        if(!w95_scroll_panel_begin(ctx, "Workbench", 430, minimum[app->page], &app->scroll[app->page])){
            w95_tabs_end(ctx);
            w95_end_window(ctx);

            return;
        }

        switch(app->page){
            case DEMO_CANVAS:
                demo_canvas(ctx);
                break;
            case DEMO_LAYERS:
                demo_layers(ctx);
                break;
#ifndef W95_NO_SCENE3
            case DEMO_MODEL:
                demo_model(ctx);
                break;
            case DEMO_GIZMO:
                demo_gizmo(ctx);
                break;
#endif
#ifndef W95_NO_RESAMPLE
            case DEMO_SCIENTIFIC:
                demo_scientific(ctx);
                break;
#endif
            case DEMO_LINKED:
                demo_linked(ctx, app);
                break;
            default:
                w95_label(ctx, "This optional subsystem was disabled at build time.");
                break;
        }

        w95_scroll_panel_end(ctx);
        w95_tabs_end(ctx);
    }

    w95_end_window(ctx);
}
