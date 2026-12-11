enum{
    DEMO_MARKET_COUNT = 4096
};

typedef struct{
    char market_names[DEMO_MARKET_COUNT][24];
    const char *markets[DEMO_MARKET_COUNT];
    s_w95_image icons[DEMO_MARKET_COUNT];
    char query[96];
    int item;
    int field;
    int match;
    bool highlight;
    bool complete;
    bool custom;
    bool sensitive;
    s_w95_calendar calendar;
    s_w95_date today;
    bool range;
    bool weeks;
    bool sunday;
    int volume;
    float gain;
    s_w95_shortcut shortcut;
    bool visited;
    int activations;
    bool accordion;
    s_w95_section sections[2];
    s_w95_prompt prompt;
    char text[96];
    bool prompt_open;
    bool progress_open;
    bool directory_open;
    bool modal;
    bool cancellable;
    bool indeterminate;
    double started;
    int directory;
    char status[160];
} s_demo_extended;

/*========================================================================*/

static void demo_extended_init(s_demo_extended *g){
    static const char *const pairs[] = {"BTC-EUR", "ETH-EUR", "PEPE-EUR", "BTC-USD", "ETH-USD"};
    g->item = -1;
    g->highlight = g->custom = g->range = g->weeks = g->modal = g->cancellable = true;
    g->volume = 40;
    g->gain = 0.5f;
    g->sections[0] = (s_w95_section){.label = "Audio", .expanded = true, .size = {.preferred = 95, .policy = W95_SIZE_FIXED}};
    g->sections[1] = (s_w95_section){.label = "Commands", .size = {.preferred = 96, .policy = W95_SIZE_FIXED}};
    g->prompt.integer = 42;
    g->prompt.real = 0.75f;
    snprintf(g->text, sizeof(g->text), "Untitled");
    time_t now = time(NULL);
    struct tm *today = localtime(&now);
    g->today = today ? (s_w95_date){today->tm_year + 1900, today->tm_mon + 1, today->tm_mday} : (s_w95_date){2000, 1, 1};
    g->calendar = (s_w95_calendar){.cursor = g->today, .first = g->today, .last = g->today};

    for(int i = 0; i < DEMO_MARKET_COUNT; ++i){
        if(i < 5){
            g->markets[i] = pairs[i];
        }else{
            snprintf(g->market_names[i], sizeof(g->market_names[i]), "ASSET%04d-%s", i, i % 2 ? "GBP" : "JPY");
            g->markets[i] = g->market_names[i];
        }
    }
}

/*========================================================================*/

static void demo_extended_search(s_w95 *ctx, s_demo_extended *g, s_w95_image image){
    static const char *const fields[] = {"Search field", "Autocomplete text field", "Editable bitmap combo", "Bitmap combo"};
    static const char *const matches[] = {"Substring", "Prefix", "Exact"};

    if(g->icons[0].texture != image.texture){
        for(int i = 0; i < DEMO_MARKET_COUNT; ++i){
            g->icons[i] = image;
        }
    }

    if(demo_field_begin(ctx, "Control")){
        w95_combo(ctx, "Control", fields, 4, &g->field);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Match")){
        w95_combo(ctx, "Match", matches, 3, &g->match);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "search options")){
        w95_checkbox(ctx, "Case sensitive", &g->sensitive);

        w95_checkbox(ctx, "Underline matches", &g->highlight);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "match options")){
        w95_checkbox(ctx, "Complete unique prefix", &g->complete);

        w95_checkbox(ctx, "Allow custom text", &g->custom);
        w95_end_container(ctx);
    }

    w95_separator(ctx);
    w95_label(ctx, "4,096 markets. Try BTC, EUR, or an asset number.");
    s_w95_completion options = {.mode = (e_w95_match)g->match, .case_sensitive = g->sensitive, .visible = 6, .highlight = g->highlight, .complete = g->complete,
        .placeholder = "Search markets", .no_results = "No matching markets", .clear_button = true, .revision = (uint64_t)(1 + g->match + 3 * g->sensitive)};

    switch(g->field){
        case 0:
            w95_search_field(ctx, "Search", g->query, sizeof(g->query), g->markets, DEMO_MARKET_COUNT, &g->item, &options);
            break;
        case 1:
            w95_autocomplete(ctx, "Market", g->query, sizeof(g->query), g->markets, DEMO_MARKET_COUNT, &g->item, &options);
            break;
        case 2:
            options.images = g->icons;
            w95_edit_combo_ex(ctx, "Market", g->query, sizeof(g->query), g->markets, DEMO_MARKET_COUNT, &g->item, g->custom, &options);
            break;
        case 3:
            if(w95_bitmap_combo(ctx, "Market", g->markets, g->icons, DEMO_MARKET_COUNT, &g->item) && g->item >= 0){
                snprintf(g->query, sizeof(g->query), "%s", g->markets[g->item]);
            }

            break;
    }

    char status[192];
    snprintf(status, sizeof(status), "Text: %s    Source index: %d", g->query, g->item);
    w95_status(ctx, status);
}

/*========================================================================*/

