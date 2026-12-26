#ifndef W95_NO_STUDIO

typedef struct{
    int page;
    s_w95_console *console;
    s_w95_diff *diff;
    s_w95_code *output;
    s_w95_assets assets;
    s_w95_timeline timeline;
    s_w95_curve curve;
    s_w95_selection selection;
    uint64_t ids[16];
    s_w95_knot knots[5];
    s_w95_time_item items[10];
    s_w95_time_track tracks[4];
    int interpolation;
    int hunk;
    int step;
    int notice;
    int filter;
    int channel;
    int sample_rate;
    bool configured;
    bool validation;
    bool advanced;
    bool expanded;
    bool follow;
    bool inline_view;
    bool collapse;
    bool read_only;
    bool merged;
    bool failed;
    bool initialized;
    char name[64];
    char search[80];
    char result[96];
    s_w95_transition transition;
    s_w95_notice messages[4];
    s_w95_check_item checks[4];
    double time;
    const char *drag;
    const char *pinned;
    s_w95 *ctx;
#if defined(W95_DEMO_SCHEDULER) && !defined(W95_NO_APPLICATION)
    s_w95_history *history;
    bool editing;
#endif
} s_demo_studio;

static s_demo_studio demo_studio_state;

/*========================================================================*/

static void demo_studio_destroy(void){
    s_demo_studio *d = &demo_studio_state;
    w95_console_destroy(d->console);
    w95_diff_destroy(d->diff);
    w95_code_destroy(d->output);
    w95_assets_free(&d->assets);
#if defined(W95_DEMO_SCHEDULER) && !defined(W95_NO_APPLICATION)
    w95_history_destroy(d->history);
#endif
    *d = (s_demo_studio){0};
}

/*========================================================================*/

static void demo_studio_init(s_demo_studio *d){
    static const char *const types[] = {"All types", ".png", ".csv", ".c"};
    static const s_w95_menu menu[] = {{.label = "Add to review", .command = 1}, {.label = "Clear review", .command = 2}};
    *d = (s_demo_studio){
        .page = d->page, .initialized = true, .interpolation = W95_CURVE_HERMITE,
        .assets = {.extensions = types, .extension_count = 4, .menu = menu, .menu_count = 2, .selected = -1, .mode = W95_ASSET_ICONS, .revision = 1},
        .selection = {.ids = d->ids, .capacity = 16},
        .timeline = {.visible = {0, 12}, .range = {1, 10}, .playhead = 1, .units = "seconds", .loop = true, .hierarchy = true, .snap = .25, .selection = &d->selection},
        .knots = {
            {.point = {0, .1}, .outgoing = .2, .lock_x = true},
            {.point = {2, .65}, .incoming = .25, .outgoing = .15},
            {.point = {5, .25}, .incoming = -.2, .outgoing = .1},
            {.point = {7, .8}, .incoming = .2, .outgoing = -.1},
            {.point = {10, .45}, .incoming = -.1, .lock_x = true}
        },
        .curve = {.knots = d->knots, .count = 5, .selected = 1, .x_limits = {0, 10}, .y_limits = {0, 1}},
        .items = {
            {.id = 1, .start = 1, .end = 3.5, .kind = W95_TIMELINE_CLIP, .label = "Warm up"},
            {.id = 2, .start = 4, .end = 7, .kind = W95_TIMELINE_CLIP, .label = "Record"},
            {.id = 3, .start = 7.5, .end = 10, .kind = W95_TIMELINE_CLIP, .label = "Cool down"},
            {.id = 4, .start = 1}, {.id = 5, .start = 2.5}, {.id = 6, .start = 6}, {.id = 7, .start = 8.5},
            {.id = 8, .start = 1.5, .kind = W95_TIMELINE_EVENT}, {.id = 9, .start = 6.5, .kind = W95_TIMELINE_EVENT},
            {.id = 10, .start = 2, .end = 9, .kind = W95_TIMELINE_CLIP, .label = "Reference channel", .locked = true}
        },
        .tracks = {
            {.label = "Acquisition", .items = d->items, .count = 3, .ordered = true},
            {.label = "Gain", .items = d->items + 3, .count = 4, .depth = 1},
            {.label = "Triggers", .items = d->items + 7, .count = 2, .depth = 1},
            {.label = "Locked", .items = d->items + 9, .count = 1}
        },
        .messages = {{.text = "Sensor array connected"}, {.text = "Reference acquired"}, {.text = "Review the gain curve"}, {.text = "Batch complete", .read = true}},
        .checks = {{.label = "Probe A", .check = 1}, {.label = "Probe B", .check = 1}, {.label = "Probe C"}, {.label = "Reference"}},
        .sample_rate = 800, .notice = -1, .follow = true
    };
}

