#ifndef W95_NO_SCENE3

/*========================================================================*/

//<----- keep the current example's raster and backend texture for each viewport.
static void gallery_end_scene(s_w95 *ctx, s_demo_gallery *g, int index){
    s_w95_id id = w95_plot_id(ctx);
    gallery_end(ctx, g);

    if(g->scene_ids[index] && g->scene_ids[index] != id){
        w95_scene3_drop_cache(ctx, g->scene_ids[index]);
    }

    g->scene_ids[index] = id;
}

/*========================================================================*/

static void gallery_measure(void *user, s_w95_hit3 hit){
    s_gallery_camera *camera = user;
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

static s_gallery_camera *gallery_camera(s_w95 *ctx, int example){
    s_gallery_camera *state = w95_state(ctx, w95_id(ctx, "inspection"), sizeof(*state));

    if(state && !state->initialized){
        state->view = w95_view3_default();
        state->view.indicator = true;
        state->view.axes[0].label = "X (m)";
        state->view.axes[1].label = "Y (m)";
        state->view.axes[2].label = "Z (m)";
        state->view.perspective = example == GALLERY_SOLIDS;
        state->scenes[0].fit = true;
        state->palette = example < GALLERY_SURVEY ? 7 : example == GALLERY_SURVEY ? 4 : 0;
        state->lighting = example == GALLERY_SURVEY || example == GALLERY_SOLIDS || example == W95_3D_BARS || example == W95_3D_VOXELS;
        state->cut = 0.35f;
        state->initialized = true;

        for(int i = 0; i < 3; ++i){
            state->view.minor_ticks[i] = 1;
        }
    }

    return state;
}

/*========================================================================*/

static bool gallery_camera_compact(s_w95 *ctx){
    s_w95_rect client = w95_window_client(ctx);

    return client.w < 700 || client.h < 280;
}

/*========================================================================*/

static void gallery_preset(s_w95 *ctx, s_gallery_camera *state){
    static const char *const views[] = {"Isometric", "Front", "Rear", "Left", "Right", "Top", "Bottom", "Custom"};
    int count = state->orientation > W95_VIEW3_BOTTOM ? 8 : 7;

    if(w95_combo(ctx, "##Camera preset", views, count, &state->orientation)){
        w95_view3_preset(&state->view, (e_w95_view3_preset)state->orientation);
    }
}

/*========================================================================*/

static void gallery_camera_buttons(s_w95 *ctx, s_gallery_camera *state){
    if(w95_button(ctx, "Fit")){
        state->scenes[0].fit = true;
    }

    w95_tooltip(ctx, "Fit the camera to the visible data, keeping the current orientation.");

    if(w95_button(ctx, "Reset")){
        w95_view3_reset(&state->view);
        state->orientation = 0;
    }

    w95_tooltip(ctx, "Restore the starting view, pan and zoom.");
}

/*========================================================================*/

static void gallery_camera_modes(s_w95 *ctx, s_gallery_camera *state, bool compact){
    w95_checkbox(ctx, compact ? "Persp." : "Perspective", &state->view.perspective);
    w95_checkbox(ctx, compact ? "Equal" : "Equal XYZ", &state->view.equal);
    w95_tooltip(ctx, "Use equal physical units, or scale each dimension independently.");
}

/*========================================================================*/

static void gallery_mesh_mode(s_w95 *ctx, int *mode){
    static const char *const names[] = {"Surface", "Wireframe", "Contour lines", "Filled contour bands"};

    w95_combo(ctx, "##triangle mode", names, 4, mode);
}

/*========================================================================*/

static s_w95_colormap gallery_camera_controls(s_w95 *ctx, s_gallery_camera *state, int example){
    static const char *const colors[] = {"Viridis", "Plasma", "Inferno", "Cividis", "Turbo", "Diverging", "Custom", "Plot style"};
    static const char *const groups[] = {"View", "Style", "Section", "Mode"};
    static const int maps[] = {W95_MAP_VIRIDIS, W95_MAP_PLASMA, W95_MAP_INFERNO, W95_MAP_CIVIDIS, W95_MAP_TURBO, W95_MAP_BWR};
    static const s_w95_color custom[] = {0x17224cffu, 0x008f9cffu, 0xaff1b2ffu, 0xffc448ffu, 0xab2739ffu};
    bool compact = gallery_camera_compact(ctx);
    bool mesh = example == GALLERY_TRIANGULATED;
    bool surface = example == W95_3D_BARS || example == W95_3D_SURFACE || example == W95_3D_VOXELS || mesh ||
                   (example >= GALLERY_SURVEY && example <= GALLERY_LINKED);

    if(demo_row_begin(ctx, "camera")){
        if(compact){
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 82, .maximum = 82}});
            w95_combo(ctx, "##Controls", groups, mesh ? 4 : 3, &state->group);
        }

        bool camera = !compact || state->group == 0;
        bool style = !compact || state->group == 1;

        if(camera){
            gallery_preset(ctx, state);
        }

        if(style){
            w95_combo(ctx, "##Palette", colors, 8, &state->palette);
        }

        if(camera){
            gallery_camera_modes(ctx, state, compact);
        }

        if(mesh && (!compact || state->group == 3)){
            gallery_mesh_mode(ctx, &state->mesh_mode);
        }

        if(style){
            if(surface && (!mesh || state->mesh_mode == 0)){
                w95_checkbox(ctx, "Lighting", &state->lighting);

                if(!mesh){
                    w95_checkbox(ctx, "Wire", &state->wire);
                }

                w95_checkbox(ctx, "Edges", &state->edges);
            }

            if(compact){
                w95_checkbox(ctx, "Stipple", &state->transparent);
            }
        }

        if(camera){
            gallery_camera_buttons(ctx, state);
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

    if(state->palette == 7){
        return w95_plot_style(ctx)->colormap;
    }

    return state->palette == 6 ? (s_w95_colormap){custom, 5, false} : w95_colormap(maps[state->palette]);
}

