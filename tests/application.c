#define W95_IMPLEMENTATION
#define W95_DIAGNOSTICS
#include "../w95.h"
#include <assert.h>

typedef struct{
    int value;
    int released;
    bool fail;
    int live;
} s_model;

/*========================================================================*/

static void *model_alloc(void *user, size_t bytes){
    s_model *model = user;
    void *p = model->fail ? NULL : malloc(bytes);

    if(p){
        ++model->live;
    }

    return p;
}

/*========================================================================*/

static void model_free(void *user, void *memory){
    --((s_model *)user)->live;
    free(memory);
}

/*========================================================================*/

static void apply_change(void *user, bool redo){
    ((s_model *)user)->value += redo ? 1 : -1;
}

/*========================================================================*/

static void release_change(void *user){
    ++((s_model *)user)->released;
}

/*========================================================================*/

static void test_history(void){
    s_model m = {0};
    s_w95_allocator a = {&m, model_alloc, model_free};
    s_w95_history *h = w95_history_create(2, &a);
    assert(h && !w95_history_create(SIZE_MAX, NULL));
    assert(w95_history_begin(h, "Drag"));

    for(int i = 0; i <= 500; ++i){
        assert(w95_history_set(h, NULL, &m.value, &i, sizeof(i)));
    }

    assert(m.live == 2 && !w95_history_undo(h));
    assert(w95_history_push(h, NULL, apply_change, release_change, &m));
    assert(w95_history_end(h, true) && m.value == 501);
    assert(!strcmp(w95_history_description(h, 0), "Drag"));
    assert(w95_history_undo(h) && !m.value);
    assert(w95_history_redo(h) && m.value == 501);
    assert(w95_history_begin(h, "Cancel"));
    assert(w95_history_push(h, NULL, apply_change, release_change, &m));
    assert(w95_history_end(h, false) && m.value == 501 && m.released == 1);
    assert(w95_history_push(h, "One", apply_change, release_change, &m));
    assert(w95_history_push(h, "Two", apply_change, release_change, &m));
    assert(w95_history_count(h) == 2 && m.released == 2);
    assert(w95_history_undo(h) && w95_history_position(h) == 1);
    m.fail = true;
    assert(!w95_history_set(h, "Fail", &m.value, &(int){9}, sizeof(int)));
    assert(m.value == 502 && w95_history_redo(h));
    m.fail = false;
    assert(w95_history_undo(h));
    assert(w95_history_set(h, "Branch", &m.value, &(int){9}, sizeof(int)));
    assert(!w95_history_redo(h) && m.value == 9 && m.released == 3);
    w95_history_destroy(h);
    assert(m.live == 0 && m.released == 4);
}

/*========================================================================*/

static bool model_validate(void *user, size_t index, const u_w95_property *value){
    (void)user;

    return !index || value->integer % 2 == 0;
}

/*========================================================================*/

static void model_changed(void *user, size_t index){
    ++((s_model *)user)[index].live;
}

/*========================================================================*/

