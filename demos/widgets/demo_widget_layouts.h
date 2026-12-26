enum{
    DEMO_CHANNEL_COUNT = 8
};

typedef struct{
    s_w95_layout_tree *channels;
    uint64_t sliders[DEMO_CHANNEL_COUNT];
    float gain[DEMO_CHANNEL_COUNT];
    int count;
    int tab;
    int alignment;
    int waveform;
    int split;
    bool hide_last;
    bool outlines;
    s_w95_scroll scroll;
    char name[64];
    s_w95_column columns[2];
    s_w95_table_state table;
} s_demo_layouts;

/*========================================================================*/

static void demo_layout_channel_add(s_demo_layouts *state){
    if(state->count >= DEMO_CHANNEL_COUNT){
        return;
    }

    int index = state->count;
    s_w95_layout_hint hint = {.x = {.minimum = 80, .preferred = 200}, .y = {.preferred = 22, .policy = W95_SIZE_FIXED}};
    uint64_t item = w95_layout_add_widget(state->channels, (s_w95_cell){0}, hint);

    if(item){
        state->sliders[index] = item;
        state->gain[index] = 1.0f / (float)(index + 1);
        ++state->count;
    }
}

/*========================================================================*/

static bool demo_layout_channels_init(s_demo_layouts *state){
    if(state->channels){
        return true;
    }

    state->channels = w95_layout_create(W95_LAYOUT_VBOX);

    if(!state->channels){
        return false;
    }

    w95_layout_spacing(state->channels, 0, 3);
    demo_layout_channel_add(state);
    demo_layout_channel_add(state);

    return true;
}

/*========================================================================*/

static void demo_layout_channels(s_w95 *ctx, s_demo_layouts *state){
    if(!demo_layout_channels_init(state)){
        w95_label(ctx, "Unable to allocate the channel layout.");

        return;
    }

    for(int i = 0; i < state->count; ++i){
        w95_layout_set_visible(state->channels, state->sliders[i], !state->hide_last || i + 1 < state->count);
        w95_layout_align(state->channels, state->sliders[i], (e_w95_layout_align)state->alignment, W95_LAYOUT_CENTER);
    }

    s_w95_layout_hint content;

    if(!w95_layout_measure(state->channels, &content) || !w95_scroll_panel_begin(ctx, "Channel list", content.x.minimum, content.y.minimum, &state->scroll)){
        return;
    }

    w95_layout_bind(ctx, state->channels);

    for(int i = 0; i < state->count; ++i){
        if(w95_layout_select(ctx, state->channels, state->sliders[i])){
            char label[32];
            snprintf(label, sizeof(label), "Channel %d", i + 1);

            if(w95_panel_begin(ctx, label, 0)){
                w95_layout_box(ctx, W95_LAYOUT_HBOX);
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = w95_text_width(ctx, label) + 4, .policy = W95_SIZE_FIXED}});
                w95_label(ctx, label);
                w95_slider(ctx, "Gain", &state->gain[i], 0.0f, 1.0f);
                w95_end_container(ctx);
            }

            if(state->outlines){
                w95_outline(ctx, w95_layout_geometry(state->channels, state->sliders[i]), w95_style(ctx)->selection);
            }
        }
    }

    w95_scroll_panel_end(ctx);
}

/*========================================================================*/

