//<----- the inspector, menus and ordinary window submissions share the same visibility flags.
#define DEMO_SURFACES_TITLE "Presentation surfaces"

/*========================================================================*/

static void demo_surfaces_event(void *user, s_w95_id id, e_w95_presentation_event event){
    s_demo_surfaces *s = user;
    (void)id;

    if(event == W95_WINDOW_DETACH_FAILED || event == W95_WINDOW_EXTERNAL_LOST){
        s->warning = true;
    }
}

/*========================================================================*/

static void demo_surfaces_init(s_demo *app, bool open){
    s_demo_surfaces *s = &app->surfaces;
    s_demo_view *views = s->views;
    s_w95 *ctx = app->ctx;
    s->open = open;
    s->running = true;
    s->signal = (s_demo_layouts){.name = "Signal preview", .split = 275, .columns = {{"Channel", W95_COL_WEIGHT, 2, 0}, {"Gain", W95_COL_WEIGHT, 1, 0}}, .table.selected_row = -1};
    views[DEMO_SIGNAL] = (s_demo_view){.title = "Live waveform", .example = "2D plot", .open = &s->signal_open};
    views[DEMO_INSPECTOR] = (s_demo_view){.title = "Signal inspector", .example = "Property editor", .open = &s->inspector_open};
    views[DEMO_LAYOUT] = (s_demo_view){.title = "Signal layout", .example = "Tabs and splitters", .open = &s->layout_open};
    views[DEMO_SOURCE] = (s_demo_view){.title = "Source editor", .example = "C source", .open = &s->code_open};
#ifndef W95_NO_SCENE3
    views[DEMO_SPINDLE] = (s_demo_view){.title = "Spindle model", .example = "3D viewer", .open = &s->spindle_open};
    views[DEMO_PLOTS] = (s_demo_view){.title = GALLERY_TITLE, .example = "3D survey", .open = &app->gallery.open};
#else
    views[DEMO_PLOTS] = (s_demo_view){.title = GALLERY_TITLE, .example = "3D trajectory", .open = &app->gallery.open};
#endif
#ifndef W95_NO_RESAMPLE
    views[DEMO_ENGINEERING] = (s_demo_view){.title = ENGINEERING_TITLE, .example = "Scientific image", .open = &app->engineering.open};
#else
    views[DEMO_ENGINEERING] = (s_demo_view){.title = ENGINEERING_TITLE, .example = "Canvas", .open = &app->engineering.open};
#endif
    views[DEMO_WIDGETS] = (s_demo_view){.title = WIDGETS_TITLE, .example = "Spreadsheet", .open = &app->widgets.open};
#ifndef W95_NO_NODES
    views[DEMO_NODES] = (s_demo_view){.title = NODES_TITLE, .example = "Studio patch", .open = &app->nodes_open};
#endif
    views[DEMO_DISPLAY] = (s_demo_view){.title = DISPLAY_TITLE, .example = "Settings", .open = &app->display};
    views[DEMO_DRIVE] = (s_demo_view){.title = DRIVE_TITLE, .example = "4,096 files", .open = &app->drive};
    views[DEMO_COMPUTER] = (s_demo_view){.title = COMPUTER_TITLE, .example = "Desktop icons", .open = &app->computer};
    views[DEMO_STYLES] = (s_demo_view){.title = STYLE_TITLE, .example = "Themes", .open = &app->style_open};
#ifdef DEMO_LAB
    views[DEMO_FRAMEWORK] = (s_demo_view){.title = DEMO_LAB_TITLE, .example = "App tools", .open = &app->lab.open};
#endif
    s->table = (s_w95_table_state){DEMO_SIGNAL, 0, -1, false};
    s->columns[0] = (s_w95_column){"Window", W95_COL_WEIGHT, 1, 0};
    s->columns[1] = (s_w95_column){"Example", W95_COL_FIXED, 124, 0};
    s->columns[2] = (s_w95_column){"Surface", W95_COL_FIXED, 88, 0};
    s->columns[3] = (s_w95_column){"Logical size", W95_COL_FIXED, 98, 0};
    s->columns[4] = (s_w95_column){"Scale", W95_COL_FIXED, 56, 0};
    w95_enable_detaching(ctx, true);
    w95_detach_shortcut(ctx, (s_w95_shortcut){.key = W95_KEY_F8, .assigned = true, .ctrl = true, .shift = true});
    w95_presentation_callback(ctx, demo_surfaces_event, s);

    for(int i = 0; i < DEMO_VIEW_COUNT; ++i){
        w95_window_set_detachable(ctx, views[i].title, true);
    }
}