/*========================================================================*/

static void gallery_draw_scene(s_w95 *ctx, s_demo_gallery *g, s_gallery_camera *state, int example, const char *title, s_w95_object3 *objects, size_t count){
    bool boxes = example == W95_3D_VOXELS || example == W95_3D_BARS;

    for(size_t i = 0; i < count; ++i){
        objects[i].wire = state->wire;
        objects[i].edges = state->edges ? w95_plot_style(ctx)->axis : 0;

        //<----- only the closed, solid boxes in these orthographic examples have
        //<----- fully hidden rear faces. cuts and outlines need the original geometry.
        if(boxes && !state->view.perspective && !state->section && !state->wire && !state->edges && !state->transparent){
            objects[i].cull = true;
        }

        if(state->lighting){
            objects[i].light = (s_w95_point3){0.35, -0.52, 0.9};
        }

        if(state->transparent){
            objects[i].series.opacity = 0.55f;
        }
    }

    s_w95_plane3 cut = {{-1, 0, 0}, state->cut};
    bool linked = example == GALLERY_LINKED;
    bool compact = gallery_camera_compact(ctx);

    if(linked && !w95_subplots_begin(ctx, "comparison", 1, 2, 6, NULL, NULL, W95_SUBPLOT_RESIZE)){
        return;
    }

    for(int i = 0; i <= (int)linked; ++i){
        if(linked && !w95_subplot_cell(ctx, 0, i)){
            continue;
        }

        unsigned flags = (linked || example < GALLERY_SURVEY || example == GALLERY_AXES ? W95_PLOT_NO_LEGEND : 0) | (compact ? W95_PLOT_NO_TITLE : 0);

        if(w95_plot_begin(ctx, i ? "Shared view / wireframe" : title, flags)){
            s_w95_scene3 *scene = &state->scenes[i];
            //<----- the height image bakes palette colors into borrowed pixels.
            //<----- the axes editor can replace the geometry as the user edits ranges.
            scene->revision = example == GALLERY_IMAGE_PLANES || example == GALLERY_AXES ? 0u : 1u;
            scene->view = &state->view;
            scene->hide_text = w95_window_client(ctx).h < 240;
            scene->planes = &cut;
            scene->plane_count = state->section ? 1 : 0;
            scene->select = gallery_measure;
            scene->user = state;

            if(i){
                objects[0].wire = true;
            }

            s_w95_quat3 before = state->view.rotation;
            w95_plot_scene3(ctx, scene, objects, count);
            gallery_end_scene(ctx, g, i);
            s_w95_quat3 after = state->view.rotation;

            //<----- let the user reselect the same preset after orbiting away from it.
            if(before.x != after.x || before.y != after.y || before.z != after.z || before.w != after.w){
                s_w95_quat3 home = state->view.home;
                bool reset = after.x == home.x && after.y == home.y && after.z == home.z && after.w == home.w;
                state->orientation = reset ? W95_VIEW3_ISOMETRIC : W95_VIEW3_BOTTOM + 1;
            }

            scene->planes = NULL;
            scene->plane_count = 0;
        }
    }

    if(linked){
        w95_subplots_end(ctx);
    }
}

