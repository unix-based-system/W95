#define DEMO_LAB_TITLE "Framework Lab"

enum{
    LAB_SETTINGS,
    LAB_STUDIO,
    LAB_ANALYSIS,
    LAB_REPORT,
    LAB_INSPECT,
    LAB_COUNT
};

enum{
    LAB_UNDO = 1,
    LAB_REDO,
    LAB_SAVE,
    LAB_RESTORE,
    LAB_COMMANDS,
    LAB_LANGUAGE,
    LAB_RESET
};

typedef struct{
    int rate;
    bool enabled;
    double gain;
    int coupling;
    unsigned flags;
    char name[32];
    s_w95_color color;
    double origin[3];
} s_demo_probe;

typedef struct{
    bool open;
    bool ready;
    bool palette;
    bool translated;
    bool expanded;
    bool advanced;
    bool overlay;
    int page;
    int width;
    int selection;
    int order[3];
    int dragging;
    int changes;
    char filter[96];
    char status[160];
    uint8_t bytes[2048];
    size_t saved;
    s_demo_probe probes[2];
    s_w95_binding fields[10];
    s_w95_action_def entries[7];
    s_w95_actions registry;
    s_w95_history *history;
    s_w95_table_state table;
    s_w95_column columns[5];
    s_w95_widget_info items[512];
    s_w95_widget_capture capture;
    s_w95_style effective;
} s_demo_lab;

/*========================================================================*/

static void demo_lab_fill(s_w95 *ctx){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
}

/*========================================================================*/

static void demo_lab_changed(void *user, size_t index){
    s_demo_lab *lab = user;
    (void)index;
    ++lab->changes;
}

/*========================================================================*/

static void demo_lab_drop(void *user, const char *path){
    s_demo_lab *lab = user;
    snprintf(lab->status, sizeof(lab->status), "Dropped file    %s", path);
}

/*========================================================================*/

static void demo_lab_bind(s_demo_lab *lab){
    static const char *const modes[] = {"DC", "AC", "Ground"};
    static const char *const flags[] = {"Peak detect", "Averaging", "Trigger"};
    static const u_w95_property rate = {.integer = 500};
    static const u_w95_property gain = {.number = 1};
    static const u_w95_property enabled = {.boolean = true};
    s_demo_probe *probe = &lab->probes[lab->selection == 1];
    s_w95_binding fields[] = {
        {.key = "primary", .label = "Acquisition", .type = W95_PROP_GROUP, .expanded = &lab->expanded},
        {.key = "on", .label = "Enabled", .type = W95_PROP_BOOL, .data = &probe->enabled, .initial = &enabled, .depth = 1},
        {.key = "name", .label = "Channel name", .type = W95_PROP_TEXT, .data = probe->name, .capacity = sizeof(probe->name), .depth = 1},
        {.key = "rate", .label = "Sample rate", .unit = "Hz", .type = W95_PROP_INT, .data = &probe->rate, .depth = 1,
         .bounded = true, .minimum = 1, .maximum = 50000, .initial = &rate, .description = "Choose a rate from 1 to 50,000 Hz."},
        {.key = "gain", .label = "Gain", .unit = "V/V", .type = W95_PROP_DOUBLE, .data = &probe->gain, .depth = 1,
         .bounded = true, .minimum = 0, .maximum = 100, .initial = &gain, .description = "The maximum gain is 100 V/V."},
        {.key = "more", .label = "Signal and display", .type = W95_PROP_GROUP, .expanded = &lab->advanced, .depth = 1},
        {.key = "mode", .label = "Coupling", .type = W95_PROP_ENUM, .data = &probe->coupling, .choices = modes, .count = 3, .depth = 2},
        {.key = "processing", .label = "Processing", .type = W95_PROP_FLAGS, .data = &probe->flags, .choices = flags, .count = 3, .depth = 2},
        {.key = "trace", .label = "Trace color", .type = W95_PROP_COLOR, .data = &probe->color, .depth = 2},
        {.key = "origin", .label = "Origin", .unit = "mm", .type = W95_PROP_VECTOR, .data = probe->origin, .count = 3, .depth = 2,
         .description = "Enter three coordinates separated by spaces."}
    };

    for(size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); ++i){
        fields[i].objects = lab->selection == 2 ? 2 : 1;
        fields[i].stride = sizeof(*probe);
        fields[i].changed = demo_lab_changed;
        fields[i].user = lab;
        lab->fields[i] = fields[i];
    }
}

/*========================================================================*/