/*========================================================================*/

static void demo_studio_schedule(s_w95 *ctx){
#ifdef W95_DEMO_SCHEDULER
    w95_request_frame(ctx, w95_input(ctx)->time + .016);
#else
    (void)ctx;
#endif
}

/*========================================================================*/

static void demo_studio_motion(s_w95 *ctx, s_demo_studio *d){
    static const char *const channels[] = {"Probe A", "Probe B", "Probe C"};
    w95_segments(ctx, "Channels", channels, 3, &d->channel, false);
    int h = w95_control_height(ctx);
    int gap = w95_style(ctx)->spacing;
    int width = w95_client_rect(ctx).w;
    int columns = (width + gap) / (6 * h + gap);
    int rows = columns >= 3 ? 1 : columns == 2 ? 2 : 3;
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = rows * 3 * h + (rows - 1) * gap, .policy = W95_SIZE_FIXED}});

    if(w95_panel_begin(ctx, "Readings", 0)){
        w95_responsive_grid(ctx, 6 * h, 3);
        const char *const voltages[] = {"2.403 V", "2.511 V", "2.398 V"};
        const char *const ranges[] = {"0.004 V", "0.092 V", "0.013 V"};
        w95_metric_card(ctx, "Average voltage", voltages[d->channel], "Last 60 seconds");
        w95_metric_card(ctx, "Peak to peak", ranges[d->channel], channels[d->channel]);
        w95_metric_card(ctx, "Samples", "48,000", "800 Hz");
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "View options")){
        if(w95_push_int(ctx, W95_STYLE_CHECK_MODE, W95_CHECK_SWITCH)){
            w95_checkbox(ctx, "Show details", &d->expanded);
            w95_style_pop(ctx);
        }

        w95_label(ctx, "Visible probes");
        w95_multi_combo(ctx, "Probes", d->checks, 4, &d->filter);

        if(w95_button(ctx, "Send notice")){
            d->messages[3].read = false;
            d->messages[3].until = w95_input(ctx)->time + 3;
        }

        w95_end_container(ctx);
    }

    double t = w95_transition(ctx, &d->transition, d->expanded ? 1 : 0, .3, W95_EASE_IN_OUT);

    if(d->transition.running){
        demo_studio_schedule(ctx);
    }

    if(t > 0){
        s_w95_color ink = w95_transition_color(w95_style(ctx)->disabled, w95_style(ctx)->text, t);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = (int)(3 * h * t), .policy = W95_SIZE_FIXED}});

        if(w95_panel_begin(ctx, "Pending", 0)){
            w95_label_ex(ctx, "Waiting for a second acquisition", W95_LEFT, ink, 0, false);
            w95_skeleton(ctx, .83f);
            w95_skeleton(ctx, .53f);
            w95_end_container(ctx);
        }
    }

    w95_notification_center(ctx, "Events", d->messages, 4, &d->notice);

    if(w95_toasts(ctx, &d->messages[3], 1, 1)){
        demo_studio_schedule(ctx);
    }
}

/*========================================================================*/

static bool demo_studio_validate(int step, void *user){
    s_demo_studio *d = user;

    return step != 0 || d->name[0];
}

/*========================================================================*/