/*========================================================================*/

static void demo_surface_show(s_demo *app, int index, bool example){
    s_demo_view *view = &app->surfaces.views[index];

    //<----- changing an example is explicit. ordinary activation and detachment keep the current page.
    if(example){
        if(index == DEMO_PLOTS){
            app->gallery.page = GALLERY_SPATIAL;
#ifndef W95_NO_SCENE3
            app->gallery.example[GALLERY_SPATIAL] = GALLERY_SURVEY;
#endif
#ifndef W95_NO_RESAMPLE
        }else if(index == DEMO_ENGINEERING){
            app->engineering.page = DEMO_SCIENTIFIC;
#endif
        }else if(index == DEMO_WIDGETS){
            app->widgets.page = WIDGET_SHEET;
        }
    }

    *view->open = true;
    w95_window_raise(app->ctx, view->title);
}

/*========================================================================*/

static void demo_surfaces_save(s_demo *app){
    s_demo_surfaces *s = &app->surfaces;

    for(int i = 0; i < DEMO_VIEW_COUNT; ++i){
        s_demo_view *view = &s->views[i];
        view->saved_open = *view->open;
        view->saved = (s_w95_window_workspace){0};
        w95_window_save(app->ctx, view->title, &view->saved);
    }

    s->saved_dock = app->widgets.arrangement;
    s->saved_split = s->signal.split;
    s->saved = true;
    snprintf(app->status, sizeof(app->status), "Workspace saved for this session.");
}

/*========================================================================*/

static void demo_surfaces_restore(s_demo *app, bool defaults){
    s_demo_surfaces *s = &app->surfaces;

    if(defaults){
        w95_window_attach_all(app->ctx);
    }

    for(int i = 0; i < DEMO_VIEW_COUNT; ++i){
        s_demo_view *view = &s->views[i];
        *view->open = defaults ? i == DEMO_DISPLAY || i == DEMO_DRIVE || i == DEMO_COMPUTER : view->saved_open;

        if(!defaults && view->saved.id){
            w95_window_restore(app->ctx, view->title, &view->saved);
        }else if(view->initial.bounds.w){
            w95_window_set_placement(app->ctx, view->title, view->initial);
        }
    }

    s->signal.split = defaults ? 275 : s->saved_split;
    app->widgets.arrangement = defaults ? (s_demo_widget_arrangement){0} : s->saved_dock;
    snprintf(app->status, sizeof(app->status), "%s workspace restored.", defaults ? "Default" : "Saved");
}

/*========================================================================*/

static void demo_surfaces_recover(s_demo *app){
    for(int i = 0; i < DEMO_VIEW_COUNT; ++i){
        const s_demo_view *view = &app->surfaces.views[i];

        if(*view->open){
            w95_window_recover(app->ctx, view->title);
        }
    }

    if(app->surfaces.open){
        w95_window_raise(app->ctx, DEMO_SURFACES_TITLE);
    }
}

/*========================================================================*/

static void demo_surface_cell(s_w95 *ctx, int row, int column, void *user){
    const s_demo_surfaces *s = user;
    const s_demo_view *view = &s->views[row];
    const s_w95_presentation *p = w95_window_presentation(ctx, view->title);
    char text[64] = {0};

    if(column == 0){
        w95_label(ctx, row == DEMO_ENGINEERING ? "Engineering" : view->title);
    }else if(column == 1){
        w95_label(ctx, view->example);
    }else if(column == 2){
        w95_label(ctx, !*view->open ? "Closed" : !p ? "Attached" : p->minimized ? "Minimized" : p->focused ? "Focused" : "Detached");
    }else if(*view->open){
        s_w95_window_placement mdi;

        if(column == 4){
            snprintf(text, sizeof(text), "%.2fx", p ? p->scale : w95_pixel_scale(ctx));
        }else if(p){
            snprintf(text, sizeof(text), "%d x %d", p->width, p->height);
        }else if(w95_window_get_placement(ctx, view->title, &mdi)){
            snprintf(text, sizeof(text), "%d x %d", mdi.bounds.w, mdi.bounds.h);
        }

        w95_label(ctx, text);
    }
}

