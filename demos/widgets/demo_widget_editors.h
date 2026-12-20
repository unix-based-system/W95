typedef struct{
    char app_name[64];
    char status[128];
    int selected;
    bool free_entry;
    bool bounded;
    bool local_date;
    s_w95_date date;
} s_demo_widget_editors;

/*========================================================================*/

static void demo_widget_editors_init(s_demo_widget_editors *g){
    *g = (s_demo_widget_editors){.app_name = "Calendar", .selected = 1, .free_entry = true, .date = {2024, 2, 29}};
}

/*========================================================================*/

static void demo_widget_editors(s_w95 *ctx, s_demo_widget_editors *g){
    static const char *const programs[] = {"Calculator", "Calendar", "Cardfile", "Clock", "Notepad", "Paint"};
    static const s_w95_menu actions[] = {{.label = "Open &read-only", .command = 2}, {.label = "Show &properties", .command = 3}};
    static const char *const results[] = {"", "Opened normally", "Opened read-only", "Showing properties"};
    const s_w95_date lo = {2024, 2, 10}, hi = {2024, 3, 25};
    w95_checkbox(ctx, "Allow custom program names", &g->free_entry);

    if(demo_field_begin(ctx, "Program")){
        w95_edit_combo(ctx, "##program", g->app_name, sizeof(g->app_name), programs, 6, &g->selected, g->free_entry);
        w95_end_container(ctx);
    }

    w95_tooltip(ctx, "Type a program name or press Down for suggestions.");
    w95_label(ctx, "Split button");
    int command = w95_split_button(ctx, "Open", 1, actions, 2);

    if(command){
        snprintf(g->status, sizeof(g->status), "%s: %s", results[command], g->app_name);
    }

    if(g->status[0]){
        w95_status(ctx, g->status);
    }

    w95_separator(ctx);
    w95_checkbox(ctx, "Limit dates to Feb 10 - Mar 25, 2024", &g->bounded);
    w95_checkbox(ctx, "Display day/month/year", &g->local_date);
    w95_label(ctx, "Date");
    char formatted[48];
    snprintf(formatted, sizeof(formatted), "%02d/%02d/%04d", g->date.day, g->date.month, g->date.year);
    w95_date_picker(ctx, "##calendar", &g->date, g->bounded ? &lo : NULL, g->bounded ? &hi : NULL, g->local_date ? formatted : NULL);
}