static void demo_studio_step(s_w95 *ctx, int step, void *user){
    s_demo_studio *d = user;

    if(!step){
        w95_label(ctx, "Name this acquisition to continue.");
        w95_edit(ctx, "Session name", d->name, sizeof(d->name), false);
        w95_checkbox(ctx, "Choose sample rate", &d->advanced);

        if(d->validation && !d->name[0]){
            w95_label_ex(ctx, "Enter a session name.", W95_LEFT, w95_style(ctx)->error, 0, false);
        }
    }else if(step == 1){
        w95_label(ctx, "Samples per second");
        w95_stepper_int(ctx, "Rate", &d->sample_rate, 100, 10000, 100);
    }else{
        char summary[128];
        snprintf(summary, sizeof(summary), "%s    %d samples per second", d->name, d->sample_rate);
        w95_label(ctx, summary);
        w95_label(ctx, "Finish to keep these settings for the session.");
    }
}

/*========================================================================*/

static void demo_studio_wizard(s_w95 *ctx, s_demo_studio *d){
    if(d->configured){
        w95_label(ctx, "Acquisition configured.");

        if(w95_button(ctx, "Edit again")){
            d->step = 0;
            d->configured = false;
        }

        return;
    }

    const s_w95_wizard_step steps[] = {
        {.title = "Acquisition", .content = demo_studio_step, .validate = demo_studio_validate},
        {.title = "Timing", .content = demo_studio_step, .optional = true, .hidden = !d->advanced},
        {.title = "Review", .content = demo_studio_step}
    };
    e_w95_wizard_result result = w95_wizard(ctx, "Setup", steps, 3, &d->step, d);
    d->configured = result == W95_WIZARD_FINISH;

    if(result != W95_WIZARD_IDLE){
        d->validation = result == W95_WIZARD_INVALID;
    }

    if(result == W95_WIZARD_CANCEL){
        d->step = 0;
        d->name[0] = 0;
        d->sample_rate = 800;
        d->advanced = false;
    }
}

/*========================================================================*/

static void demo_studio_timeline(s_w95 *ctx, s_demo_studio *d){
    s_w95_timeline *view = &d->timeline;
    double now = w95_input(ctx)->time;

    if(d->time > 0){
        w95_timeline_advance(view, now - d->time);
    }

    d->time = now;

    if(demo_row_begin(ctx, "Playback")){
        w95_checkbox(ctx, "Loop selection", &view->loop);
        w95_checkbox(ctx, "Read only", &view->read_only);

        if(w95_button(ctx, "Rewind")){
            view->playhead = view->range.min;
        }

        if(w95_button(ctx, "Fit")){
            view->visible = (s_w95_range){0, 12};
        }

        w95_end_container(ctx);
    }

    w95_label(ctx, "Drag clips or edges. Shift-drag selects time. Ctrl+wheel zooms. Middle-drag pans.");
    w95_timeline(ctx, "Acquisition", view, d->tracks, 4);

    if(view->playing){
        demo_studio_schedule(ctx);
    }

    char status[160];
    snprintf(status, sizeof(status), "Time %.2f s     Range %.2f to %.2f s     %zu selected     Snap %.2f s", view->playhead, view->range.min, view->range.max, d->selection.count, view->snap);
    w95_status(ctx, status);
}

#if defined(W95_DEMO_SCHEDULER) && !defined(W95_NO_APPLICATION)

/*========================================================================*/

static void demo_studio_record(int index, s_w95_knot before, s_w95_knot after, void *user){
    s_demo_studio *d = user;

    if(!d->history){
        return;
    }

    if(!d->editing && w95_mouse_capture(d->ctx)){
        d->editing = w95_history_begin(d->history, "Drag control point");
    }

    d->knots[index] = before;

    if(!w95_history_set(d->history, "Edit control point", &d->knots[index], &after, sizeof(after))){
        d->knots[index] = after;
    }
}

#endif

/*========================================================================*/

