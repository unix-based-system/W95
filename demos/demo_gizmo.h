#ifndef W95_NO_SCENE3
typedef struct{
    bool initialized;
    bool linked;
    bool smooth;
    bool detached;
    int preset;
    s_w95_gizmo3 gizmo;
    s_w95_gizmo3 axes;
    s_w95_view3 camera;
    s_w95_view3 other;
    s_w95_scene3 scenes[2];
    s_w95_point3 field[21 * 21];
} s_demo_gizmo;

/*========================================================================*/

static void demo_gizmo_controls(s_w95 *ctx, s_demo_gizmo *state, bool wide){
    static const char *const names[] = {"Isometric", "Front", "Back", "Left", "Right", "Top", "Bottom", "Top edge"};
    static const s_w95_point3 directions[] = {{1, -1, 1}, {0, -1, 0}, {0, 1, 0}, {-1, 0, 0}, {1, 0, 0}, {0, 0, 1}, {0, 0, -1}, {0, -1, 1}};

    if(demo_row_begin(ctx, "Camera presets")){
        bool changed = w95_combo(ctx, "##Camera", names, 8, &state->preset);

        if(w95_button(ctx, "Apply") || changed){
            w95_gizmo3_orient(&state->camera, &state->gizmo, directions[state->preset], w95_input(ctx)->time);
        }

        w95_checkbox(ctx, "Smooth", &state->smooth);
        state->gizmo.duration = state->smooth ? 0.45 : 0.0;
        w95_checkbox(ctx, "Negative axes", &state->gizmo.negative);

        if(wide){
            if(w95_checkbox(ctx, "Linked cameras", &state->linked)){
                state->other = state->camera;
            }

            w95_checkbox(ctx, "Detach cube", &state->detached);
        }

        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_gizmo(s_w95 *ctx){
    s_demo_gizmo *state = w95_state(ctx, w95_id(ctx, "Rotation controls"), sizeof(*state));

    if(!state){
        return;
    }

    if(!state->initialized){
        state->initialized = state->linked = state->smooth = true;
        state->camera = state->other = w95_view3_default();
        state->gizmo = state->axes = w95_gizmo3_default();
        state->gizmo.negative = true;
        state->axes.cube = false;
        state->axes.size = 82;
        state->axes.corner = W95_GIZMO3_TOP_RIGHT;

        for(int i = 0; i < 21 * 21; ++i){
            double x = (i % 21 - 10) / 10.0, y = (i / 21 - 10) / 10.0;
            double z = 0.75 * cos(4 * hypot(x, y)) * exp(-x * x - y * y) + 0.15 * x;
            state->field[i] = (s_w95_point3){x, y, z};
        }
    }

    bool wide = w95_client_rect(ctx).w >= 650;
    demo_gizmo_controls(ctx, state, wide);
    bool detached = wide && state->detached;
    state->gizmo.controls = detached ? W95_GIZMO3_CONTROLS & ~(W95_GIZMO3_FIT_SELECTED | W95_GIZMO3_FIT) : W95_GIZMO3_CONTROLS;
    state->gizmo.corner = detached ? W95_GIZMO3_CENTER : W95_GIZMO3_TOP_LEFT;
    state->gizmo.size = detached ? 156 : 104;
    state->axes.negative = state->gizmo.negative;
    w95_label(ctx, wide ? "Click a face, edge or corner. Drag either plot to orbit. Ctrl-click Undo to save an orientation." : "Click the cube or drag the plot to orbit.");
    s_w95_layout_hint expand = {.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING};
    w95_layout_next_hint(ctx, expand);

    if(!w95_panel_begin(ctx, "Camera panels", 0)){
        return;
    }

    w95_layout_grid(ctx, wide ? 2 : 1);

    if(detached){
        w95_layout_next_hint(ctx, expand);
        w95_gizmo3(ctx, "Standalone cube", &state->camera, &state->gizmo);
    }

    s_w95_color_scale scale = {.range = {-0.6, 0.8}, .map = w95_colormap(W95_MAP_TURBO)};
    s_w95_object3 object = {
        .series = {.label = "Height", .scale = &scale, .marker_size = 3},
        .data = {.kind = W95_3D_SURFACE, .points = state->field, .count = 21 * 21, .cols = 21, .rows = 21}
    };

    for(int i = 0; i < (wide && !detached ? 2 : 1); ++i){
        s_w95_scene3 *scene = state->scenes + i;
        scene->view = i && !state->linked ? &state->other : &state->camera;
        scene->gizmo = i || detached ? &state->axes : &state->gizmo;
        scene->revision = 1;
        object.data.kind = i ? W95_3D_SCATTER : W95_3D_SURFACE;
        w95_layout_next_hint(ctx, expand);

        if(w95_plot_begin(ctx, i ? "Sample points" : "Measured surface", W95_PLOT_NO_LEGEND)){
            w95_plot_scene3(ctx, scene, &object, 1);
            w95_plot_end(ctx);
        }
    }

    w95_end_container(ctx);
}
#endif