/*========================================================================*/

static void demo_surfaces_inspect(s_demo *app){
    s_w95 *ctx = app->ctx;
    s_demo_surfaces *s = &app->surfaces;
    unsigned flags = W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_SELECT_ROW | W95_TABLE_STRIPED | W95_TABLE_RESIZE;
    w95_label(ctx, "Select a view to open, move or inspect. Ctrl+Shift+F8 moves the active view.");
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y = {.minimum = 104, .policy = W95_SIZE_EXPANDING}});
    w95_table(ctx, "Views", s->columns, 5, DEMO_VIEW_COUNT, w95_control_height(ctx), flags, &s->table, demo_surface_cell, s);
    int index = demo_widget_clamp(s->table.selected_row, 0, DEMO_VIEW_COUNT - 1);
    s_demo_view *view = &s->views[index];
    const char *title = view->title;
    const s_w95_presentation *p = w95_window_presentation(ctx, title);
    char details[192];

    if(p){
        snprintf(details, sizeof(details), "ID %016" PRIx64 "   |   Monitor %016" PRIx64 "   |   Framebuffer %d x %d px",
                 p->id, p->placement.monitor, p->framebuffer_width, p->framebuffer_height);
    }else{
        snprintf(details, sizeof(details), "ID %016" PRIx64 "   |   %s", w95_window_id(title), *view->open ? "Main workspace" : "Open an example here or pop it out directly.");
    }

    w95_status(ctx, details);

    if(demo_row_begin(ctx, "Selected window")){
        if(w95_button(ctx, "Open example")){
            demo_surface_show(app, index, true);
        }

        w95_set_disabled(ctx, !w95_backend_supports_external_windows(ctx));

        if(w95_button(ctx, p ? "Reattach" : "Pop out")){
            if(p){
                w95_window_attach(ctx, title);
            }else{
                demo_surface_show(app, index, !view->initial.bounds.w);
                w95_window_detach(ctx, title);
            }
        }

        w95_set_disabled(ctx, !*view->open);

        if(w95_button(ctx, "Bring forward")){
            w95_window_raise(ctx, title);
        }

        if(w95_button(ctx, "Recover")){
            w95_window_recover(ctx, title);
        }

        if(w95_button(ctx, "Close view")){
            *view->open = false;
        }

        w95_set_disabled(ctx, false);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Workspace")){
        if(w95_button(ctx, "Save workspace")){
            demo_surfaces_save(app);
        }

        w95_set_disabled(ctx, !s->saved);

        if(w95_button(ctx, "Restore saved")){
            demo_surfaces_restore(app, false);
        }

        w95_set_disabled(ctx, false);

        if(w95_button(ctx, "Reattach all")){
            w95_window_attach_all(ctx);
        }

        if(w95_button(ctx, "Restore defaults")){
            demo_surfaces_restore(app, true);
        }

        w95_end_container(ctx);
    }
}

/*========================================================================*/

static bool demo_signal_property(s_w95 *ctx, int row, bool reset, void *user){
    static const char *const waves[] = {"Sine", "Triangle"};
    s_demo_surfaces *s = user;
    s_demo_layouts *model = &s->signal;

    if(row == 0){
        return w95_edit(ctx, "##name", model->name, sizeof(model->name), false);
    }
    if(row == 1){
        return w95_combo(ctx, "##waveform", waves, 2, &model->waveform);
    }
    if(row == 2){
        return w95_checkbox(ctx, "Running", &s->running);
    }

    float *gain = &model->gain[row - 3];

    if(reset){
        *gain = 1.0f / (row - 2);
    }

    return w95_slider(ctx, "##gain", gain, 0.0f, 1.0f) || reset;
}

/*========================================================================*/