static void demo_studio_curves(s_w95 *ctx, s_demo_studio *d){
    static const char *const modes[] = {"Linear", "Step", "Bezier", "Hermite", "Spline"};

#if defined(W95_DEMO_SCHEDULER) && !defined(W95_NO_APPLICATION)
    if(!d->history){
        d->history = w95_history_create(64, NULL);
        d->curve.changed = demo_studio_record;
        d->curve.user = d;
    }
#endif

    if(demo_row_begin(ctx, "Curve options")){
        w95_combo(ctx, "Interpolation", modes, 5, &d->interpolation);
        w95_checkbox(ctx, "Read only", &d->curve.read_only);
#if defined(W95_DEMO_SCHEDULER) && !defined(W95_NO_APPLICATION)
        w95_set_disabled(ctx, d->curve.read_only || !d->history || !w95_history_position(d->history));

        if(w95_button(ctx, "Undo")){
            w95_history_undo(d->history);
        }

        w95_set_disabled(ctx, d->curve.read_only || !d->history || w95_history_count(d->history) == w95_history_position(d->history));

        if(w95_button(ctx, "Redo")){
            w95_history_redo(d->history);
        }

        w95_set_disabled(ctx, false);
#endif
        w95_end_container(ctx);
    }

    d->curve.interpolation = (e_w95_interpolation)d->interpolation;
    w95_label(ctx, "Drag a diamond to edit its coordinates. Square handles adjust the incoming and outgoing tangents.");

    if(w95_plot_begin(ctx, "Gain", W95_PLOT_NO_LEGEND | W95_PLOT_COORDS | W95_PLOT_NO_TITLE)){
        w95_plot_axis(ctx, false, 0, (s_w95_axis){.label = "Time (s)", .flags = W95_AXIS_MANUAL, .range = {-.25, 10.25}});
        w95_plot_axis(ctx, true, 0, (s_w95_axis){.label = "Gain", .flags = W95_AXIS_MANUAL, .range = {-.1, 1.1}});
        w95_plot_curve(ctx, (s_w95_series){.label = "Gain"}, &d->curve);
        w95_plot_end(ctx);
    }

    w95_curve_fields(ctx, "Selected knot", &d->curve);
}

/*========================================================================*/

static void demo_studio_log(s_w95 *ctx, s_demo_studio *d){
    if(!d->console){
        d->console = w95_console_create(2048, 320, 32, NULL);

        if(!d->console){
            w95_label(ctx, "Unable to initialize the console.");

            return;
        }

        for(int i = 0; i < 200; ++i){
            char text[96];
            snprintf(text, sizeof(text), "Acquired packet %04d   \x1b[32mOK\x1b[0m", i);
            w95_console_append(d->console, i * .025, W95_LOG_INFO, text);
        }

        w95_console_append(d->console, 5, W95_LOG_WARNING, "Type help for available commands.");
    }

    int suggestion = -1;

    if(demo_row_begin(ctx, "Filter log")){
        w95_search_field(ctx, "Messages", d->search, sizeof(d->search), NULL, 0, &suggestion, &(s_w95_completion){.placeholder = "Filter log", .clear_button = true});
        w95_checkbox(ctx, "Follow", &d->follow);

        if(w95_button(ctx, "Append warning")){
            w95_console_append(d->console, w95_input(ctx)->time, W95_LOG_WARNING, "Probe B   \x1b[31mOut of range\x1b[0m");
        }

        w95_end_container(ctx);
    }

    w95_console_view(ctx, "Trace", d->console, (s_w95_log_filter){.levels = W95_LOG_ALL, .search = d->search, .follow = d->follow}, NULL, NULL);
    static const char *const commands[] = {"clear", "help", "sample", "status"};
    const char *cmd = w95_console_prompt(ctx, "Command", d->console, commands, 4);

    if(cmd){
        const char *reply = "Unknown command. Try help.";
        double time = w95_input(ctx)->time;

        if(!strcmp(cmd, "clear")){
            w95_console_clear(d->console);

            return;
        }
        if(!strcmp(cmd, "help")){
            reply = "clear   help   sample   status";
        }else if(!strcmp(cmd, "sample")){
            reply = "Probe A   2.403 V";
        }else if(!strcmp(cmd, "status")){
            reply = "3 channels connected";
        }

        w95_console_append(d->console, time, W95_LOG_DEBUG, cmd);
        w95_console_append(d->console, time, W95_LOG_INFO, reply);
    }

    w95_status(ctx, "Select a message and press Ctrl+C to copy. Ctrl+Up and Ctrl+Down recall commands.");
}

