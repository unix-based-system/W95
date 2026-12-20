//<----- data controls for the desktop widget gallery.
static const char *const demo_widget_programs[] = {
    "Calculator", "Calendar", "Cardfile", "Character Map", "Clock", "Notepad", "Paint", "Write"
};
static const char *const demo_widget_commands[] = {
    "calc", "calendar", "cardfile", "charmap", "clock", "notepad", "mspaint", "write"
};

enum{
    DEMO_PROGRAM_COUNT = sizeof(demo_widget_programs) / sizeof(demo_widget_programs[0])
};

typedef struct{
    char title[48];
    char notes[256];
    char password[32];
    int minimum;
    int maximum;
    int list_count;
    int list_rows;
    int selected;
    bool multiple;
    uint8_t selection[(DEMO_PROGRAM_COUNT + 7) / 8];
    float value;
    float step;
    int order[DEMO_PROGRAM_COUNT];
    int selection_mode;
    int row_height;
    int width_mode;
    char program_notes[DEMO_PROGRAM_COUNT][96];
    unsigned table_flags;
    s_w95_table_state table;
    s_w95_column columns[3];
} s_demo_widget_data;

/*========================================================================*/

static void demo_widget_data_init(s_demo_widget_data *state){
    *state = (s_demo_widget_data){
        .title = "Desktop accessories", .password = "example", .notes = "Plan the day\nCheck the calendar\nWrite a note",
        .maximum = 100, .value = 35.0f, .step = 2.5f, .list_count = DEMO_PROGRAM_COUNT, .list_rows = 4, .selected = 2,
        .selection_mode = 1, .row_height = 30, .width_mode = W95_COL_AUTO,
        .table_flags = W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_RESIZE | W95_TABLE_SORT | W95_TABLE_STRIPED,
        .table = {.selected_row = -1, .selected_column = -1, .sort_column = -1},
        .columns = {{"Program", W95_COL_AUTO, 98, 0}, {"Command", W95_COL_FIXED, 82, 0}, {"Notes", W95_COL_WEIGHT, 1, 0}},
        .program_notes = {"Standard mode\nScientific mode", "Appointments\nReminders", "Contact cards", "Copy a symbol",
                          "Local time", "Plain text", "Bitmap editor\nDrawing tools", "Formatted text"}
    };

    for(int i = 0; i < DEMO_PROGRAM_COUNT; ++i){
        state->order[i] = i;
    }
}

/*========================================================================*/

static void demo_widget_inputs(s_w95 *ctx, s_demo_widget_data *state){
    if(demo_field_begin(ctx, "Single-line text")){
        w95_edit(ctx, "##single", state->title, sizeof(state->title), false);
        w95_end_container(ctx);
    }

    w95_label(ctx, "Multiline text");
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 3 * (W95_FONT_LINE + 1) + 6, .policy = W95_SIZE_FIXED}});
    w95_edit(ctx, "##multiline", state->notes, sizeof(state->notes), true);

    if(demo_field_begin(ctx, "Password")){
        w95_password(ctx, "##masked", state->password, sizeof(state->password));
        w95_end_container(ctx);
    }

    w95_separator(ctx);

    if(demo_field_begin(ctx, "Minimum (integer)")){
        w95_input_int(ctx, "##minimum", &state->minimum);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Maximum (integer)")){
        w95_input_int(ctx, "##maximum", &state->maximum);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Value (decimal)")){
        w95_input_float(ctx, "##decimal", &state->value);
        w95_end_container(ctx);
    }

    float minimum = (float)state->minimum, maximum = (float)state->maximum;

    if(maximum <= minimum){
        w95_status(ctx, "Choose a maximum greater than the minimum.");
        return;
    }

    if(demo_field_begin(ctx, "Step size")){
        w95_stepper_float(ctx, "##step-size", &state->step, 0.25f, 100.0f, 0.25f);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Decimal stepper")){
        w95_stepper_float(ctx, "##step-value", &state->value, minimum, maximum, state->step);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Slider")){
        w95_slider(ctx, "##range", &state->value, minimum, maximum);
        w95_end_container(ctx);
    }

    float fraction = (float)(((double)state->value - minimum) / ((double)maximum - minimum));
    char percent[32];
    snprintf(percent, sizeof(percent), "Progress (%.0f%%)", 100.0 * fraction);
    if(demo_field_begin(ctx, percent)){
        w95_progress(ctx, fraction);
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_widget_lists(s_w95 *ctx, s_demo_widget_data *state){
    if(demo_field_begin(ctx, "Item count (0-8)")){
        w95_stepper_int(ctx, "##count", &state->list_count, 0, DEMO_PROGRAM_COUNT, 1);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Visible rows (1-8)")){
        w95_stepper_int(ctx, "##visible", &state->list_rows, 1, DEMO_PROGRAM_COUNT, 1);
        w95_end_container(ctx);
    }

    w95_checkbox(ctx, "Multiple selection", &state->multiple);

    if(w95_button(ctx, "Clear selection")){
        memset(state->selection, 0, sizeof(state->selection));
        state->selected = -1;
    }

    if(state->selected >= state->list_count){
        state->selected = -1;
    }

    w95_separator(ctx);
    w95_label(ctx, "List box");
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 4 + state->list_rows * w95_style(ctx)->row_h, .policy = W95_SIZE_FIXED}});

    if(state->multiple){
        w95_listbox_multi(ctx, "##multiple-programs", demo_widget_programs, state->list_count, state->selection);
        w95_label(ctx, "Ctrl-click to toggle a program. Shift-click to select a range.");
        int selected_count = 0;

        for(int i = 0; i < state->list_count; ++i){
            selected_count += (state->selection[i / 8] >> (i % 8)) & 1u;
        }

        char status[48];
        snprintf(status, sizeof(status), "%d of %d programs selected", selected_count, state->list_count);
        w95_status(ctx, status);
        return;
    }

    w95_listbox(ctx, "##program-list", demo_widget_programs, state->list_count, &state->selected);

    if(demo_field_begin(ctx, "Combo box")){
        w95_combo(ctx, "##program-combo", demo_widget_programs, state->list_count, &state->selected);
        w95_end_container(ctx);
    }

    char status[96] = "No program selected.";

    if(state->selected >= 0){
        snprintf(status, sizeof(status), "Selected index %d   |   %s", state->selected, demo_widget_programs[state->selected]);
    }

    w95_status(ctx, status);
}