static void demo_lab_command(s_w95 *ctx, int command, void *user){
    s_demo_lab *lab = user;
    s_w95_workspace p;
    bool ok = true;

    switch(command){
        case LAB_UNDO:
            ok = w95_history_undo(lab->history);
            break;
        case LAB_REDO:
            ok = w95_history_redo(lab->history);
            break;
        case LAB_SAVE:
        case LAB_RESTORE:{
            bool save = command == LAB_SAVE;
            ok = save ? w95_workspace_begin(&p, lab->bytes, sizeof(lab->bytes)) : w95_workspace_open(&p, lab->bytes, lab->saved);

            if(!save){
                ok = ok && w95_history_begin(lab->history, "Apply preset");
            }

            for(int i = 0; ok && i < 10; ++i){
                s_w95_binding b = lab->fields[i];

                if(b.type != W95_PROP_GROUP){
                    if(save){
                        b.objects = 1;
                    }

                    ok = w95_workspace_property(&p, &b, lab->history);
                }
            }

            if(save){
                lab->saved = ok ? p.bytes : 0;
            }else{
                w95_history_end(lab->history, ok);
            }
            break;
        }
        case LAB_COMMANDS:
            lab->palette = true;
            break;
        case LAB_LANGUAGE:{
            static const s_w95_translation translations[] = {{"Samples per second", "Monsters per seconde"}};
            s_w95_locale locale = {.entries = translations, .count = 1, .decimal = ',', .thousands = '.'};
            lab->translated = !lab->translated;
            w95_set_locale(ctx, lab->translated ? &locale : NULL);
            break;
        }
        case LAB_RESET:
            if(w95_history_begin(lab->history, "Restore defaults")){
                for(int i = 0; i < 10; ++i){
                    const s_w95_binding *b = lab->fields + i;

                    if(b->initial){
                        w95_property_write(b, b->initial, lab->history);
                    }
                }

                w95_history_end(lab->history, true);
            }
            break;
    }

    snprintf(lab->status, sizeof(lab->status), "%s%s", lab->entries[command - 1].name, ok ? "" : " failed");
    w95_request_frame(ctx, 0);
}

/*========================================================================*/

static void demo_lab_init(s_w95 *ctx, s_demo_lab *lab){
    static const char *const commands[] = {"Undo", "Redo", "Save preset", "Apply preset", "Commands", "Dutch units", "Restore defaults"};
    static const e_w95_key keys[] = {W95_KEY_Z, W95_KEY_Y, W95_KEY_S, W95_KEY_R};
    lab->ready = lab->expanded = lab->advanced = true;
    lab->history = w95_history_create(64, NULL);
    lab->width = 265;
    lab->selection = 2;
    lab->probes[0] = (s_demo_probe){.enabled = true, .rate = 1000, .gain = 1.25, .flags = 5, .name = "Pressure", .color = w95_plot_palette(ctx, 0)};
    lab->probes[1] = (s_demo_probe){.enabled = true, .rate = 500, .gain = 1, .flags = 2, .name = "Flow", .color = w95_plot_palette(ctx, 1)};

    for(int i = 0; i < 3; ++i){
        lab->order[i] = i;
    }

    for(int i = 0; i < 7; ++i){
        lab->entries[i] = (s_w95_action_def){.command = i + 1, .name = commands[i], .execute = demo_lab_command, .user = lab, .category = "Acquisition"};

        if(i < 4){
            lab->entries[i].shortcut = (s_w95_shortcut){.assigned = true, .ctrl = true, .key = keys[i]};
        }
    }

    lab->entries[LAB_SAVE - 1].description = "Save settings for the first selected channel.";
    lab->entries[LAB_COMMANDS - 1].description = "Press Ctrl+Shift+P to search.";
    w95_actions_init(&lab->registry, lab->entries, 7);
    lab->columns[0] = (s_w95_column){"Widget", W95_COL_WEIGHT, 2, 0};
    lab->columns[1] = (s_w95_column){"Type", W95_COL_FIXED, 114, 0};
    lab->columns[2] = (s_w95_column){"Bounds", W95_COL_FIXED, 160, 0};
    lab->columns[3] = (s_w95_column){"Layer", W95_COL_FIXED, 55, 0};
    lab->columns[4] = (s_w95_column){"State", W95_COL_FIXED, 110, 0};
    snprintf(lab->status, sizeof(lab->status), "Ctrl+Shift+P opens the command palette. Drop a file here to see its path.");
    w95_file_drop_callback(ctx, demo_lab_drop, lab);
}

/*========================================================================*/

