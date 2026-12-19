#ifdef W95_NO_SCENE3
typedef struct{
    float azimuth;
    float elevation;
    int mesh_mode;
    bool ready;
} s_gallery_spatial_view;
#endif

/*========================================================================*/

static void gallery_spatial_mesh(s_w95_spatial_layer *data, s_w95_point3 *points, uint32_t *indices, uint32_t rings, uint32_t spokes){
    points[0] = (s_w95_point3){0, 0, .74};
    data->indices = indices;
    data->count = 1;

    for(uint32_t r = 0; r < rings; ++r){
        for(uint32_t j = 0; j < spokes; ++j){
            double angle = 6.283185307179586 * (j + .28 * (r % 2) + .11 * sin(1.7 * j + .9 * r)) / spokes;
            double radius = (r + 1.0) / rings * (1.0 + .07 * sin(3 * angle + .42 * r));
            double x = radius * cos(angle), y = radius * sin(angle);
            points[data->count++] = (s_w95_point3){x, y, .74 * cos(3.0 * radius) + .25 * x - .24 * sin(2.0 * y)};
            uint32_t a = 1 + r * spokes + j, b = 1 + r * spokes + (j + 1) % spokes;
            uint32_t *face = indices + 3 * data->triangles++;
            face[0] = r ? a - spokes : 0;
            face[1] = a;
            face[2] = b;

            if(r){
                face = indices + 3 * data->triangles++;
                face[0] = a - spokes;
                face[1] = b;
                face[2] = b - spokes;
            }
        }
    }
}

/*========================================================================*/