static void demo_signal_inspector(s_w95 *ctx, s_demo_surfaces *s){
    s_w95_property rows[3 + DEMO_CHANNEL_COUNT] = {{.label = "Name"}, {.label = "Waveform"}, {.label = "Playback"}};
    char names[DEMO_CHANNEL_COUNT][24];

    for(int i = 0; i < s->signal.count; ++i){
        snprintf(names[i], sizeof(names[i]), "Gain %d", i + 1);
        rows[i + 3] = (s_w95_property){.label = names[i], .modified = s->signal.gain[i] != 1.0f / (i + 1)};
    }

    w95_label(ctx, "Change gains here while watching Live waveform.");
    w95_property_inspector(ctx, "Signal", rows, 3 + s->signal.count, &s->name_width, demo_signal_property, s);
}

#ifndef __EMSCRIPTEN__

/*========================================================================*/

static bool demo_signal_animating(s_demo *app){
    if(!app->surfaces.signal_open || !app->surfaces.running){
        return false;
    }

    const char *title = app->surfaces.views[DEMO_SIGNAL].title;
    const s_w95_presentation *p = w95_window_presentation(app->ctx, title);
    s_w95_window_placement mdi;

    if(p){
        return !p->minimized && !p->hidden;
    }

    return !w95_window_get_placement(app->ctx, title, &mdi) || !mdi.minimized;
}

#endif

/*========================================================================*/

static void demo_signal_plot(s_w95 *ctx, s_demo_surfaces *s){
    if(demo_row_begin(ctx, "Playback")){
        if(w95_button(ctx, s->running ? "Pause" : "Run")){
            s->running = !s->running;
        }

        if(w95_button(ctx, "Signal inspector")){
            s->inspector_open = true;
            w95_window_raise(ctx, s->views[DEMO_INSPECTOR].title);
        }

        if(w95_button(ctx, "Signal layout")){
            s->layout_open = true;
            w95_window_raise(ctx, s->views[DEMO_LAYOUT].title);
        }

        w95_end_container(ctx);
    }

    if(w95_plot_begin(ctx, "Simulated signal", W95_PLOT_CROSSHAIR | W95_PLOT_TOOLTIPS)){
        double samples[256];

        for(int i = 0; i < 256; ++i){
            samples[i] = demo_layout_sample(&s->signal, s->phase + 0.06 * i);
        }

        s_w95_series series = {.label = s->signal.name[0] ? s->signal.name : "Signal", .key = "signal", .thickness = 2.0f};
        s_w95_axis axis = {.flags = W95_AXIS_MANUAL, .range = {0, 255}, .link = s->zoom_once ? &s->plot_range : NULL};
        w95_plot_axis(ctx, false, 0, axis);
        w95_plot_series(ctx, W95_LINE, series, w95_xy(NULL, samples, 256), (s_w95_plot_options){.flags = W95_DATA_SORTED});
        w95_plot_end(ctx);
        s->plot_range = w95_plot_range(ctx, false, 0);
        s->zoom_once = false;
    }
}

/*========================================================================*/

static void demo_surfaces_frame(s_demo *app, s_w95_rect workspace){
    s_demo_surfaces *s = &app->surfaces;
    s_w95 *ctx = app->ctx;
    double now = glfwGetTime();

    //<----- advance the source once per logical frame, even when the plot is minimized.
    if(s->running && s->last_time > 0.0){
        s->phase += 1.5 * (now - s->last_time);
    }

    s->last_time = now;

    if(s->signal_open || s->inspector_open || s->layout_open){
        demo_layout_channels_init(&s->signal);
    }

    for(int i = 0; i < DEMO_PLOTS; ++i){
        s_demo_view *view = &s->views[i];
        int offset = 18 * i;
        s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.x + 14 + offset, workspace.y + 12 + offset, i == DEMO_INSPECTOR ? 392 : 640, i == DEMO_INSPECTOR ? 280 : 442});

        if(!w95_begin_window(ctx, view->title, initial, view->open, W95_WINDOW_DEFAULT)){
            continue;
        }

        switch(i){
            case DEMO_SIGNAL:
                demo_signal_plot(ctx, s);
                break;
            case DEMO_INSPECTOR:
                demo_signal_inspector(ctx, s);
                break;
            case DEMO_LAYOUT:
                demo_widget_layouts(ctx, &s->signal);
                break;
            case DEMO_SOURCE:
                if(!s->editor.code){
                    demo_widget_code_init(&s->editor);
                }

                demo_code_document(ctx, &s->editor);
                break;
#ifndef W95_NO_SCENE3
            case DEMO_SPINDLE:
                s->camera = demo_model(ctx);
                break;
#endif
        }

        w95_end_window(ctx);
    }

    if(s->code_open && s->editor.code){
        w95_code_find_dialog(ctx, "Search source##surfaces", s->editor.code, (s->editor.options.flags & W95_CODE_READ_ONLY) != 0);
    }

    for(int i = 0; i < DEMO_VIEW_COUNT; ++i){
        s_demo_view *view = &s->views[i];

        if(*view->open && !view->initial.bounds.w){
            w95_window_get_placement(ctx, view->title, &view->initial);
        }
    }

    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.x + (workspace.w - 674) / 2, workspace.y + 8, 674, 510});

    if(w95_begin_window(ctx, DEMO_SURFACES_TITLE, initial, &s->open, W95_WINDOW_DEFAULT)){
        demo_surfaces_inspect(app);
        w95_end_window(ctx);
    }
}