static void demo_lab_order(s_w95 *ctx, s_demo_lab *lab){
    static const char *const names[] = {"Calibrate", "Filter", "Record"};
    const s_w95_id type = 0x574f524b;

    if(!demo_row_begin(ctx, "Pipeline")){
        return;
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_FIXED});
    w95_label(ctx, "Drag to reorder");
    int target = -1;

    for(int i = 0; i < 3; ++i){
        w95_button(ctx, names[lab->order[i]]);
        s_w95_id id = w95_last_widget_id(ctx);

        if(id && w95_mouse_capture(ctx) == id && !w95_drag_payload(ctx)){
            lab->dragging = i;
            w95_drag_start(ctx, id, (s_w95_payload){type, &lab->dragging, sizeof(int), W95_DROP_MOVE});
        }

        s_w95_payload payload;

        if(w95_drop_target(ctx, w95_last_rect(ctx), type, W95_DROP_MOVE, &payload) && payload.data == &lab->dragging){
            target = i;
        }
    }

    if(target >= 0 && target != lab->dragging){
        int order[3];
        memcpy(order, lab->order, sizeof(order));
        int from = lab->dragging;
        int item = order[from];

        if(from < target){
            memmove(order + from, order + from + 1, (size_t)(target - from) * sizeof(int));
        }else{
            memmove(order + target + 1, order + target, (size_t)(from - target) * sizeof(int));
        }

        order[target] = item;
        w95_history_set(lab->history, "Reorder processing", lab->order, order, sizeof(order));
    }

    w95_drag_preview(ctx, names[lab->order[lab->dragging]]);
    w95_end_container(ctx);
}

/*========================================================================*/

static void demo_lab_settings(s_w95 *ctx, s_demo_lab *lab){
    static const char *const channels[] = {"Channel A", "Channel B", "Both channels"};
    size_t position = w95_history_position(lab->history);
    lab->entries[LAB_UNDO - 1].disabled = !position;
    lab->entries[LAB_REDO - 1].disabled = position == w95_history_count(lab->history);
    lab->entries[LAB_RESTORE - 1].disabled = !lab->saved;
    lab->entries[LAB_LANGUAGE - 1].checked = lab->translated;
    s_w95_tool tools[7];
    char hints[7][32];

    for(int i = 0; i < 7; ++i){
        w95_action_tool(&lab->registry, i + 1, tools + i, hints[i], sizeof(hints[i]));
    }

    demo_lab_bind(lab);
    int command = w95_toolbar(ctx, "Commands", tools, 7);
    w95_action_execute(ctx, &lab->registry, command);

    if(demo_row_begin(ctx, "Channels")){
        w95_segments(ctx, "Source", channels, 3, &lab->selection, false);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_FIXED});
        w95_label(ctx, "Find");
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_edit(ctx, "##Filter", lab->filter, sizeof(lab->filter), false);
        w95_end_container(ctx);
    }

    demo_lab_bind(lab);
    demo_lab_fill(ctx);
    w95_inspector(ctx, "Settings", lab->fields, 10, &lab->width, lab->filter, lab->history);
    demo_lab_order(ctx, lab);
    char summary[256];
    char number[64];

    position = w95_history_position(lab->history);
    w95_format_number(ctx, lab->probes[lab->selection == 1].rate, 1, number, sizeof(number));
    snprintf(summary, sizeof(summary), "%s    %s     |     %d updates     |     Undo    %s", w95_translate(ctx, "Samples per second"), number,
             lab->changes, position ? w95_history_description(lab->history, position - 1) : "Empty");

    w95_label(ctx, summary);
    w95_status(ctx, lab->status);
    w95_command_palette(ctx, "Command palette", &lab->registry, (s_w95_shortcut){.key = W95_KEY_P, .assigned = true, .ctrl = true, .shift = true}, lab->palette);
    lab->palette = false;
    w95_action_shortcuts(ctx, &lab->registry);
}

/*========================================================================*/

static void demo_lab_cell(s_w95 *ctx, int row, int column, void *user){
    static const char *const kinds[] = {
        "Button", "Toggle", "Checkbox", "Radio", "Slider", "Progress", "Scrollbar", "Tab", "Combo", "Input", "Group", "Tree",
        "Window", "Title", "Window button", "Menu", "Menu item", "Popup", "Tooltip", "Table header", "Splitter", "Separator", "Panel", "Plot", "Canvas"
    };
    s_demo_lab *lab = user;
    const s_w95_widget_info *info = lab->items + row;
    char text[96];

    switch(column){
        case 0:
            w95_label(ctx, *info->name ? info->name : "(unnamed)");
            break;
        case 1:
            w95_label(ctx, (unsigned)info->kind < sizeof(kinds) / sizeof(kinds[0]) ? kinds[info->kind] : "Interaction");
            break;
        case 2:
            snprintf(text, sizeof(text), "%d,%d   %d x %d", info->bounds.x, info->bounds.y, info->bounds.w, info->bounds.h);
            w95_label(ctx, text);
            break;
        case 3:
            snprintf(text, sizeof(text), "%d", info->layer);
            w95_label(ctx, text);
            break;
        default:
            w95_label(ctx, info->duplicate ? "Duplicate ID" : info->action.disabled ? "Disabled" : info->action.held ? "Active" : info->action.focused ? "Focused" : info->action.hovered ? "Hover" : "Enabled");
            break;
    }
}

