#ifndef W95_NO_SCENE3
typedef struct{
    s_w95_model3 viewer;
    s_w95_view3 camera;
    s_w95_gizmo3 gizmo;
    s_w95_selection selection;
    uint64_t ids[8];
    s_w95_hit3 last;
    s_w95_measure3 span;
    s_w95_point3 points[3][194];
    s_w95_point3 normals[3][194];
    uint32_t indices[3][576];
    s_w95_object3 objects[6];
    s_w95_plane3 plane;
    bool initialized;
    bool measured;
    bool dimensions;
    bool housing;
    int mode;
    int cut;
    float position;
} s_demo_model;

/*========================================================================*/

static void demo_model_pick(void *user, s_w95_hit3 hit){
    s_demo_model *state = user;

    if(hit.valid && state->last.valid){
        state->span.a = state->last.point;
        state->span.b = hit.point;
        state->measured = true;
    }else{
        state->span.a = (s_w95_point3){-50, -43, -16};
        state->span.b = (s_w95_point3){50, -43, -16};
        state->measured = false;
    }

    state->last = hit;
}

/*========================================================================*/

static bool demo_model_init(s_demo_model *state){
    static const s_w95_solid3 parts[] = {
        {.kind = W95_SOLID_FRUSTUM, .a = {0, 0, 0}, .b = {0, 0, 18}, .radius = 39, .top_radius = 39, .slices = 48},
        {.kind = W95_SOLID_FRUSTUM, .a = {0, 0, 18}, .b = {0, 0, 28}, .radius = 25, .top_radius = 20, .slices = 48},
        {.kind = W95_SOLID_FRUSTUM, .a = {0, 0, 28}, .b = {0, 0, 64}, .radius = 12, .top_radius = 12, .slices = 48}
    };
    static const char *names[] = {"Flange", "Bearing", "Shaft"};
    static const s_w95_color colors[] = {0x4793bbffu, 0xf6b343ffu, 0xcddeeaffu};
    static const s_w95_point3 block = {0, 0, -8};
    static const s_w95_point3 bolts[] = {{31, 0, 21}, {0, 31, 21}, {-31, 0, 21}, {0, -31, 21}};
    static const s_w95_point3 stripe[] = {{-45, -43.1, 0}, {45, -43.1, 0}, {45, -43.1, -16}, {-45, -43.1, -16}};
    static const uint8_t decal[] = {
        249, 183, 41, 255, 24, 38, 48, 255, 249, 183, 41, 255, 24, 38, 48, 255,
        24, 38, 48, 255, 249, 183, 41, 255, 24, 38, 48, 255, 249, 183, 41, 255
    };

    for(int i = 0; i < 3; ++i){
        size_t vertices, triangles;

        if(!w95_revolve3(parts[i], state->points[i], state->normals[i], 194, state->indices[i], 192, &vertices, &triangles)){
            return false;
        }

        state->objects[i] = (s_w95_object3){
            .id = (uint64_t)i + 1u, .series = {.label = names[i], .color = colors[i]}, .normals = state->normals[i], .light = {0.5, -0.75, 1},
            .data = {.kind = W95_3D_SURFACE, .points = state->points[i], .count = vertices, .indices = state->indices[i], .triangles = triangles}
        };
    }

    state->objects[3] = (s_w95_object3){.id = 4, .series = {.label = "Fasteners", .color = 0x264664ffu}, .light = {0.5, -0.75, 1},
        .data = {.kind = W95_3D_VOXELS, .points = bolts, .count = 4, .size = {8, 8, 6}}};
    state->objects[4] = (s_w95_object3){.id = 5, .series = {.label = "Housing", .color = 0x7191a9ffu}, .light = {0.5, -0.75, 1},
        .data = {.kind = W95_3D_VOXELS, .points = &block, .count = 1, .size = {100, 86, 16}}};
    state->objects[5] = (s_w95_object3){.id = 6, .series = {.label = "Decal", .color = 0xf9b729ffu}, .rgba = decal, .width = 4, .height = 2,
        .data = {.kind = W95_3D_IMAGE, .points = stripe, .count = 4}};
    static const s_w95_color caps[] = {0x70c7dfffu, 0xffdb8bffu, 0xe8f6ffffu, 0x7694bdffu, 0xa3bad0ffu};

    for(int i = 0; i < 5; ++i){
        state->objects[i].cap = caps[i];
    }

    state->camera = w95_view3_default();
    state->gizmo = w95_gizmo3_default();
    state->gizmo.corner = W95_GIZMO3_TOP_RIGHT;
    state->selection = (s_w95_selection){.ids = state->ids, .capacity = 8};
    state->span = (s_w95_measure3){.a = {-50, -43, -16}, .b = {50, -43, -16}, .offset = 14, .units = "mm", .precision = 2};
    state->viewer = (s_w95_model3){
        .scene = {.view = &state->camera, .fit = true, .revision = 1, .gizmo = &state->gizmo, .planes = &state->plane,
            .section_color = 0xf64445ffu, .select = demo_model_pick, .user = state},
        .selection = &state->selection, .legend = true, .measurements = &state->span, .units = "mm", .highlight = 0xf04872ffu
    };
    state->housing = state->dimensions = state->initialized = true;

    return true;
}

