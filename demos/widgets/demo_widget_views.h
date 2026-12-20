enum{
    DEMO_VIEW_ICON_COUNT = 4096
};

typedef struct{
    int example;
    int count;
    int cell_w;
    int cell_h;
    int current;
    int opened;
    int fetched;
    bool multiple;
    bool wide;
    bool pinned[12];
    bool startup[12];
    uint8_t selection[(DEMO_VIEW_ICON_COUNT + 7) / 8];
    s_w95_scroll offset;
    s_w95_image image;
    char caption[32];
} s_demo_widget_views;

/*========================================================================*/

static void demo_widget_views_init(s_demo_widget_views *state){
    *state = (s_demo_widget_views){.count = DEMO_VIEW_ICON_COUNT, .cell_w = 88, .cell_h = 58, .current = -1, .opened = -1, .multiple = true, .wide = true};
}

/*========================================================================*/

static s_w95_icon demo_view_item(int index, void *user){
    s_demo_widget_views *state = user;
    ++state->fetched;
    snprintf(state->caption, sizeof(state->caption), "Item %04d", index + 1);

    return (s_w95_icon){state->caption, state->image};
}

/*========================================================================*/

static void demo_widget_views(s_w95 *ctx, s_demo_widget_views *state, s_w95_image image){
    static const char *const examples[] = {"Scrollable panel", "Icon view"};
    if(demo_field_begin(ctx, "Widget")){
        w95_combo(ctx, "##view-example", examples, 2, &state->example);
        w95_end_container(ctx);
    }

    char status[96];

    if(state->example == 0){
        if(demo_row_begin(ctx, "scroll options")){
            w95_checkbox(ctx, "Wide columns", &state->wide);

            if(w95_button(ctx, "Scroll to origin")){
                state->offset = (s_w95_scroll){0};
            }

            w95_end_container(ctx);
        }

        const int row = w95_style(ctx)->control_h + w95_style(ctx)->spacing;
        int column = state->wide ? 220 : 106;

        if(w95_scroll_panel_begin(ctx, "accessory panel", 3 * column, 12 * row, &state->offset)){
            w95_layout_grid(ctx, 3);
            s_w95_layout_tree *grid = w95_layout_tree_current(ctx);

            for(int i = 0; i < 3; ++i){
                w95_layout_track(grid, false, i, (s_w95_dimension){.preferred = column}, 1);
            }

            for(int i = 0; i < 12; ++i){
                char name[32];
                snprintf(name, sizeof(name), "Accessory %d", i + 1);
                w95_label(ctx, name);

                if(w95_push_id(ctx, name)){
                    w95_checkbox(ctx, "Pinned", &state->pinned[i]);
                    w95_checkbox(ctx, "Run at startup", &state->startup[i]);
                    w95_pop_id(ctx);
                }
            }

            w95_scroll_panel_end(ctx);
        }

        snprintf(status, sizeof(status), "Scroll offset   x %d   y %d", state->offset.x, state->offset.y);
    }else{
        if(demo_field_begin(ctx, "Items")){
            w95_stepper_int(ctx, "##icon-count", &state->count, 0, DEMO_VIEW_ICON_COUNT, 32);
            w95_end_container(ctx);
        }

        if(demo_field_begin(ctx, "Tile width")){
            w95_stepper_int(ctx, "##tile-width", &state->cell_w, 48, 180, 8);
            w95_end_container(ctx);
        }

        if(demo_field_begin(ctx, "Tile height")){
            w95_stepper_int(ctx, "##tile-height", &state->cell_h, 24, 108, 4);
            w95_end_container(ctx);
        }

        if(w95_checkbox(ctx, "Multiple selection", &state->multiple) && state->multiple){
            memset(state->selection, 0, sizeof(state->selection));

            if(state->current >= 0){
                state->selection[state->current / 8] = (uint8_t)(1u << (state->current % 8));
            }
        }

        int activated;
        state->image = image;
        state->image.width = state->image.height = 32;
        state->fetched = 0;
        w95_icon_view(ctx, "gallery icons", state->count, state->cell_w, state->cell_h, &state->current, state->multiple ? state->selection : NULL, &activated, demo_view_item, state);

        if(activated >= 0){
            state->opened = activated;
        }

        if(state->opened >= 0){
            snprintf(status, sizeof(status), "%d visible of %d     Last opened: Item %04d", state->fetched, state->count, state->opened + 1);
        }else{
            snprintf(status, sizeof(status), "%d visible of %d     Double-click an item to open it.", state->fetched, state->count);
        }
    }

    w95_status(ctx, status);
}