static void test_bindings(void){
    s_model models[2] = {{.value = 1}, {.value = 2}};
    s_w95_history *h = w95_history_create(4, NULL);
    s_w95_binding b = {
        .type = W95_PROP_INT, .data = &models[0].value, .stride = sizeof(s_model), .objects = 2,
        .bounded = true, .minimum = 0, .maximum = 10, .validate = model_validate, .user = models, .changed = model_changed
    };
    bool mixed;
    u_w95_property value;
    assert(w95_property_read(&b, &value, &mixed) && mixed && value.integer == 1);
    assert(!w95_property_write(&b, &(u_w95_property){.integer = 3}, h));
    assert(!w95_property_write(&b, &(u_w95_property){.integer = 12}, h));
    assert(models[0].value == 1 && !models[0].live);
    assert(w95_property_write(&b, &(u_w95_property){.integer = 4}, h));
    assert(models[0].value == 4 && models[1].value == 4 && models[1].live == 1);
    assert(w95_history_undo(h) && models[0].value == 1 && models[1].value == 2);
    assert(w95_history_redo(h) && models[0].live == 3);
    b.stride = 1;
    assert(!w95_property_write(&b, &(u_w95_property){.integer = 8}, h));
    b.stride = sizeof(s_model);
    b.read_only = true;
    assert(!w95_property_write(&b, &(u_w95_property){.integer = 8}, h));
    char text[4] = "ok";
    b = (s_w95_binding){.type = W95_PROP_TEXT, .data = text, .capacity = sizeof(text)};
    assert(!w95_property_write(&b, &(u_w95_property){.text = "long"}, h));
    double matrix[4] = {0};
    b = (s_w95_binding){.type = W95_PROP_MATRIX, .data = matrix, .count = 4};
    assert(!w95_property_write(&b, &(u_w95_property){.elements = {1, NAN}}, h));
    assert(w95_property_write(&b, &(u_w95_property){.elements = {1, 2, 3, 4}}, h));
    assert(matrix[3] == 4 && w95_history_undo(h) && !matrix[0]);
    unsigned flags[] = {5, 2};
    b = (s_w95_binding){.type = W95_PROP_FLAGS, .data = flags, .objects = 2};
    assert(w95_property_flags(&b, 1, 0, h) && flags[0] == 4 && flags[1] == 2);
    assert(w95_history_undo(h) && flags[0] == 5 && flags[1] == 2);
    assert(w95_history_redo(h) && flags[0] == 4 && flags[1] == 2);
    assert(!w95_property_flags(&b, 1, 0, h));
    assert(w95_property_flags(&b, 1, 1, NULL) && flags[0] == 5 && flags[1] == 3);
    s_w95 *ctx = w95_create(NULL);
    bool expanded = false;
    bool enabled = false;
    int width = 110;
    s_w95_binding rows[] = {
        {.label = "Settings", .type = W95_PROP_GROUP, .expanded = &expanded},
        {.label = "Enabled", .key = "stable", .depth = 1, .type = W95_PROP_BOOL, .data = &enabled, .initial = &(u_w95_property){0}}
    };

    for(int i = 0; i < 4; ++i){
        s_w95_input in = {.mx = 132, .my = 34, .down = {i == 1}, .pressed = {i == 1}, .released = {i == 2}};
        w95_begin_frame(ctx, 420, 286, &in);
        w95_inspector(ctx, "test", rows, 2, &width, "enable", h);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(enabled && !expanded && w95_history_undo(h) && !enabled);
    w95_destroy(ctx);
    w95_history_destroy(h);
}

/*========================================================================*/

static void get_counted(void *user, size_t index, u_w95_property *out){
    (void)index;
    ++*(int *)user;
    out->integer = 42;
}

/*========================================================================*/

static void test_drafts(void){
    s_w95 *ctx = w95_create(NULL);
    int reads = 0;
    int width = 110;
    s_w95_binding fields[200];
    s_w95_widget_info items[32];
    s_w95_widget_capture capture = {.items = items, .capacity = 32};

    for(size_t i = 0; i < 200; ++i){
        fields[i] = (s_w95_binding){.label = "Gauge", .type = W95_PROP_INT, .get = get_counted, .user = &reads};
    }

    w95_observe(ctx, w95_capture_widget, &capture);
    w95_begin_frame(ctx, 420, 286, NULL);
    w95_inspector(ctx, "count", fields, 200, &width, NULL, NULL);
    w95_end_frame(ctx);
    assert(!w95_error(ctx) && reads > 0 && reads <= 12);
    int observed = 0;

    for(size_t i = 0; i < capture.count; ++i){
        if(!strcmp(items[i].name, "Gauge")){
            assert(items[i].action.disabled && !strcmp(items[i].value, "42"));
            ++observed;
        }
    }

    assert(observed == reads);
    w95_observe(ctx, NULL, NULL);
    int value = 12;
    s_w95_binding b = {.label = "Rate", .type = W95_PROP_INT, .data = &value};

    for(int i = 0; i < 4; ++i){
        s_w95_input in = {.mx = 205, .my = 34, .down = {i == 1}, .pressed = {i == 1}, .released = {i == 2}};

        if(i == 3){
            value = 34;
            in.text[0] = '5';
        }

        w95_begin_frame(ctx, 420, 286, &in);
        w95_inspector(ctx, "edit", &b, 1, &width, NULL, NULL);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(value == 345);
    s_model m = {0};
    s_w95_allocator a = {&m, model_alloc, model_free};
    s_w95_history *h = w95_history_create(2, &a);
    assert(w95_history_begin(h, "Adjust"));

    for(int i = 0; i < 100; ++i){
        assert(w95_property_write(&b, &(u_w95_property){.integer = i}, h));
    }

    assert(m.live == 3 && w95_history_end(h, true));
    assert(w95_history_undo(h) && value == 345);
    assert(w95_history_redo(h) && value == 99);
    w95_history_destroy(h);
    assert(!m.live);
    w95_destroy(ctx);
}

/*========================================================================*/

static void command_run(s_w95 *ctx, int command, void *user){
    (void)ctx;
    *(int *)user = command;
}

/*========================================================================*/

static void test_commands(void){
    int command = 0;
    s_w95 *ctx = w95_create(NULL);
    s_w95_shortcut shortcut = {.assigned = true, .ctrl = true, .key = W95_KEY_P};
    s_w95_action_def entries[] = {
        {.command = 1, .name = "Undo", .execute = command_run, .user = &command, .checked = true, .shortcut = shortcut},
        {.command = 2, .name = "Export image", .execute = command_run, .user = &command},
        {.command = 3, .name = "Local", .execute = command_run, .user = &command, .shortcut = shortcut, .window = w95_window_id("Editor")}
    };
    s_w95_actions registry;
    assert(w95_actions_init(&registry, entries, 3));
    entries[1].command = 1;
    assert(!w95_actions_init(&registry, entries, 3));
    entries[1].command = 2;
    assert(w95_action_conflict(&registry, 2, 0, shortcut) == 1);
    s_w95_tool tool;
    char hint[32];
    assert(w95_action_tool(&registry, 1, &tool, hint, sizeof(hint)));
    assert(tool.action.flags == W95_MENU_CHECKED && !strcmp(hint, "Ctrl+P"));
    s_w95_input key = {.ctrl = true, .key = {[W95_KEY_P] = true}};
    s_w95_input inputs[] = {key, {.text = "xpi"}, {.key = {[W95_KEY_ENTER] = true}}};

    for(size_t i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i){
        w95_begin_frame(ctx, 600, 400, inputs + i);
        int chosen = w95_command_palette(ctx, "Actions", &registry, shortcut, false);
        assert(!w95_action_shortcuts(ctx, &registry));
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        assert(chosen == (i == 2 ? 2 : 0));
    }

    assert(command == 2 && registry.recent[0] == 2);
    entries[1].disabled = true;
    assert(!w95_action_execute(ctx, &registry, 2));

    for(int i = 0; i < 2; ++i){
        w95_begin_frame(ctx, 600, 400, i ? &key : NULL);
        assert(w95_begin_window(ctx, "Editor", (s_w95_rect){0, 0, 300, 240}, NULL, W95_WINDOW_DEFAULT));

        if(i){
            assert(w95_action_shortcuts(ctx, &registry) == 3 && command == 3);
            assert(!w95_action_shortcuts(ctx, &registry));
        }

        w95_end_window(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void test_payload(void){
    s_w95 *ctx = w95_create(NULL);
    int value = 99;
    s_w95_input frames[] = {
        {.mx = 10, .my = 10, .pressed = {true}, .down = {true}},
        {.mx = 120, .my = 10, .down = {true}},
        {.mx = 120, .my = 10, .released = {true}, .ctrl = true}
    };

    for(int cancel = 0; cancel < 2; ++cancel){
        frames[1].key[W95_KEY_ESCAPE] = cancel != 0;

        for(int i = 0; i < 3; ++i){
            w95_begin_frame(ctx, 300, 160, frames + i);
            s_w95_payload drop;
            s_w95_rect target = {100, 0, 50, 50};
            assert(!w95_drop_target(ctx, target, 8, W95_DROP_COPY, &drop));
            assert(w95_push_clip(ctx, (s_w95_rect){0, 0, 100, 100}));
            assert(!w95_drop_target(ctx, target, 7, W95_DROP_COPY, &drop));
            w95_pop_clip(ctx);
            unsigned op = w95_drop_target(ctx, target, 7, W95_DROP_COPY | W95_DROP_MOVE, &drop);
            assert(op == (!cancel && i == 2 ? W95_DROP_COPY : 0));

            if(op){
                assert(drop.bytes == sizeof(int) && *(const int *)drop.data == value);
                assert(!w95_drop_target(ctx, target, 7, W95_DROP_COPY, &drop));
            }

            s_w95_id id = w95_id(ctx, "drag");
            s_w95_action a = w95_interact(ctx, id, (s_w95_rect){0, 0, 50, 50}, true);

            if(!i){
                assert(a.pressed && w95_drag_start(ctx, id, (s_w95_payload){7, &value, sizeof(value), W95_DROP_COPY | W95_DROP_MOVE}));
            }

            w95_drag_preview(ctx, "Preview");
            w95_end_frame(ctx);
            assert(!w95_error(ctx));
        }
    }

    w95_destroy(ctx);
}

/*========================================================================*/

static void test_presets(void){
    s_w95 *ctx = w95_create(NULL);
    uint8_t bytes[1024];
    s_w95_workspace p;
    s_w95_dock_panel panels[] = {{.title = "Plot", .initial = W95_DOCK_CENTER}, {.title = "Table", .initial = W95_DOCK_LEFT}};
    s_w95_dock_layout layout;
    assert(w95_dock_init(&layout, panels, 2));
    layout.hidden[1] = true;
    layout.edge[W95_DOCK_LEFT].pixels = 213;
    layout.edge[W95_DOCK_LEFT].set = true;
    s_w95_shortcut shortcut = {.assigned = true, .key = W95_KEY_F2, .ctrl = true};
    int columns[] = {101, 202, 303};
    double range[] = {-4.25, 30};
    s_w95_binding limits = {.key = "axis.x", .data = range, .type = W95_PROP_VECTOR, .count = 2};
    assert(w95_window_set_placement(ctx, "Chart", (s_w95_window_placement){.bounds = {-30, 42, 300, 180}}));
    assert(w95_workspace_begin(&p, bytes, sizeof(bytes)));
    assert(w95_workspace_shortcut(&p, "save", &shortcut));
    assert(!w95_workspace_shortcut(&p, "save", &shortcut));
    assert(w95_workspace_window(&p, ctx, "Chart"));
    assert(w95_workspace_dock(&p, "layout", panels, 2, &layout));
    assert(w95_workspace_integers(&p, "columns", columns, 3, 0, 400));
    assert(w95_workspace_property(&p, &limits, NULL));
    assert(!w95_workspace_open(&p, bytes, p.bytes - 1));
    assert(w95_workspace_open(&p, bytes, p.bytes));
    range[0] = 0;
    assert(w95_workspace_property(&p, &limits, NULL) && range[0] == -4.25);
    shortcut.assigned = false;
    assert(w95_workspace_shortcut(&p, "save", &shortcut) && shortcut.assigned && shortcut.ctrl);
    columns[0] = 55;
    assert(!w95_workspace_integers(&p, "columns", columns, 3, 0, 250) && columns[0] == 55);
    assert(w95_workspace_integers(&p, "columns", columns, 3, 0, 400) && columns[0] == 101);
    s_w95_dock_panel reversed[] = {panels[1], panels[0]};
    assert(w95_workspace_dock(&p, "layout", reversed, 2, &layout));
    assert(layout.hidden[0] && layout.order[0] == 1 && layout.edge[W95_DOCK_LEFT].pixels == 213);
    assert(w95_workspace_window(&p, ctx, "Chart"));
    assert(!w95_workspace_window(&p, ctx, "Missing"));
    bytes[20] = 255;
    bytes[21] = 255;
    assert(!w95_workspace_open(&p, bytes, p.bytes));
    w95_destroy(ctx);
}

/*========================================================================*/

static bool service(void *user, unsigned kind, const char *title, const char *text, w95_path_fn done, void *target){
    (void)user;
    (void)title;
    assert(kind == W95_SERVICE_FILE_DIALOG);
    done(target, text);

    return true;
}

/*========================================================================*/

static void receive_path(void *user, const char *path){
    *(bool *)user = !strcmp(path, "export.csv");
}

/*========================================================================*/

static void test_host(void){
    s_w95 *ctx = w95_create(NULL);
    char out[48];
    s_w95_translation dictionary[] = {{"Reset", "Herstel"}, {"PM", "p.m."}};
    s_w95_locale nl = {dictionary, 2, W95_DATE_DMY, '/', ',', '.', true};
    assert(w95_set_locale(ctx, &nl));
    assert(!strcmp(w95_translate(ctx, "Reset"), "Herstel") && !strcmp(w95_translate(ctx, "Open"), "Open"));
    assert(w95_format_number(ctx, -11201.25, 2, out, sizeof(out)) && !strcmp(out, "-11.201,25"));
    assert(!w95_format_number(ctx, 20, 2, out, 2));
    assert(w95_format_date(ctx, (s_w95_date){2024, 2, 29}, out, sizeof(out)) && !strcmp(out, "29/02/2024"));
    assert(!w95_format_date(ctx, (s_w95_date){2023, 2, 29}, out, sizeof(out)));
    assert(w95_format_time(ctx, 43200, out, sizeof(out)) && !strcmp(out, "12:00:00 p.m."));
    assert(w95_contrast(0xffffffffu, 0x000000ffu) == 21);
    assert(w95_set_locale(ctx, NULL));
    assert(!w95_service_request(ctx, W95_SERVICE_ATTENTION, NULL, NULL, NULL, NULL));
    bool completed = false;
    w95_set_services(ctx, &(s_w95_services){.capabilities = W95_SERVICE_FILE_DIALOG, .request = service});
    assert(w95_service_request(ctx, W95_SERVICE_FILE_DIALOG, NULL, "export.csv", receive_path, &completed) && completed);
    size_t bytes = w95_memory_used(ctx);
    assert(!w95_memory_limit(ctx, bytes - 1));
    assert(w95_memory_limit(ctx, bytes));
    assert(!w95_state(ctx, 123, 80) && w95_memory_used(ctx) == bytes);
    assert(w95_memory_limit(ctx, 0) && w95_state(ctx, 123, 80));
    s_w95_recorded_frame frames[3];
    s_w95_recording r = {.frames = frames, .capacity = 3};
    assert(w95_record_frame(&r, 320, 220, &(s_w95_input){.mx = 10, .my = 10, .down = {true}, .pressed = {true}, .time = 1}));
    assert(w95_record_frame(&r, 400, 220, &(s_w95_input){.mx = 10, .my = 10, .released = {true}, .time = 2, .wheel_y = 2}));
    assert(w95_record_frame(&r, 400, 220, &(s_w95_input){.unfocused = true, .time = 3}));
    assert(!w95_record_frame(&r, 400, 220, &(s_w95_input){0}));
    w95_request_frame(ctx, 2.5);
    w95_request_frame(ctx, 4);

    while(w95_replay_frame(ctx, &r)){
        s_w95_action a = w95_interact(ctx, w95_id(ctx, "Target"), (s_w95_rect){0, 0, 100, 100}, true);
        assert(a.clicked == (r.position == 2));
        assert(w95_input(ctx)->time == (double)r.position && w95_input(ctx)->unfocused == (r.position == 3));
        w95_end_frame(ctx);
        assert(w95_draw_data(ctx).width == (r.position == 1 ? 320 : 400));

        if(r.position == 2){
            assert(w95_frame_delay(ctx, 2) == .5);
        }
    }

    assert(r.position == 3 && w95_frame_delay(ctx, 3) < 0);
    w95_destroy(ctx);
}

/*========================================================================*/

static void test_observer(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_widget_info items[16];
    s_w95_style effective;
    s_w95_widget_capture capture = {.items = items, .capacity = 16, .style = &effective};
    w95_observe(ctx, w95_capture_widget, &capture);
    char secret[] = "Not visible";

    for(int i = 0; i < 2; ++i){
        capture.count = capture.duplicates = 0;
        w95_begin_frame(ctx, 600, 400, NULL);
        w95_focus_next(ctx);
        assert(w95_push_color(ctx, W95_COL_TEXT, 0x445566ffu));
        w95_button(ctx, "Execute##task");
        assert(w95_style_pop(ctx));
        assert(capture.count && !strcmp(items[0].name, "Execute"));
        capture.selected = items[0].id;
        assert(items[0].kind == W95_SKIN_BUTTON && items[0].overrides == 1 && items[0].action.focused);
        w95_password(ctx, "Password", secret, sizeof(secret));
        assert(items[1].kind == W95_SKIN_INPUT && !items[1].value[0]);
        w95_set_disabled(ctx, true);
        w95_describe_next(ctx, W95_SKIN_CANVAS, "Diagram", "3 nodes", "Signal graph");
        s_w95_id id = w95_id(ctx, "Custom widget");
        w95_interact(ctx, id, (s_w95_rect){0, 100, 50, 20}, true);
        w95_interact(ctx, id, (s_w95_rect){0, 120, 50, 20}, true);
        assert(items[2].action.disabled && !strcmp(items[2].name, "Diagram") && !strcmp(items[2].value, "3 nodes"));
        assert(items[2].duplicate && items[3].duplicate && capture.duplicates == 1);
        w95_inspection_overlay(ctx, items);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(effective.text == 0x445566ffu);
    s_w95_frame_stats stats = w95_frame_stats(ctx);
    assert(stats.peak_bytes >= stats.bytes && stats.vertices == w95_draw_data(ctx).vertex_count);
    char csv[512];
    assert(w95_frame_csv(&stats, 1, csv, sizeof(csv)) > 0 && strchr(csv, '\n'));
    s_w95_frame_history history = {0};

    for(int i = 1; i <= 200; ++i){
        assert(w95_frame_sample(&history, i, 2) == (i % 2 == 0));
    }

    s_w95_percentiles times;
    assert(w95_frame_percentiles(&history, &times));
    assert(times.average == 101 && times.p50 == 100 && times.p95 == 190 && times.p99 == 198);
    w95_destroy(ctx);
}

/*========================================================================*/

int main(void){
    test_history();

    test_bindings();
    test_drafts();

    test_commands();
    test_payload();

    test_presets();

    test_host();

    test_observer();

    return 0;
}