/*========================================================================*/

static const char *demo_widget_cell_text(const s_demo_widget_data *state, int program, int column){
    switch(column){
        case 0: return demo_widget_programs[program];
        case 1: return demo_widget_commands[program];
        default: return state->program_notes[program];
    }
}

/*========================================================================*/

static void demo_widget_table_cell(s_w95 *ctx, int row, int column, void *user){
    s_demo_widget_data *state = user;
    int program = state->order[row];

    if(column == 2){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
        w95_edit(ctx, demo_widget_programs[program], state->program_notes[program], sizeof(state->program_notes[program]), true);
    }else{
        w95_label(ctx, demo_widget_cell_text(state, program, column));
    }
}

/*========================================================================*/

static void demo_widget_sort_table(s_demo_widget_data *state){
    int selected = state->table.selected_row < 0 ? -1 : state->order[state->table.selected_row];
    int column = state->table.sort_column;

    for(int i = 1; i < DEMO_PROGRAM_COUNT; ++i){
        int program = state->order[i], j = i;
        const char *key = demo_widget_cell_text(state, program, column);

        while(j > 0){
            int cmp = strcmp(demo_widget_cell_text(state, state->order[j - 1], column), key);

            if(state->table.descending ? cmp >= 0 : cmp <= 0){
                break;
            }

            state->order[j] = state->order[j - 1];
            --j;
        }

        state->order[j] = program;
    }

    for(int i = 0; i < DEMO_PROGRAM_COUNT; ++i){
        if(state->order[i] == selected){
            state->table.selected_row = i;
            break;
        }
    }
}

/*========================================================================*/

static void demo_widget_table(s_w95 *ctx, s_demo_widget_data *state){
    static const char *const selection_modes[] = {"None", "Row", "Cell"};
    static const char *const width_modes[] = {"Fit header", "Fixed pixels", "Weighted"};

    static const struct{
        const char *title;
        unsigned bit;
    } options[] = {
        {"Column headers", W95_TABLE_HEADER}, {"Fixed headers", W95_TABLE_FIXED_HEADER},
        {"Resize columns", W95_TABLE_RESIZE}, {"Sort by header", W95_TABLE_SORT},
        {"Horizontal lines", W95_TABLE_HLINES}, {"Vertical lines", W95_TABLE_VLINES},
        {"Row numbers", W95_TABLE_ROW_HEADER}, {"Striped rows", W95_TABLE_STRIPED}
    };

    unsigned flags = state->table_flags;

    if(state->selection_mode == 1){
        flags |= W95_TABLE_SELECT_ROW;
    }else if(state->selection_mode == 2){
        flags |= W95_TABLE_SELECT_CELL;
    }

    if(w95_table(ctx, "##accessories", state->columns, 3, DEMO_PROGRAM_COUNT, state->row_height, flags, &state->table, demo_widget_table_cell, state)){
        demo_widget_sort_table(state);
    }

    if(demo_field_begin(ctx, "Selection")){
        w95_combo(ctx, "##selection-mode", selection_modes, 3, &state->selection_mode);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Row height (20-60)")){
        w95_input_int(ctx, "##row-height", &state->row_height);
        w95_end_container(ctx);
    }
    state->row_height = demo_widget_clamp(state->row_height, 20, 60);
    w95_label(ctx, "Program column");

    if(w95_combo(ctx, "##sizing", width_modes, 3, &state->width_mode)){
        state->columns[0].mode = (e_w95_col_size)state->width_mode;
        state->columns[0].size = state->width_mode == W95_COL_WEIGHT ? 1 : state->width_mode == W95_COL_FIXED ? 120 : 0;
        state->columns[0].override_width = 0;
    }

    if(w95_button(ctx, "Reset column widths")){
        for(size_t i = 0; i < sizeof(state->columns) / sizeof(state->columns[0]); ++i){
            state->columns[i].override_width = 0;
        }
    }

    w95_separator(ctx);
    if(w95_panel_begin(ctx, "table options", 0)){
        w95_layout_grid(ctx, 2);

        for(size_t i = 0; i < sizeof(options) / sizeof(options[0]); ++i){
            demo_widget_flag(ctx, options[i].title, &state->table_flags, options[i].bit);
        }

        w95_end_container(ctx);
    }

    demo_widget_flag(ctx, "Scroll notes before table", &state->table_flags, W95_TABLE_CHILD_WHEEL);
}
