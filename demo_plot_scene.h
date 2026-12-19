#ifndef W95_NO_SCENE3

/*========================================================================*/

static s_w95_texture gallery_upload(void *user, const s_w95_raster3 *raster){
    s_gallery_target *target = user;
    if(target->texture && target->scene == target->owner && target->scene->cache_hit){
        return target->texture;
    }

    target->owner = target->scene;
    w95_glfw_delete_texture(target->backend, target->texture);
    target->texture = w95_glfw_texture(target->backend, raster->width, raster->height, raster->rgba);

    return target->texture;
}

/*========================================================================*/

static void gallery_measure(void *user, s_w95_hit3 hit){
    s_gallery_camera *camera = ((s_gallery_target *)user)->camera;
    camera->previous = camera->current;
    camera->current = hit;
}

/*========================================================================*/

static void gallery_section(s_w95 *ctx, s_gallery_camera *state, bool compact){
    w95_checkbox(ctx, "Slice X", &state->section);

    if(w95_slider(ctx, "##Cut position", &state->cut, -1, 1)){
        state->section = true;
    }

    char label[144];

    if(state->current.valid && state->previous.valid){
        s_w95_point3 delta;
        double distance = w95_distance3(state->previous.point, state->current.point, &delta);

        if(compact){
            snprintf(label, sizeof(label), "%.4g m", distance);
        }else{
            snprintf(label, sizeof(label), "Distance %.4g m   dX %.4g   dY %.4g   dZ %.4g", distance, delta.x, delta.y, delta.z);
        }
    }else{
        snprintf(label, sizeof(label), "%s", compact ? "Pick two points" : "Drag to rotate, Shift+drag to pan, wheel to zoom. Pick two points to measure.");
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
    w95_label(ctx, label);
}

/*========================================================================*/

static void gallery_camera_controls(s_w95 *ctx, s_gallery_camera *state, bool compact){
    static const char *const views[] = {"Isometric", "Front", "Rear", "Left", "Right", "Top", "Bottom"};
    static const char *const colors[] = {"Viridis", "Plasma", "Inferno", "Cividis", "Turbo", "Diverging", "Custom"};
    static const char *const groups[] = {"View", "Surface", "Section"};
    s_w95_view3 *view = &state->view;

    if(demo_row_begin(ctx, "camera")){
        if(compact){
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 82, .maximum = 82}});
            w95_combo(ctx, "##Controls", groups, 3, &state->group);
        }

        bool camera = !compact || state->group == 0;
        bool surface = !compact || state->group == 1;

        if(camera && w95_combo(ctx, "##Camera preset", views, 7, &state->orientation)){
            w95_view3_preset(view, (e_w95_view3_preset)state->orientation);
        }

        if(surface){
            w95_combo(ctx, "##Palette", colors, 7, &state->palette);
        }

        if(camera){
            w95_checkbox(ctx, "Perspective", &view->perspective);
            w95_checkbox(ctx, "Equal XYZ", &view->equal);
        }

        if(surface){
            w95_checkbox(ctx, "Lighting", &state->lighting);
            w95_checkbox(ctx, "Wire", &state->wire);
            w95_checkbox(ctx, "Edges", &state->edges);

            if(compact){
                w95_checkbox(ctx, "Stipple", &state->transparent);
            }
        }

        if(camera && w95_button(ctx, "Reset")){
            w95_view3_reset(view);
            state->orientation = 0;
            state->view.zoom = 1.04;
        }

        if(compact && state->group == 2){
            gallery_section(ctx, state, true);
        }

        w95_end_container(ctx);
    }

    if(!compact && demo_row_begin(ctx, "section")){
        w95_checkbox(ctx, "Stipple", &state->transparent);
        gallery_section(ctx, state, false);
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static double gallery_elevation(double x, double y){
    return 0.58 * sin(3.5 * x + 1.6 * y) * cos(3.1 * y) * exp(-0.4 * (x * x + y * y));
}

/*========================================================================*/

static void gallery_scene(s_w95 *ctx, s_demo_gallery *g, int example){
    enum{
        SIDE = 37,
        CAPACITY = SIDE * SIDE,
        PATH = 120
    };

    static const char *const titles[] = {"Surface survey", "Image and section planes", "Solid geometry", "Linked cameras", "100,000 samples", "Elevation study"};
    static const int maps[] = {W95_MAP_VIRIDIS, W95_MAP_PLASMA, W95_MAP_INFERNO, W95_MAP_CIVIDIS, W95_MAP_TURBO, W95_MAP_BWR};
    static const s_w95_color custom[] = {0x17224cffu, 0x008f9cffu, 0xaff1b2ffu, 0xffc448ffu, 0xab2739ffu};
    s_gallery_camera *state = w95_state(ctx, w95_id(ctx, "inspection"), sizeof(*state));

    if(!state){
        return;
    }

    if(!state->initialized){
        state->view = w95_view3_default();
        state->view.indicator = true;
        state->view.axes[0].label = "X (m)";
        state->view.axes[1].label = "Y (m)";
        state->view.axes[2].label = "Z (m)";
        state->view.axes[2].range = (s_w95_range){-0.8, 0.8};
        state->view.minor_ticks[0] = 2;
        state->view.tick_step[0] = 0.5;
        state->view.tick_step[1] = 0.5;
        state->view.tick_step[2] = 0.4;
        state->view.perspective = example == 2;
        state->view.zoom = 1.04;
        state->palette = example == 0 ? 4 : 0;
        state->lighting = example == 0 || example == 2;
        state->cut = 0.35f;
        state->initialized = true;
    }

    s_w95_rect client = w95_window_client(ctx);
    bool compact = client.w < 700 || client.h < 280;
    gallery_camera_controls(ctx, state, compact);
    s_w95_color_scale scale = {.range = {-0.62, 0.62}};
    scale.map = state->palette == 6 ? (s_w95_colormap){custom, 5, false} : w95_colormap(maps[state->palette]);
    s_w95_point3 terrain[CAPACITY], path[PATH], probes[6];
    uint8_t image[CAPACITY * 4];
    s_w95_point3 vertices[4][420], normals[4][420];
    uint32_t indices[4][2400];
    s_w95_point3 station = {-0.77, -0.5, 0.72};
    s_w95_point3 plane[] = {{-1, 1, -0.75}, {1, 1, -0.75}, {1, -1, -0.75}, {-1, -1, -0.75}};
    s_w95_point3 quad[] = {{-1, 0.72, -0.75}, {1, 0.72, -0.75}, {1, 0.72, 0.6}, {-1, 0.72, 0.6}};
    s_w95_point3 fin[] = {{-0.7, -0.6, -0.75}, {0.4, -0.45, -0.75}, {0, 0.3, 0.7}};
    s_w95_object3 objects[9] = {0};
    size_t count = 0;

    for(int i = 0; i < CAPACITY && example != 2 && example != 4; ++i){
        double x = 2.0 * (i % SIDE) / (SIDE - 1) - 1;
        double y = 2.0 * (i / SIDE) / (SIDE - 1) - 1;
        double z = gallery_elevation(x, y);
        terrain[i] = (s_w95_point3){x, y, z};
        if(example != 1){
            continue;
        }

        s_w95_color color = w95_color_value(&scale, gallery_elevation(x, -y));

        for(int k = 0; k < 4; ++k){
            image[4 * i + k] = (uint8_t)(color >> (24 - 8 * k));
        }
    }

    if(example == 5){
        static const double levels[] = {-0.45, -0.3, -0.15, 0, 0.15, 0.3, 0.45};
        s_w95_spatial_layer data = {.kind = W95_3D_BANDS, .points = terrain, .count = CAPACITY, .cols = SIDE, .rows = SIDE,
            .levels = levels, .level_count = sizeof(levels) / sizeof(levels[0])};
        objects[count++] = (s_w95_object3){.series = {.label = "Bands", .scale = &scale}, .data = data};
        data.kind = W95_3D_CONTOUR;
        objects[count++] = (s_w95_object3){.series = {.label = "Contours", .color = w95_plot_style(ctx)->axis, .thickness = 1}, .data = data};
    }

    if(example == 0 || example == 3){
        objects[count++] = (s_w95_object3){.series = {.label = "Terrain", .scale = &scale},
            .data = {.kind = W95_3D_SURFACE, .points = terrain, .count = CAPACITY, .cols = SIDE, .rows = SIDE}};

        for(int i = 0; i < PATH; ++i){
            double x = 1.9 * i / (PATH - 1) - 0.95;
            double y = 0.42 * sin(5.5 * x);
            path[i] = (s_w95_point3){x, y, gallery_elevation(x, y) + 0.21};

            if(i % 20 == 10){
                probes[i / 20] = path[i];
            }
        }

        objects[count++] = (s_w95_object3){.series = {.label = "Traverse", .color = w95_plot_style(ctx)->axis, .thickness = 2},
            .data = {.kind = W95_3D_LINE, .points = path, .count = PATH}};
        objects[count++] = (s_w95_object3){.series = {.label = "Samples", .color = W95_COLOR_YELLOW, .marker = W95_MARKER_DIAMOND,
            .marker_outline = w95_plot_style(ctx)->axis, .marker_size = 5}, .data = {.kind = W95_3D_SCATTER, .points = probes, .count = 6}};
        objects[count++] = (s_w95_object3){.series = {.label = "Label", .flags = W95_SERIES_NO_LEGEND},
            .data = {.kind = W95_3D_TEXT, .points = &station, .count = 1}, .text = "Survey"};
    }

    if(example == 1){
        objects[count++] = (s_w95_object3){.series = {.label = "Height image"}, .data = {.kind = W95_3D_IMAGE, .points = plane, .count = 4},
            .rgba = image, .width = SIDE, .height = SIDE};
        objects[count++] = (s_w95_object3){.series = {.label = "Quad", .color = 0x4389d7ffu, .opacity = 0.65f},
            .data = {.kind = W95_3D_QUADS, .points = quad, .count = 4}};
        objects[count++] = (s_w95_object3){.series = {.label = "Triangle", .color = 0xe87533ffu},
            .data = {.kind = W95_3D_TRIANGLES, .points = fin, .count = 3}};
    }

    if(example == 0 || example == 2){
        const s_w95_solid3 solids[] = {
            {.kind = W95_SOLID_SPHERE, .a = {-0.55, -0.35, 0.32}, .radius = example == 0 ? 0.15 : 0.38, .slices = 24, .stacks = 14},
            {.kind = W95_SOLID_FRUSTUM, .a = {0.5, 0.3, -0.6}, .b = {0.5, 0.3, 0.65}, .radius = 0.32, .top_radius = 0.32, .slices = 30},
            {.kind = W95_SOLID_FRUSTUM, .a = {0.46, -0.55, -0.65}, .b = {0.46, -0.55, 0.36}, .radius = 0.32, .slices = 30},
            {.kind = W95_SOLID_DISC, .a = {-0.5, 0.1, -0.6}, .b = {-0.5, 0.1, 1}, .radius = 0.48, .slices = 30}
        };
        static const char *const labels[] = {"Sphere", "Cylinder", "Cone", "Disc"};

        for(int i = 0; i < (example == 0 ? 1 : 4); ++i){
            size_t points, faces;

            if(w95_revolve3(solids[i], vertices[i], normals[i], 420, indices[i], 800, &points, &faces)){
                objects[count++] = (s_w95_object3){.series = {.label = labels[i], .scale = example == 2 && i == 1 ? &scale : NULL},
                    .data = {.kind = W95_3D_SURFACE, .points = vertices[i], .count = points, .indices = indices[i], .triangles = faces}, .normals = normals[i]};
            }
        }
    }

    if(example == 4){
        if(!g->cloud){
            g->cloud = malloc(100000 * sizeof(*g->cloud));

            if(!g->cloud){
                return;
            }

            uint32_t seed = 113u;

            for(int i = 0; i < 100000; ++i){
                double x = gallery_noise(&seed) * 2 - 1, y = gallery_noise(&seed) * 2 - 1;
                g->cloud[i] = (s_w95_point3){x, y, gallery_elevation(x, y) + 0.13 * (gallery_noise(&seed) - 0.5)};
            }
        }

        objects[count++] = (s_w95_object3){.series = {.label = "Cloud", .scale = &scale, .marker_size = 1},
            .data = {.kind = W95_3D_SCATTER, .points = g->cloud, .count = 100000}};
    }

    for(size_t i = 0; i < count; ++i){
        objects[i].wire = state->wire;
        objects[i].edges = state->edges ? w95_plot_style(ctx)->axis : 0;

        if(state->lighting){
            objects[i].light = (s_w95_point3){0.35, -0.52, 0.9};
        }

        if(state->transparent){
            objects[i].series.opacity = 0.55f;
        }
    }

    s_w95_plane3 cut = {{-1, 0, 0}, state->cut};
    bool linked = example == 3;

    if(linked && !w95_subplots_begin(ctx, "comparison", 1, 2, 6, NULL, NULL, W95_SUBPLOT_RESIZE)){
        return;
    }

    for(int i = 0; i <= (int)linked; ++i){
        if(linked && !w95_subplot_cell(ctx, 0, i)){
            continue;
        }

        unsigned flags = (linked ? W95_PLOT_NO_LEGEND : 0) | (compact ? W95_PLOT_NO_TITLE : 0);

        if(w95_plot_begin(ctx, i ? "Shared view / wireframe" : titles[example], flags)){
            s_w95_scene3 *scene = &state->scenes[i];
            g->target[i].camera = state;
            g->target[i].scene = scene;
            scene->revision = example == 4 ? 1u : 0u;
            scene->view = &state->view;
            scene->hide_text = client.h < 240;
            scene->hide_axes = client.h < 220;
            scene->planes = &cut;
            scene->plane_count = state->section ? 1 : 0;
            scene->upload = gallery_upload;
            scene->select = gallery_measure;
            scene->user = &g->target[i];

            if(i){
                objects[0].wire = true;
            }

            w95_plot_scene3(ctx, scene, objects, count);
            gallery_end(ctx, g);
            scene->planes = NULL;
            scene->plane_count = 0;
        }
    }

    if(linked){
        w95_subplots_end(ctx);
    }
}
#endif
