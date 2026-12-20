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

static void demo_dock_pane(s_w95 *ctx, s_w95_split_region pane, const char *label){
    if(w95_split_region_begin(ctx, label, pane, 3)){
        w95_bevel(ctx, w95_split_region_bounds(ctx, pane), true);
        w95_label(ctx, label);
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_dock_content(s_w95 *ctx, int panel, void *user){
    s_demo_dock_content *data = user;
    s_demo_widget_arrangement *state = data->state;

    if(panel == DEMO_DOCK_PROJECT){
        demo_widget_project_tree(ctx, data->hierarchy);
    }else if(panel == DEMO_DOCK_SOURCE){
        w95_code_editor(ctx, "source", data->editor->code, &data->editor->options);
    }else{
        const s_w95_split_pane across[] = {{.pixels = 52, .minimum = 24, .maximum = 120, .collapsible = true}, {.weight = 2, .minimum = 32}, {.weight = 1, .minimum = 20}};
        const s_w95_split_pane down[] = {{.weight = 1, .minimum = 20}, {.weight = 2, .minimum = 24, .collapsible = true}};
        s_w95_split_region columns[3];
        s_w95_split_region rows[2];
        w95_checkbox(ctx, "Resize on release", &state->deferred);
        w95_splitter_regions(ctx, "three columns", true, 6, state->deferred, across, state->horizontal, 3, columns);
        demo_dock_pane(ctx, columns[0], "Left");

        if(w95_split_region_begin(ctx, "split middle", columns[1], 0)){
            w95_splitter_regions(ctx, "two rows", false, 5, state->deferred, down, state->vertical, 2, rows);
            demo_dock_pane(ctx, rows[0], "Top");
            demo_dock_pane(ctx, rows[1], "Bottom");
            w95_end_container(ctx);
        }

        demo_dock_pane(ctx, columns[2], "Right");
    }
}

/*========================================================================*/

static void demo_widget_arrangement(s_w95 *ctx, s_demo_widget_arrangement *state, s_demo_widget_hierarchy *hierarchy, s_demo_widget_code *editor){
    s_w95_dock_panel panels[DEMO_DOCK_COUNT];
    demo_dock_specs(state, panels);

    if(demo_row_begin(ctx, "workspace commands")){
        if(w95_button(ctx, "Save layout")){
            state->saved = state->layout;
            memcpy(state->saved_horizontal, state->horizontal, sizeof(state->horizontal));
            memcpy(state->saved_vertical, state->vertical, sizeof(state->vertical));
            state->has_saved = true;
        }

        w95_set_disabled(ctx, !state->has_saved);

        if(w95_button(ctx, "Restore")){
            w95_dock_restore(&state->layout, &state->saved, DEMO_DOCK_COUNT);
            memcpy(state->horizontal, state->saved_horizontal, sizeof(state->horizontal));
            memcpy(state->vertical, state->saved_vertical, sizeof(state->vertical));
        }

        w95_set_disabled(ctx, false);

        if(w95_button(ctx, "Reset")){
            state->ready = false;
            memset(state->horizontal, 0, sizeof(state->horizontal));
            memset(state->vertical, 0, sizeof(state->vertical));
        }

        w95_checkbox(ctx, "Lock project", &state->locked);
        w95_end_container(ctx);
    }

    if(!state->ready){
        state->ready = w95_dock_init(&state->layout, panels, DEMO_DOCK_COUNT);
        state->layout.edge[W95_DOCK_LEFT] = (s_w95_split_position){.set = true, .pixels = 220};
    }

    w95_label(ctx, "Drag a tab to dock. Hold Ctrl while dragging to float.");
    s_demo_dock_content content = {state, hierarchy, editor};
    w95_dockspace(ctx, "project workspace", panels, DEMO_DOCK_COUNT, &state->layout, demo_dock_content, &content);
}

/*========================================================================*/

static void demo_widget_arrangement_floats(s_w95 *ctx, s_demo_widget_arrangement *state, s_demo_widget_hierarchy *hierarchy, s_demo_widget_code *editor){
    s_w95_dock_panel panels[DEMO_DOCK_COUNT];
    demo_dock_specs(state, panels);
    s_demo_dock_content content = {state, hierarchy, editor};
    w95_dock_floats(ctx, "project workspace", panels, DEMO_DOCK_COUNT, &state->layout, demo_dock_content, &content);
}