/*========================================================================*/

static void demo_studio_compare(s_w95 *ctx, s_demo_studio *d){
    static const char base[] = "int rate = 800;\nint probes = 3;\nint gain = 5;\n\nint sample(int v){\n    return v * gain;\n}\n\nint count = 10;\n";
    static const char left[] = "int rate = 900;\nint probes = 3;\nint gain = 5;\n\nint sample(int v){\n    return v * gain;\n}\n\nint count = 20;\n";
    static const char right[] = "int rate = 1000;\nint probes = 3;\nint gain = 8;\n\nint sample(int v){\n    return v * gain;\n}\n\nint count = 10;\n";

    if(!d->diff){
        d->diff = w95_diff_create(left, right, base, NULL);
    }
    if(!d->output){
        d->output = w95_code_create(base, NULL);
    }
    if(!d->diff || !d->output){
        w95_label(ctx, "Unable to load source documents.");

        return;
    }

    if(demo_row_begin(ctx, "Comparison")){
        w95_checkbox(ctx, "Inline", &d->inline_view);
        w95_checkbox(ctx, "Collapse unchanged", &d->collapse);
        w95_checkbox(ctx, "Read only", &d->read_only);

        if(d->merged){
            if(w95_button(ctx, "Compare")){
                d->merged = false;
            }
        }else if(!d->read_only && w95_button(ctx, "Merge")){
            d->merged = w95_diff_apply(d->diff, d->output);
            d->failed = !d->merged;
        }

        w95_end_container(ctx);
    }

    if(d->merged){
        s_w95_code_options options = {.flags = W95_CODE_DEFAULT | (d->read_only ? W95_CODE_READ_ONLY : 0)};
        w95_code_editor(ctx, "Merged source", d->output, &options);
        w95_status(ctx, "Merged document. Ctrl+Z restores the previous text.");
    }else{
        unsigned flags = (d->inline_view ? W95_DIFF_INLINE : 0) | (d->collapse ? W95_DIFF_COLLAPSE : 0) | (d->read_only ? W95_DIFF_READ_ONLY : 0);

        if(w95_diff_view(ctx, "Comparison", d->diff, flags, &d->hunk)){
            d->failed = false;
        }

        w95_status(ctx, d->failed ? "Merge failed. Resolve each pending conflict and try again." : "Choose the rate on the left or right. Gain and count are independent edits.");
    }
}

static const char *const demo_studio_names[2][6] = {
    {"Calibration", "Capture.csv", "Probe A.png", "Probe B.png", "Gain.c", "Settings.ini"},
    {"Reference.csv", "Before.png", "After.png", "Calibration.c", "Limits.csv", "Readme.txt"}
};

/*========================================================================*/

static bool demo_studio_files(void *user, int directory, s_w95_file_listing *listing){
    s_demo_studio *d = user;
    static const int folders[] = {1, -1, -1, -1, -1, -1};
    static const s_w95_breadcrumb path[] = {{.label = "Project", .directory = 0}, {.label = "Calibration", .directory = 1}};

    if(directory < 0 || directory > 1){
        return false;
    }

    int size = w95_style(d->ctx)->icon_size;
    *listing = (s_w95_file_listing){
        .names = demo_studio_names[directory], .count = 6, .location = path[directory].label, .parent = directory - 1,
        .directories = directory ? NULL : folders, .breadcrumbs = path, .breadcrumb_count = directory + 1,
        .folder_image = w95_stock_icon(d->ctx, W95_ICON_FOLDER, size, 1), .file_image = w95_stock_icon(d->ctx, W95_ICON_PAGE, size, 1)
    };

    return true;
}