/*========================================================================*/

static bool demo_surfaces_smoke(s_demo_loop *loop){
    s_demo *app = loop->app;
    s_demo_surfaces *s = &app->surfaces;
    s_w95 *ctx = loop->ctx;
    int frame = loop->frames;

    if(frame == 0){
        for(int i = 0; i <= DEMO_DISPLAY; ++i){
            demo_surface_show(app, i, true);
        }
    }else if(frame == 2){
        //<----- change the current view once, then leave navigation to the plot's stored state.
        s->plot_range = (s_w95_range){64, 127};
        s->zoom_once = true;
#ifndef W95_NO_SCENE3
        if(!s->camera){
            fprintf(stderr, "Model camera did not initialize.\n");
            loop->result = EXIT_FAILURE;

            return false;
        }

        w95_view3_preset(s->camera, W95_VIEW3_TOP);
        s->camera->zoom = 1.25;
#endif
    }else if(frame == 3){
        if(!s->editor.code || !w95_code_replace(s->editor.code, "changed ") || !app->widgets.sheet.orders){
            fprintf(stderr, "Surface examples did not initialize.\n");
            loop->result = EXIT_FAILURE;

            return false;
        }

        s->signal.gain[0] = 0.375f;
        w95_sheet_select(&app->widgets.sheet.view, 4, 2, false, false);

        for(int i = 0; i <= DEMO_DISPLAY; ++i){
            w95_window_detach(ctx, s->views[i].title);
        }
    }else if(frame == 7){
        demo_surfaces_save(app);
        app->applied.theme = W95_THEME_DARK;
        w95_window_attach_all(ctx);
    }else if(frame == 10){
        demo_surfaces_restore(app, false);
    }else if(frame == 14){
        w95_window_attach_all(ctx);
    }

    if(frame == 7 || frame == 10 || frame == 14 || frame == 17){
        bool external = frame == 7 || frame == 14;

        for(int i = 0; i <= DEMO_DISPLAY; ++i){
            const char *title = s->views[i].title;

            if(w95_window_is_detached(ctx, title) != external || (external && !w95_window_draw_data(ctx, title).command_count)){
                fprintf(stderr, "Wrong presentation for %s at frame %d.\n", title, frame);
                loop->result = EXIT_FAILURE;

                return false;
            }
        }

        bool retained = s->plot_range.min == 64 && s->plot_range.max == 127 && s->signal.gain[0] == 0.375f;
        retained &= app->widgets.page == WIDGET_SHEET && w95_sheet_selected(&app->widgets.sheet.view, 4, 2);
        retained &= strncmp(w95_code_text(s->editor.code), "changed ", 8) == 0;
#ifndef W95_NO_SCENE3
        retained &= s->camera && s->camera->zoom == 1.25 && s->camera->rotation.w == 1.0;
#endif

        if(s->warning || !retained){
            fprintf(stderr, "Surface state lost at frame %d.\n", frame);
            loop->result = EXIT_FAILURE;

            return false;
        }
    }

    if(frame == 17){
        printf("Detached, reattached and restored %d views across two themes.\n", DEMO_DISPLAY + 1);

        return false;
    }

    return true;
}