/*========================================================================*/

static void demo_lab_inspect(s_w95 *ctx, s_demo_lab *lab, bool *diagnostics){
    char line[256];
    s_w95_frame_stats stats = w95_frame_stats(ctx);
    s_w95_widget_capture *capture = &lab->capture;

    if(demo_row_begin(ctx, "Capture")){
        w95_checkbox(ctx, "Overlay selected bounds", &lab->overlay);
        w95_checkbox(ctx, "Performance window", diagnostics);
        snprintf(line, sizeof(line), "%u interactions    %u duplicate IDs    %u invalid    %u omitted", (unsigned)capture->count, (unsigned)capture->duplicates, (unsigned)capture->invalid, (unsigned)capture->dropped);
        w95_label(ctx, line);
        w95_end_container(ctx);
    }

    unsigned flags = W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_SELECT_ROW | W95_TABLE_STRIPED | W95_TABLE_RESIZE;
    demo_lab_fill(ctx);
    w95_table(ctx, "Interaction tree", lab->columns, 5, (int)capture->count, w95_control_height(ctx), flags, &lab->table, demo_lab_cell, lab);

    if(lab->table.selected_row >= 0 && (size_t)lab->table.selected_row < capture->count){
        const s_w95_widget_info *item = lab->items + lab->table.selected_row;
        snprintf(line, sizeof(line), "ID %016" PRIx64 "   Parent %016" PRIx64 "   Depth %d   Clip %d,%d   %d x %d",
                 item->id, item->parent, item->depth, item->clip.x, item->clip.y, item->clip.w, item->clip.h);
        w95_label(ctx, line);
        snprintf(line, sizeof(line), "Theme    %s     Overrides    %u     Text contrast    %.2f to 1     Value    %s", w95_theme_name(ctx, item->theme),
                 (unsigned)item->overrides, w95_contrast(lab->effective.text, lab->effective.face), item->value);
        w95_label(ctx, line);
        capture->selected = item->id;

        if(lab->overlay){
            w95_inspection_overlay(ctx, item);
        }
    }

    snprintf(line, sizeof(line), "Prior frame    %u commands    %u triangles    %u allocations    %u KiB live    %u KiB peak", (unsigned)stats.commands,
             (unsigned)stats.triangles, (unsigned)stats.allocations, (unsigned)(stats.bytes / 1024), (unsigned)(stats.peak_bytes / 1024));
    w95_status(ctx, line);
}

/*========================================================================*/

static void demo_lab_begin(s_w95 *ctx, s_demo_lab *lab){
    if(lab->open && lab->page == LAB_INSPECT){
        lab->capture = (s_w95_widget_capture){.items = lab->items, .capacity = sizeof(lab->items) / sizeof(lab->items[0]), .style = &lab->effective, .selected = lab->capture.selected};
        w95_observe(ctx, w95_capture_widget, &lab->capture);
    }
}

/*========================================================================*/

static void demo_lab(s_w95 *ctx, s_demo_lab *lab, s_w95_rect workspace, bool *diagnostics){
    w95_observe(ctx, NULL, NULL);

    if(!lab->open){
        return;
    }
    if(!lab->ready){
        demo_lab_init(ctx, lab);
    }

    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.x + 10, workspace.y + 8, 1024, 690});

    if(!w95_begin_window(ctx, DEMO_LAB_TITLE, initial, &lab->open, W95_WINDOW_DEFAULT)){
        return;
    }

    const s_w95_tab tabs[] = {
        {.label = "Application"}, {.label = "Studio"}, {.label = "Scientific analysis"}, {.label = "Reports and drawing"}, {.label = "Developer tools"}
    };
    demo_lab_fill(ctx);

    if(w95_tabs_begin(ctx, "Features", tabs, LAB_COUNT, &lab->page)){
        switch(lab->page){
            case LAB_SETTINGS:
                demo_lab_settings(ctx, lab);
                break;
            case LAB_STUDIO:
                demo_studio(ctx);
                break;
            case LAB_ANALYSIS:
                demo_analysis(ctx);
                break;
            case LAB_REPORT:
                demo_drawing(ctx);
                break;
            case LAB_INSPECT:
                demo_lab_inspect(ctx, lab, diagnostics);
                break;
        }

        w95_tabs_end(ctx);
    }

    w95_end_window(ctx);
}