/*========================================================================*/

static double gallery_elevation(double x, double y){
    return 0.58 * sin(3.5 * x + 1.6 * y) * cos(3.1 * y) * exp(-0.4 * (x * x + y * y));
}

/*========================================================================*/

static void gallery_zoom(s_w95 *ctx, s_demo_gallery *g){
    enum{
        SIDE = 65,
        COUNT = SIDE * SIDE
    };

    static const char *const labels[] = {"1x", "2x", "4x", "8x", "32x", "1024x", "100000x"};
    static const int zooms[] = {1, 2, 4, 8, 32, 1024, 100000};
    s_w95_point3 *points = w95_state(ctx, w95_id(ctx, "Terrain"), COUNT * sizeof(*points));

    if(!points){
        return;
    }

    if(!points[0].x){
        for(int i = 0; i < COUNT; ++i){
            double x = 2.0 * (i % SIDE) / (SIDE - 1) - 1;
            double y = 2.0 * (i / SIDE) / (SIDE - 1) - 1;
            points[i] = (s_w95_point3){x, y, gallery_elevation(x, y)};
        }
    }

    if(demo_row_begin(ctx, "Stress options")){
        w95_label(ctx, "Zoom");
        w95_combo(ctx, "##Magnification", labels, sizeof(zooms) / sizeof(zooms[0]), &g->zoom);
        w95_checkbox(ctx, "Orbit", &g->rotate);
        w95_checkbox(ctx, "Edges", &g->edges);
        w95_checkbox(ctx, "Cache", &g->cache);
        w95_end_container(ctx);
    }

    s_w95_view3 view = w95_view3_default();
    view.zoom = zooms[g->zoom];

    if(g->rotate){
        double t = glfwGetTime();
        w95_view3_orbit(&view, 0.75 + 0.2 * sin(t), 0.6 + 0.1 * cos(t));
        view.pan.x = 0.04 * cos(t);
    }

    s_w95_scene3 scene = {.view = &view, .revision = g->cache ? 1u : 0u};
    s_w95_color_scale scale = {.range = {-0.62, 0.62}, .map = w95_colormap(W95_MAP_TURBO)};
    s_w95_object3 object = {
        .series = {.label = "Terrain", .scale = &scale}, .light = {0.35, -0.52, 0.9}, .edges = g->edges ? w95_plot_style(ctx)->axis : 0,
        .data = {.kind = W95_3D_SURFACE, .points = points, .count = COUNT, .rows = SIDE, .cols = SIDE}
    };

    if(w95_plot_begin(ctx, "8,192 triangles", W95_PLOT_NO_LEGEND | W95_PLOT_NO_INPUT)){
        w95_plot_scene3(ctx, &scene, &object, 1);
        gallery_end_scene(ctx, g, 0);
    }
}

/*========================================================================*/