static void gallery_spatial(s_w95 *ctx, s_demo_gallery *g, int example){
    enum{
        SIDE = 21,
        CAPACITY = SIDE * SIDE,
        RINGS = 4,
        SPOKES = 15
    };

    static const char *const titles[] = {
        "Helical trajectory", "Point cloud", "Column heights", "Stem samples", "Rotational field",
        "Wireframe terrain", "Surface heights", "Elevation contours", "Elevation bands", "Occupied voxels", "Triangulated terrain"
    };
    static const double cuts[] = {-0.55, -0.3, -0.08, 0.12, 0.35, 0.57};
    bool indexed = example == GALLERY_TRIANGULATED;
    static const e_w95_spatial_kind modes[] = {W95_3D_SURFACE, W95_3D_WIREFRAME, W95_3D_CONTOUR, W95_3D_BANDS};
    s_w95_point3 points[CAPACITY], vectors[CAPACITY];
    uint32_t indices[3 * SPOKES * (2 * RINGS - 1)];

    if(example < 0 || (size_t)example >= sizeof(titles) / sizeof(titles[0])){
        return;
    }

#ifdef W95_NO_SCENE3
    //<----- the reduced build keeps the original fixed orthographic projection and sliders.
    s_gallery_spatial_view *view = w95_state(ctx, w95_id(ctx, "orbit"), sizeof(*view));

    if(!view){
        return;
    }

    if(!view->ready){
        view->azimuth = 35.0f;
        view->elevation = 28.0f;
        view->ready = true;
    }

    char angle[48];
    snprintf(angle, sizeof(angle), "Azimuth %.0f deg", (double)view->azimuth);

    if(demo_row_begin(ctx, "azimuth")){
        w95_label(ctx, angle);

        w95_slider(ctx, "##orbit azimuth", &view->azimuth, -180.0f, 180.0f);
        w95_end_container(ctx);
    }

    snprintf(angle, sizeof(angle), "Elevation %.0f deg", (double)view->elevation);

    if(demo_row_begin(ctx, "elevation")){
        w95_label(ctx, angle);

        w95_slider(ctx, "##orbit elevation", &view->elevation, -90.0f, 90.0f);
        w95_end_container(ctx);
    }

    if(indexed){
        static const char *const names[] = {"Surface", "Wireframe", "Contour lines", "Filled contour bands"};

        if(demo_row_begin(ctx, "surface style")){
            w95_label(ctx, "Triangles");

            w95_combo(ctx, "##triangle mode", names, 4, &view->mesh_mode);
            w95_end_container(ctx);
        }
    }

    if(!gallery_begin(ctx, titles[example], NULL, NULL, W95_PLOT_EQUAL | W95_PLOT_NO_LEGEND)){
        return;
    }

    s_w95_axis axis = {.flags = W95_AXIS_NO_GRID | W95_AXIS_NO_TICKS | W95_AXIS_NO_LABELS};
    w95_plot_axis(ctx, false, 0, axis);
    w95_plot_axis(ctx, true, 0, axis);
    s_w95_spatial_layer layers[4] = {0};
    const double radians = 0.017453292519943296;
    s_w95_camera3 camera = {.azimuth = view->azimuth * radians, .elevation = view->elevation * radians};
    s_w95_point3 origin = {-1.0, -1.0, -0.85};
    s_w95_point3 axes[][2] = {{origin, {1.15, -1.0, -0.85}}, {origin, {-1.0, 1.15, -0.85}}, {origin, {-1.0, -1.0, 1.0}}};
    static const char *const names[] = {"X", "Y", "Z"};

    for(int i = 0; i < 3; ++i){
        layers[i] = (s_w95_spatial_layer){.kind = W95_3D_LINE, .points = axes[i], .count = 2, .color = w95_plot_style(ctx)->axis};
        s_w95_point label;

        if(w95_project3(camera, axes[i][1], &label, NULL)){
            w95_plot_annotation(ctx, names[i], label, w95_plot_style(ctx)->axis);
        }
    }

#else
    s_gallery_camera *view = gallery_camera(ctx, example);

    if(!view){
        return;
    }

    s_w95_color_scale scale = {.range = {-0.8, 0.8}, .map = gallery_camera_controls(ctx, view, example)};
#endif
    s_w95_spatial_layer data = {.kind = indexed ? modes[view->mesh_mode] : (e_w95_spatial_kind)example, .points = points, .baseline = -0.85,
        .size = {0.15, 0.15, 0.15}, .levels = cuts, .level_count = sizeof(cuts) / sizeof(cuts[0]), .color_range = {-0.8, 0.8}};

    if(indexed){
        gallery_spatial_mesh(&data, points, indices, RINGS, SPOKES);
    }else if(data.kind == W95_3D_LINE || data.kind == W95_3D_SCATTER){
        data.count = data.kind == W95_3D_LINE ? 180 : 240;

        for(size_t i = 0; i < data.count; ++i){
            double t = (double)i / (data.count - 1);
            double angle_rad = data.kind == W95_3D_LINE ? t * 16.0 : i * 2.399963229728653;
            double radius = data.kind == W95_3D_LINE ? 0.75 : 0.95 * sqrt(fmax(0.0, 1.0 - (2.0 * t - 1.0) * (2.0 * t - 1.0)));
            points[i] = (s_w95_point3){radius * cos(angle_rad), radius * sin(angle_rad), 1.65 * t - 0.82};
        }
    }else if(data.kind == W95_3D_VOXELS){
        for(int z = -4; z <= 4; ++z){
            for(int y = -4; y <= 4; ++y){
                for(int x = -4; x <= 4; ++x){
                    int radius = x * x + y * y + z * z;

                    if(radius <= 17 && radius >= 10 && (x <= 0 || y >= 0)){
                        points[data.count++] = (s_w95_point3){0.2 * x, 0.2 * y, 0.2 * z};
                    }
                }
            }
        }

        data.size = (s_w95_point3){0.19, 0.19, 0.19};
    }else{
        int side = data.kind >= W95_3D_WIREFRAME ? SIDE : 9;
        data.rows = data.cols = (size_t)side;
        data.vectors = data.kind == W95_3D_ARROWS ? vectors : NULL;

        for(int row = 0; row < side; ++row){
            for(int col = 0; col < side; ++col){
                double x = 2.0 * col / (side - 1) - 1.0, y = 2.0 * row / (side - 1) - 1.0;
                double z = 0.8 * cos(3.1 * x + 0.65 * y) * cos(2.2 * y) * exp(-0.45 * (x * x + y * y));
                size_t i = data.count++;
                points[i] = (s_w95_point3){x, y, z};

                if(data.kind == W95_3D_ARROWS){
                    points[i].z = 0.38 * sin(x * 2.4) * cos(y * 2.0);
                    vectors[i] = (s_w95_point3){-0.21 * y, 0.21 * x, 0.15 * (1.0 - 0.6 * x * x)};
                }
            }
        }
    }

    s_w95_series series = {.label = titles[example], .thickness = data.kind == W95_3D_LINE ? 2.0f : 1.0f,
        .marker = data.kind == W95_3D_STEMS ? W95_MARKER_DIAMOND : W95_MARKER_CIRCLE, .marker_size = 3.0f};

#ifdef W95_NO_SCENE3
    layers[3] = data;
    w95_plot_spatial(ctx, series, camera, layers, sizeof(layers) / sizeof(layers[0]));
    gallery_end(ctx, g);
#else
    series.scale = &scale;
    s_w95_object3 object = {.series = series, .data = data};
    gallery_draw_scene(ctx, g, view, example, titles[example], &object, 1);
#endif
}