/*========================================================================*/

static s_w95_icon demo_studio_thumbnail(int index, void *user){
    s_demo_studio *d = user;
    const char *name = demo_studio_names[d->assets.directory][index];
    int size = 2 * w95_control_height(d->ctx);
    e_w95_stock_icon icon = strstr(name, ".png") ? W95_ICON_PICTURE : strstr(name, ".csv") ? W95_ICON_CHART : W95_ICON_PAGE;

    if(!d->assets.directory && !index){
        icon = W95_ICON_FOLDER;
    }

    return (s_w95_icon){.image = w95_stock_icon(d->ctx, icon, size, 1)};
}

/*========================================================================*/

static void demo_studio_resources(s_w95 *ctx, s_demo_studio *d){
    d->assets.thumbnail = demo_studio_thumbnail;

    if(!w95_asset_browser(ctx, "Project", &d->assets, demo_studio_files, d)){
        return;
    }

    const char *selected = d->assets.selected >= 0 ? demo_studio_names[d->assets.directory][d->assets.selected] : NULL;

    if(d->assets.command == 2){
        d->pinned = NULL;
    }else if(d->assets.activated >= 0 || d->assets.command == 1){
        d->pinned = selected;
    }

#if defined(W95_DEMO_SCHEDULER) && !defined(W95_NO_APPLICATION)
    const s_w95_id type = UINT64_C(0x7314715);

    if(selected && w95_mouse_capture(ctx) == d->assets.source && w95_input(ctx)->pressed[W95_MOUSE_LEFT]){
        d->drag = selected;
        w95_drag_start(ctx, d->assets.source, (s_w95_payload){.type = type, .data = d->drag, .bytes = strlen(d->drag) + 1, .operations = W95_DROP_COPY});
    }

    const s_w95_payload *drag = w95_drag_payload(ctx);

    if(drag && drag->type == type){
        w95_drag_preview(ctx, d->drag);
    }
#endif

    snprintf(d->result, sizeof(d->result), "Review    %s", d->pinned ? d->pinned : "Drop an asset here or open it with Enter");
    w95_status(ctx, d->result);
#if defined(W95_DEMO_SCHEDULER) && !defined(W95_NO_APPLICATION)
    s_w95_payload out;

    if(w95_drop_target(ctx, w95_last_rect(ctx), type, W95_DROP_COPY, &out)){
        d->pinned = out.data;
    }
#endif
}

/*========================================================================*/

static void demo_studio(s_w95 *ctx){
    static const char *const pages[] = {"Cards", "Wizard", "Timeline", "Curves", "Assets", "Console", "Merge"};
    s_demo_studio *d = &demo_studio_state;

    if(!d->initialized){
        demo_studio_init(d);
    }

    d->ctx = ctx;
    w95_segments(ctx, "Studio", pages, 7, &d->page, false);

    if(d->page != 2){
        d->time = 0;
    }

    if(!w95_panel_begin(ctx, pages[d->page], w95_style(ctx)->padding)){
        return;
    }

    switch(d->page){
        case 0:
            demo_studio_motion(ctx, d);
            break;
        case 1:
            demo_studio_wizard(ctx, d);
            break;
        case 2:
            demo_studio_timeline(ctx, d);
            break;
        case 3:
            demo_studio_curves(ctx, d);
            break;
        case 4:
            demo_studio_resources(ctx, d);
            break;
        case 5:
            demo_studio_log(ctx, d);
            break;
        case 6:
            demo_studio_compare(ctx, d);
            break;
    }

#if defined(W95_DEMO_SCHEDULER) && !defined(W95_NO_APPLICATION)
    if(d->editing && !w95_mouse_capture(ctx)){
        w95_history_end(d->history, true);
        d->editing = false;
    }
#endif

    w95_end_container(ctx);
}

#endif