/*========================================================================*/

static s_w95_view3 *demo_model(s_w95 *ctx){
    static const char *modes[] = {"Solid", "Wireframe", "Edges", "Stipple", "Points", "Flat", "Smooth", "Unlit", "Normals", "Depth"};
    static const char *cuts[] = {"Uncut", "Cut X", "Cut Y", "Cut Z"};
    s_demo_model *s = w95_state(ctx, w95_id(ctx, "Spindle settings"), sizeof(*s));

    if(!s || (!s->initialized && !demo_model_init(s))){
        return NULL;
    }

    s_w95_model3 *viewer = &s->viewer;
    bool compact = w95_client_rect(ctx).w < 560;
    s->gizmo.size = compact ? 86 : 116;
    s->gizmo.controls = compact ? W95_GIZMO3_FIT_SELECTED | W95_GIZMO3_RESET | W95_GIZMO3_AXES | W95_GIZMO3_GRID : W95_GIZMO3_CONTROLS;

    if(demo_row_begin(ctx, "Model display")){
        w95_combo(ctx, "##Mode", modes, 10, &s->mode);
        w95_checkbox(ctx, "Perspective", &s->camera.perspective);
        w95_checkbox(ctx, "Housing", &s->housing);

        if(w95_button(ctx, "Fit")){
            viewer->scene.fit = true;
        }

        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Model section")){
        w95_combo(ctx, "##Section", cuts, 4, &s->cut);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});

        if(w95_slider(ctx, "##Position", &s->position, -50, 64) && !s->cut){
            s->cut = 1;
        }

        w95_checkbox(ctx, "Measure", &s->dimensions);
        w95_checkbox(ctx, "Key", &viewer->legend);
        w95_end_container(ctx);
    }

    s->plane = (s_w95_plane3){{-(s->cut == 1), -(s->cut == 2), -(s->cut == 3)}, s->position};
    viewer->scene.plane_count = s->cut != 0;
    viewer->show_planes = s->cut != 0;
    viewer->mode = (e_w95_model_mode)s->mode;
    viewer->measurement_count = s->dimensions && (s->measured || (s->housing && !s->cut));
    s->objects[4].series.flags = s->objects[5].series.flags = s->housing ? 0u : W95_SERIES_HIDDEN;
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
    w95_model_viewer(ctx, "Spindle", viewer, s->objects, 6);

    char status[192];
    const char *label = viewer->selected_id ? s->objects[viewer->selected_id - 1].series.label : "Pick a part";

    if(s->measured && s->dimensions){
        snprintf(status, sizeof(status), "%s   |   %.3f mm between picks   |   Ctrl-click to toggle selection", label, w95_measure3_value(&s->span));
    }else{
        snprintf(status, sizeof(status), "%s   |   Click two points to measure   |   Shift-drag to pan", label);
    }

    w95_label(ctx, status);

    return &s->camera;
}
#endif