static void gallery_scene(s_w95 *ctx, s_demo_gallery *g, int example){
    enum{
        SIDE = 37,
        CAPACITY = SIDE * SIDE,
        PATH = 120
    };

    s_gallery_camera *state = gallery_camera(ctx, example);

    if(!state){
        return;
    }

    s_w95_color_scale scale = {.range = {-0.62, 0.62}, .map = gallery_camera_controls(ctx, state, example)};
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

    for(int i = 0; i < CAPACITY && example != GALLERY_SOLIDS && example != GALLERY_CLOUD; ++i){
        double x = 2.0 * (i % SIDE) / (SIDE - 1) - 1;
        double y = 2.0 * (i / SIDE) / (SIDE - 1) - 1;
        double z = gallery_elevation(x, y);
        terrain[i] = (s_w95_point3){x, y, z};

        if(example != GALLERY_IMAGE_PLANES){
            continue;
        }

        s_w95_color color = w95_color_value(&scale, gallery_elevation(x, -y));

        for(int k = 0; k < 4; ++k){
            image[4 * i + k] = (uint8_t)(color >> (24 - 8 * k));
        }
    }

    if(example == GALLERY_ELEVATION){
        static const double levels[] = {-0.45, -0.3, -0.15, 0, 0.15, 0.3, 0.45};
        s_w95_spatial_layer data = {.kind = W95_3D_BANDS, .points = terrain, .count = CAPACITY, .cols = SIDE, .rows = SIDE,
            .levels = levels, .level_count = sizeof(levels) / sizeof(levels[0])};
        objects[count++] = (s_w95_object3){.series = {.label = "Bands", .scale = &scale}, .data = data};
        data.kind = W95_3D_CONTOUR;
        objects[count++] = (s_w95_object3){.series = {.label = "Contours", .color = w95_plot_style(ctx)->axis, .thickness = 1}, .data = data};
    }

    if(example == GALLERY_SURVEY || example == GALLERY_LINKED){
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

    if(example == GALLERY_IMAGE_PLANES){
        objects[count++] = (s_w95_object3){.series = {.label = "Height image"}, .data = {.kind = W95_3D_IMAGE, .points = plane, .count = 4},
            .rgba = image, .width = SIDE, .height = SIDE};
        objects[count++] = (s_w95_object3){.series = {.label = "Quad", .color = 0x4389d7ffu, .opacity = 0.65f},
            .data = {.kind = W95_3D_QUADS, .points = quad, .count = 4}};
        objects[count++] = (s_w95_object3){.series = {.label = "Triangle", .color = 0xe87533ffu},
            .data = {.kind = W95_3D_TRIANGLES, .points = fin, .count = 3}};
    }

    if(example == GALLERY_SURVEY || example == GALLERY_SOLIDS){
        const s_w95_solid3 solids[] = {
            {.kind = W95_SOLID_SPHERE, .a = {-0.55, -0.35, 0.32}, .radius = example == GALLERY_SURVEY ? 0.15 : 0.38, .slices = 24, .stacks = 14},
            {.kind = W95_SOLID_FRUSTUM, .a = {0.5, 0.3, -0.6}, .b = {0.5, 0.3, 0.65}, .radius = 0.32, .top_radius = 0.32, .slices = 30},
            {.kind = W95_SOLID_FRUSTUM, .a = {0.46, -0.55, -0.65}, .b = {0.46, -0.55, 0.36}, .radius = 0.32, .slices = 30},
            {.kind = W95_SOLID_DISC, .a = {-0.5, 0.1, -0.6}, .b = {-0.5, 0.1, 1}, .radius = 0.48, .slices = 30}
        };
        static const char *const labels[] = {"Sphere", "Cylinder", "Cone", "Disc"};

        for(int i = 0; i < (example == GALLERY_SURVEY ? 1 : 4); ++i){
            size_t points, faces;

            if(w95_revolve3(solids[i], vertices[i], normals[i], 420, indices[i], 800, &points, &faces)){
                objects[count++] = (s_w95_object3){.series = {.label = labels[i], .scale = example == GALLERY_SOLIDS && i == 1 ? &scale : NULL},
                    .data = {.kind = W95_3D_SURFACE, .points = vertices[i], .count = points, .indices = indices[i], .triangles = faces}, .normals = normals[i]};
            }
        }
    }

    if(example == GALLERY_CLOUD){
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

    gallery_draw_scene(ctx, g, state, example, gallery_examples[GALLERY_SPATIAL].names[example], objects, count);
}
#endif