static void demo_layout_setup(s_w95 *ctx, s_demo_layouts *state){
    static const char *const waveforms[] = {"Sine", "Triangle"};
    static const char *const alignments[] = {"Fill", "Left", "Center", "Right"};
    w95_layout_grid(ctx, 2);
    s_w95_layout_tree *grid = w95_layout_tree_current(ctx);
    w95_layout_margins(grid, 3, 3, 3, 3);
    w95_layout_track(grid, false, 0, (s_w95_dimension){.minimum = 90}, 1);
    w95_layout_track(grid, false, 1, (s_w95_dimension){.minimum = 112}, 2);
    w95_layout_track(grid, true, 0, (s_w95_dimension){.minimum = 66}, 3);
    w95_layout_track(grid, true, 1, (s_w95_dimension){.minimum = 72}, 1);

    w95_layout_next_cell(ctx, (s_w95_cell){.row_span = 2});

    if(w95_group_begin(ctx, "Signal source")){
        w95_layout_grid(ctx, 1);
        w95_label(ctx, "Name");
        w95_edit(ctx, "##source", state->name, sizeof(state->name), false);
        w95_label(ctx, "Waveform");
        w95_combo(ctx, "##waveform", waveforms, 2, &state->waveform);
        w95_layout_spacer(ctx, (s_w95_layout_hint){.y.policy = W95_SIZE_EXPANDING});
        w95_group_end(ctx);
    }

    w95_layout_next_cell(ctx, (s_w95_cell){.column = 1});

    if(w95_group_begin(ctx, "Channel gains")){
        demo_layout_channels(ctx, state);
        w95_group_end(ctx);
    }

    w95_layout_next_cell(ctx, (s_w95_cell){.row = 1, .column = 1});

    if(w95_group_begin(ctx, "Channel display")){
        w95_layout_grid(ctx, 2);
        s_w95_layout_tree *display = w95_layout_tree_current(ctx);
        s_w95_dimension row = {.preferred = w95_style(ctx)->control_h, .policy = W95_SIZE_FIXED};
        w95_layout_track(display, true, 0, row, 0);
        w95_layout_track(display, true, 1, row, 0);
        w95_label(ctx, "Alignment");
        w95_combo(ctx, "##alignment", alignments, 4, &state->alignment);
        w95_checkbox(ctx, "Hide last", &state->hide_last);
        w95_checkbox(ctx, "Show bounds", &state->outlines);
        w95_group_end(ctx);
    }

    w95_layout_next_cell(ctx, (s_w95_cell){.row = 2, .column_span = 2});

    if(demo_row_begin(ctx, "channel commands")){
        w95_layout_spacer(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_set_disabled(ctx, !state->channels || state->count == DEMO_CHANNEL_COUNT);

        if(w95_button(ctx, "Add channel")){
            demo_layout_channel_add(state);
        }

        w95_set_disabled(ctx, state->count == 0);

        if(w95_button(ctx, "Remove channel") && state->count > 0 && w95_layout_remove(state->channels, state->sliders[state->count - 1])){
            --state->count;
        }

        w95_set_disabled(ctx, false);
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_layout_reading(s_w95 *ctx, int row, int column, void *user){
    const s_demo_layouts *state = user;
    char value[48];

    if(column == 0){
        snprintf(value, sizeof(value), "Channel %d", row + 1);
    }else{
        snprintf(value, sizeof(value), "%.2f", (double)state->gain[row]);
    }

    w95_label(ctx, value);
}

/*========================================================================*/

static double demo_layout_sample(const s_demo_layouts *state, double phase){
    double sample = 0.0;

    for(int channel = 0; channel < state->count; ++channel){
        double angle = (channel + 1) * phase;
        double wave = state->waveform ? asin(sin(angle)) * (2.0 / 3.141592653589793) : sin(angle);
        sample += state->gain[channel] * wave;
    }

    return sample;
}

/*========================================================================*/

static void demo_layout_output(s_w95 *ctx, s_demo_layouts *state){
    s_w95_split_region chart;
    s_w95_split_region values;
    w95_splitter(ctx, "Signal divider", true, &state->split, 96, 80, &chart, &values);

    if(w95_split_region_begin(ctx, "Signal chart", chart, 1)){
        if(w95_plot_begin(ctx, state->name[0] ? state->name : "Signal", W95_PLOT_NO_LEGEND)){
            double samples[80];

            for(int i = 0; i < 80; ++i){
                samples[i] = demo_layout_sample(state, i * 0.08);
            }

            w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Signal"}, w95_xy(NULL, samples, 80), (s_w95_plot_options){0});
            w95_plot_end(ctx);
        }

        w95_end_container(ctx);
    }

    if(w95_split_region_begin(ctx, "Signal values", values, 1)){
        w95_table(ctx, "Channel gains", state->columns, 2, state->count, w95_style(ctx)->row_h, W95_TABLE_HEADER | W95_TABLE_STRIPED, &state->table, demo_layout_reading, state);
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_widget_layouts(s_w95 *ctx, s_demo_layouts *state){
    const s_w95_tab tabs[] = {{.label = "Signal setup"}, {.label = "Output"}};

    if(w95_tabs_begin(ctx, "Signal layout", tabs, 2, &state->tab)){
        if(state->tab == 0){
            demo_layout_setup(ctx, state);
        }else{
            demo_layout_output(ctx, state);
        }

        w95_tabs_end(ctx);
    }
}