static void demo_extended_calendar(s_w95 *ctx, s_demo_extended *g){
    if(demo_row_begin(ctx, "calendar options")){
        w95_checkbox(ctx, "Date range", &g->range);

        w95_checkbox(ctx, "Week numbers", &g->weeks);

        w95_checkbox(ctx, "Sunday first", &g->sunday);
        w95_end_container(ctx);
    }

    s_w95_calendar_mark marks[] = {
        {{g->today.year, g->today.month, 7}, w95_style(ctx)->selection, false},
        {{g->today.year, g->today.month, 15}, w95_style(ctx)->shadow, true}
    };
    s_w95_calendar_options options = {.today = g->today, .range = g->range, .week_numbers = g->weeks, .first_weekday = g->sunday ? 6 : 0,
        .marks = marks, .mark_count = 2, .minimum = {g->today.year - 1, 1, 1}, .maximum = {g->today.year + 1, 12, 31}};
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 320, .maximum = 320}, .y = {.preferred = 218, .policy = W95_SIZE_FIXED}});
    w95_calendar(ctx, "Schedule", &g->calendar, &options);
    char dates[128];
    s_w95_date first = g->calendar.first, last = g->calendar.last;
    snprintf(dates, sizeof(dates), "%04d-%02d-%02d to %04d-%02d-%02d", first.year, first.month, first.day, last.year, last.month, last.day);
    w95_status(ctx, dates);
    w95_label(ctx, "This month the 7th is marked and the 15th is unavailable.");
}

/*========================================================================*/

static void demo_extended_link(void *user){
    ++((s_demo_extended *)user)->activations;
}

/*========================================================================*/

static bool demo_extended_conflict(s_w95_shortcut shortcut, void *user){
    (void)user;

    return shortcut.ctrl && !shortcut.alt && !shortcut.shift && shortcut.key == W95_KEY_C;
}

/*========================================================================*/

static void demo_extended_section(s_w95 *ctx, int section, void *user){
    s_demo_extended *g = user;

    if(!section){
        w95_layout_box(ctx, W95_LAYOUT_HBOX);
        w95_dial_int(ctx, "Volume", &g->volume, 0, 100, 5, (s_w95_dial_options){.ticks = 11, .show_value = true});

        w95_dial_float(ctx, "Gain", &g->gain, -1, 1, 0.05f, (s_w95_dial_options){.ticks = 9, .show_value = true});
    }else{
        w95_label(ctx, "Shortcut (Ctrl+C is reserved for Copy)");
        w95_shortcut_editor(ctx, "Shortcut", &g->shortcut, demo_extended_conflict, NULL);
        w95_hyperlink(ctx, "Activate command", &g->visited, demo_extended_link, g);
    }
}

/*========================================================================*/

static void demo_extended_organizers(s_w95 *ctx, s_demo_extended *g, s_w95_image image){
    g->sections[0].image = image;
    w95_checkbox(ctx, "Accordion", &g->accordion);
    w95_toolbox(ctx, "Settings", g->sections, 2, g->accordion, demo_extended_section, g);
    char caption[80];
    snprintf(caption, sizeof(caption), "Command activations: %d", g->activations);
    w95_status(ctx, caption);
    w95_activity(ctx, 10.0);
}

/*========================================================================*/

static void demo_extended_dialogs(s_w95 *ctx, s_demo_extended *g){
    static const char *const labels[] = {"Text", "Integer", "Floating point", "Item"};
    w95_checkbox(ctx, "Modal", &g->modal);

    if(demo_row_begin(ctx, "input dialogs")){
        for(int i = 0; i < 4; ++i){

            if(w95_button(ctx, labels[i])){
                g->prompt.kind = (e_w95_prompt)i;
                g->prompt_open = true;
            }
        }

        w95_end_container(ctx);
    }

    w95_separator(ctx);

    if(demo_row_begin(ctx, "progress options")){
        w95_checkbox(ctx, "Indeterminate progress", &g->indeterminate);

        w95_checkbox(ctx, "Allow cancel", &g->cancellable);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "other dialogs")){
        if(w95_button(ctx, "Start progress")){
            g->started = w95_input(ctx)->time;
            g->progress_open = true;
        }

        if(w95_button(ctx, "Select directory...")){
            g->directory_open = true;
        }

        w95_end_container(ctx);
    }

    w95_status(ctx, g->status[0] ? g->status : "Ready");
}

/*========================================================================*/

static void demo_extended_dialog_windows(s_w95 *ctx, s_demo_extended *g, s_demo_widget_files *files){
    g->prompt.items = g->markets;
    g->prompt.count = 5;
    g->prompt.text = g->text;
    g->prompt.capacity = sizeof(g->text);
    g->prompt.message = "Enter or select a value.";
    e_w95_dialog_result result = w95_input_dialog(ctx, "Input value", &g->prompt_open, g->modal, &g->prompt);

    if(result == W95_DIALOG_YES){
        switch(g->prompt.kind){
            case W95_PROMPT_TEXT:
                snprintf(g->status, sizeof(g->status), "Text: %s", g->text);
                break;
            case W95_PROMPT_INTEGER:
                snprintf(g->status, sizeof(g->status), "Integer: %d", g->prompt.integer);
                break;
            case W95_PROMPT_FLOAT:
                snprintf(g->status, sizeof(g->status), "Value: %.6g", (double)g->prompt.real);
                break;
            case W95_PROMPT_ITEM:
                snprintf(g->status, sizeof(g->status), "Selected: %s", g->markets[g->prompt.selected]);
                break;
        }
    }

    float fraction = (float)((w95_input(ctx)->time - g->started) / 8.0);
    result = w95_progress_dialog(ctx, "Processing", &g->progress_open, g->modal, "Processing market data", g->indeterminate && fraction < 1 ? -1.0f : fraction, g->cancellable);

    if(result != W95_DIALOG_NONE){
        snprintf(g->status, sizeof(g->status), "%s", result == W95_DIALOG_YES ? "Processing complete" : "Processing cancelled");
    }

    if(w95_directory_dialog(ctx, "Select directory", &g->directory_open, g->modal, &g->directory, demo_widget_file_listing, files) == W95_DIALOG_YES){
        snprintf(g->status, sizeof(g->status), "Directory: %s", g->directory ? "Notes" : "Documents");
    }
}
