typedef struct{
    s_w95_dock_layout layout;
    s_w95_dock_layout saved;
    s_w95_split_position horizontal[3];
    s_w95_split_position vertical[2];
    s_w95_split_position saved_horizontal[3];
    s_w95_split_position saved_vertical[2];
    bool ready;
    bool has_saved;
    bool deferred;
    bool locked;
} s_demo_widget_arrangement;

typedef struct{
    s_demo_widget_arrangement *state;
    s_demo_widget_hierarchy *hierarchy;
    s_demo_widget_code *editor;
} s_demo_dock_content;

enum{
    DEMO_DOCK_PROJECT,
    DEMO_DOCK_SOURCE,
    DEMO_DOCK_LAYOUT,
    DEMO_DOCK_COUNT
};

/*========================================================================*/

static void demo_dock_specs(const s_demo_widget_arrangement *state, s_w95_dock_panel panels[DEMO_DOCK_COUNT]){
    panels[DEMO_DOCK_PROJECT] = (s_w95_dock_panel){.title = "Project##arrangement", .initial = W95_DOCK_LEFT, .min_w = 84, .max_w = 320, .min_h = 40};
    panels[DEMO_DOCK_SOURCE] = (s_w95_dock_panel){.title = "Source##arrangement", .initial = W95_DOCK_CENTER, .min_w = 104, .min_h = 60};
    panels[DEMO_DOCK_LAYOUT] = (s_w95_dock_panel){.title = "Splitters##arrangement", .initial = W95_DOCK_CENTER, .min_w = 80, .min_h = 50};
    panels[DEMO_DOCK_PROJECT].flags = state->locked ? W95_DOCK_NO_MOVE | W95_DOCK_NO_RESIZE | W95_DOCK_NO_CLOSE : 0u;
}

/*========================================================================*/

static void demo_dock_pane(s_w95 *ctx, s_w95_rect rect, const char *label){
    if(w95_begin_container(ctx, label, rect, 3)){
        w95_bevel(ctx, rect, true);
        w95_label(ctx, label);
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_dock_content(s_w95 *ctx, int panel, void *user){
    s_demo_dock_content *data = user;
    s_demo_widget_arrangement *state = data->state;
    int height = w95_available(ctx).h;

    if(panel == DEMO_DOCK_PROJECT){
        demo_widget_project_tree(ctx, data->hierarchy, height);
    }else if(panel == DEMO_DOCK_SOURCE){
        w95_code_editor(ctx, "source", data->editor->code, &data->editor->options, height);
    }else{
        const s_w95_split_pane across[] = {{.pixels = 52, .minimum = 24, .maximum = 120, .collapsible = true}, {.weight = 2, .minimum = 32}, {.weight = 1, .minimum = 20}};
        const s_w95_split_pane down[] = {{.weight = 1, .minimum = 20}, {.weight = 2, .minimum = 24, .collapsible = true}};
        s_w95_rect columns[3];
        s_w95_rect rows[2];
        w95_checkbox(ctx, "Resize on release", &state->deferred);
        w95_splitter_regions(ctx, "three columns", w95_available(ctx), true, 6, state->deferred, across, state->horizontal, 3, columns);
        w95_splitter_regions(ctx, "two rows", columns[1], false, 5, state->deferred, down, state->vertical, 2, rows);
        demo_dock_pane(ctx, columns[0], "Left");
        demo_dock_pane(ctx, rows[0], "Top");
        demo_dock_pane(ctx, rows[1], "Bottom");
        demo_dock_pane(ctx, columns[2], "Right");
    }
}

/*========================================================================*/

static void demo_widget_arrangement(s_w95 *ctx, s_demo_widget_arrangement *state, s_demo_widget_hierarchy *hierarchy, s_demo_widget_code *editor){
    s_w95_dock_panel panels[DEMO_DOCK_COUNT];
    demo_dock_specs(state, panels);

    if(w95_button(ctx, "Save layout")){
        state->saved = state->layout;
        memcpy(state->saved_horizontal, state->horizontal, sizeof(state->horizontal));
        memcpy(state->saved_vertical, state->vertical, sizeof(state->vertical));
        state->has_saved = true;
    }

    w95_same_line(ctx);
    w95_set_disabled(ctx, !state->has_saved);

    if(w95_button(ctx, "Restore")){
        w95_dock_restore(&state->layout, &state->saved, DEMO_DOCK_COUNT);
        memcpy(state->horizontal, state->saved_horizontal, sizeof(state->horizontal));
        memcpy(state->vertical, state->saved_vertical, sizeof(state->vertical));
    }

    w95_set_disabled(ctx, false);
    w95_same_line(ctx);

    if(w95_button(ctx, "Reset")){
        state->ready = false;
        memset(state->horizontal, 0, sizeof(state->horizontal));
        memset(state->vertical, 0, sizeof(state->vertical));
    }

    w95_same_line(ctx);
    w95_checkbox(ctx, "Lock project", &state->locked);

    if(!state->ready){
        state->ready = w95_dock_init(&state->layout, panels, DEMO_DOCK_COUNT);
        int width = demo_widget_clamp(w95_fraction(ctx, 0.44f), 120, 300);
        state->layout.edge[W95_DOCK_LEFT] = (s_w95_split_position){.set = true, .pixels = width};
    }

    w95_label(ctx, "Drag a tab to dock. Hold Ctrl while dragging to float.");
    s_w95_rect r = w95_available(ctx);
    r = w95_place(ctx, r.w, r.h > 160 ? r.h : 160);
    s_demo_dock_content content = {state, hierarchy, editor};
    w95_dockspace(ctx, "project workspace", r, panels, DEMO_DOCK_COUNT, &state->layout, demo_dock_content, &content);
}

/*========================================================================*/

static void demo_widget_arrangement_floats(s_w95 *ctx, s_demo_widget_arrangement *state, s_demo_widget_hierarchy *hierarchy, s_demo_widget_code *editor){
    s_w95_dock_panel panels[DEMO_DOCK_COUNT];
    demo_dock_specs(state, panels);
    s_demo_dock_content content = {state, hierarchy, editor};
    w95_dock_floats(ctx, "project workspace", panels, DEMO_DOCK_COUNT, &state->layout, demo_dock_content, &content);
}
