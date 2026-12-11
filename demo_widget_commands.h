typedef struct{
    int width;
    int directory;
    int notes;
    int folders;
    bool icon_only;
    bool enabled;
    bool pinned;
} s_demo_widget_commands;

/*========================================================================*/

static void demo_widget_commands_init(s_demo_widget_commands *state){
    *state = (s_demo_widget_commands){.width = 345, .directory = 2, .enabled = true};
}

/*========================================================================*/

static void demo_widget_command_bars(s_w95 *ctx, s_demo_widget_commands *state, s_w95_image image){
    enum{
        NEW_NOTE = 1,
        NEW_FOLDER,
        PIN
    };

    static const s_w95_menu create[] = {
        {.label = "New &note", .command = NEW_NOTE}, {.label = "New &folder", .command = NEW_FOLDER}
    };
    const s_w95_tool tools[] = {
        {.action = {.label = "New note", .command = NEW_NOTE, .children = create, .count = 2}, .image = image, .icon_only = state->icon_only, .tooltip = "Create a note"},
        {.action = {.flags = W95_MENU_SEPARATOR}},
        {.action = {.label = "Pin folder", .command = PIN, .flags = (state->pinned ? W95_MENU_CHECKED : 0u) | (state->enabled ? 0u : W95_MENU_DISABLED)}}
    };
    if(demo_field_begin(ctx, "Bar width")){
        w95_stepper_int(ctx, "##command-width", &state->width, 40, 600, 16);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "command options")){
        w95_checkbox(ctx, "Icon only", &state->icon_only);

        w95_checkbox(ctx, "Enable pinning", &state->enabled);
        w95_end_container(ctx);
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = state->width, .maximum = state->width}});

    switch(w95_toolbar(ctx, "Sample commands", tools, 3)){
        case NEW_NOTE:
            ++state->notes;
            break;
        case NEW_FOLDER:
            ++state->folders;
            break;
        case PIN:
            state->pinned = !state->pinned;
            break;
    }

    char status[96];
    snprintf(status, sizeof(status), "Notes %d     Folders %d     %s", state->notes, state->folders, state->pinned ? "Pinned" : "Unpinned");
    w95_status(ctx, status);
    w95_separator(ctx);
    w95_label(ctx, "Folder path");
    static const char *const names[] = {"Desktop", "Documents", "Projects", "Archive"};
    static const int ids[] = {0, 1, 2, 3};
    s_w95_breadcrumb path[] = {
        {.label = names[0], .directory = 0, .siblings = names, .sibling_ids = ids, .sibling_count = 4},
        {.label = names[1], .directory = 1, .siblings = names + 1, .sibling_ids = ids + 1, .sibling_count = 3},
        {.label = names[state->directory], .directory = state->directory, .siblings = names + 2, .sibling_ids = ids + 2, .sibling_count = 2}
    };
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = state->width, .maximum = state->width}});
    int pick = w95_breadcrumb_bar(ctx, "Sample folders", path, state->directory > 1 ? 3 : state->directory + 1);

    if(pick >= 0){
        state->directory = pick;
    }

    w95_status(ctx, names[state->directory]);
}
