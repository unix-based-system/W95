//<----- order entry in the widget gallery.

typedef struct{
    s_w95_sheet *orders;
    s_w95_sheet_view view;
    bool freeze;
    bool stripes;
    char status[96];
    s_w95_sheet_config config;
} s_demo_sheet;

/*========================================================================*/

static s_w95_sheet *demo_sheet_orders(s_w95_image image){
    static const char *const titles[] = {"Item", "Quantity", "Unit price", "Discount", "Received", "Stock"};
    static const char *const names[] = {"File folders", "Binder clips", "Index cards", "Legal pads", "Desk trays", "Archive boxes"};
    static const int quantities[] = {18, 30, 24, 12, 4, 8};
    static const double prices[] = {2.35, 3.80, 1.65, 4.50, 12.95, 6.20};
    s_w95_sheet *sheet = w95_sheet_create(1000000, 32);

    if(!sheet){
        return NULL;
    }

    bool ok = true;

    for(int col = 0; col < 6; ++col){
        ok &= w95_sheet_set(sheet, 0, col, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = titles[col]});
    }

    for(int i = 0; i < 6; ++i){
        s_w95_sheet_value line[] = {
            {.type = W95_SHEET_TEXT, .text = names[i]},
            {.type = W95_SHEET_INTEGER, .integer = quantities[i]},
            {.type = W95_SHEET_NUMBER, .number = prices[i]},
            {.type = W95_SHEET_NUMBER, .number = i % 2 ? 0.125 : 0},
            {.type = W95_SHEET_BOOLEAN, .boolean = i < 3},
            {.type = W95_SHEET_TEXT, .text = i < 3 ? "On hand" : "On order"}
        };
        ok &= w95_sheet_set_range(sheet, (s_w95_sheet_range){i + 1, 0, i + 1, 5}, line, 6);
    }

    const s_w95_sheet_style heading = {.foreground = W95_RGBA(255, 255, 255, 255), .background = W95_COLOR_INDIGO};
    const s_w95_sheet_style price = {.format = W95_SHEET_CURRENCY, .precision = 2, .align = W95_RIGHT};
    const s_w95_sheet_style discount = {.format = W95_SHEET_PERCENT, .precision = 1, .align = W95_RIGHT};
    const s_w95_sheet_style item = {.image = image, .tooltip = "Supply item"};

    static const int widths[] = {108, 57, 72, 65, 69, 84};

    for(int col = 0; col < 6; ++col){
        ok &= w95_sheet_set_axis(sheet, false, col, (s_w95_sheet_axis){.size = widths[col]});
    }

    ok &= w95_sheet_set_style(sheet, (s_w95_sheet_range){-1, 2, -1, 2}, &price);
    ok &= w95_sheet_set_style(sheet, (s_w95_sheet_range){-1, 3, -1, 3}, &discount);
    ok &= w95_sheet_set_style(sheet, (s_w95_sheet_range){1, 0, 6, 0}, &item);
    ok &= w95_sheet_set_style(sheet, (s_w95_sheet_range){0, 0, 0, 5}, &heading);
    ok &= w95_sheet_set_access(sheet, (s_w95_sheet_range){0, -1, 0, -1}, W95_SHEET_READ_ONLY);
    ok &= w95_sheet_set_access(sheet, (s_w95_sheet_range){-1, 5, -1, 5}, W95_SHEET_READ_ONLY);
    ok &= w95_sheet_set_access(sheet, (s_w95_sheet_range){6, -1, 6, -1}, W95_SHEET_DISABLED);
    ok &= w95_sheet_set_access(sheet, (s_w95_sheet_range){-1, 7, -1, 7}, W95_SHEET_DISABLED);
    ok &= w95_sheet_set_access(sheet, (s_w95_sheet_range){3, 3, 3, 3}, W95_SHEET_READ_ONLY);
    ok &= w95_sheet_set(sheet, 999999, 0, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = "End of ledger"});

    if(!ok){
        w95_sheet_destroy(sheet);
        return NULL;
    }

    return sheet;
}

/*========================================================================*/

static void demo_sheet_style(const s_w95_sheet *sheet, int row, int column, s_w95_sheet_style *style, void *user){
    (void)user;

    style->padding = 3;

    if(row > 0 && column == 1){
        s_w95_sheet_value v = w95_sheet_get(sheet, row, column);

        if(v.type == W95_SHEET_INTEGER && v.integer < 10){
            style->foreground = 0x000000ffu;
            style->background = W95_COLOR_YELLOW;
            style->tooltip = "Reorder when quantity falls below 10";
        }
    }
}

/*========================================================================*/

static bool demo_sheet_draw(s_w95 *ctx, s_w95_sheet *sheet, int row, int column, bool selected, void *user){
    s_demo_sheet *demo = user;
    (void)selected;

    if(column == 4 && row > 0 && row <= 6){
        bool checked = w95_sheet_get(sheet, row, column).boolean;

        if(w95_checkbox(ctx, "##received", &checked)){
            w95_sheet_change(sheet, row, column, (s_w95_sheet_value){.type = W95_SHEET_BOOLEAN, .boolean = checked}, &demo->config);
        }

        return true;
    }

    if(column != 5 || row < 1 || row > 6){
        return false;
    }

    s_w95_sheet_value stock = w95_sheet_get(sheet, row, column);
    bool stocked = stock.text && !strcmp(stock.text, "On hand");
    w95_status_light(ctx, stock.text, stocked ? W95_LIGHT_GREEN : W95_LIGHT_ORANGE, true);

    return true;
}

/*========================================================================*/

static bool demo_sheet_validate(s_w95_sheet *sheet, int row, int column, s_w95_sheet_value value, void *user){
    (void)sheet;
    (void)user;

    return row == 0 || column != 1 || value.type == W95_SHEET_EMPTY || (value.type == W95_SHEET_INTEGER && value.integer >= 0);
}

/*========================================================================*/

static void demo_sheet_event(s_w95_sheet *sheet, e_w95_sheet_event event, int row, int column, void *user){
    s_demo_sheet *demo = user;
    (void)sheet;

    if(event == W95_SHEET_VALIDATION_FAILED){
        snprintf(demo->status, sizeof(demo->status), "Invalid value at row %d, column %d", row + 1, column + 1);
    }else if(event == W95_SHEET_VALUE_CHANGED){
        snprintf(demo->status, sizeof(demo->status), "Changed row %d, column %d", row + 1, column + 1);
    }else if(event == W95_SHEET_SELECTION_CHANGED){
        snprintf(demo->status, sizeof(demo->status), "Row %d, column %d   |   Selected ranges: %d", row + 1, column + 1, demo->view.range_count);
    }
}

/*========================================================================*/

static void demo_widget_sheet(s_w95 *ctx, s_demo_sheet *demo, s_w95_image image){
    if(!demo->orders){
        demo->orders = demo_sheet_orders(image);

        if(!demo->orders){
            w95_status(ctx, "Unable to allocate the order sheet");
            return;
        }

        demo->freeze = true;
        demo->stripes = true;
        snprintf(demo->status, sizeof(demo->status), "1,000,000 rows   |   32 columns");
    }

    w95_label(ctx, "Supply orders");

    if(demo_row_begin(ctx, "sheet options")){
        w95_checkbox(ctx, "Freeze item and title", &demo->freeze);

        w95_checkbox(ctx, "Striped rows", &demo->stripes);
        w95_end_container(ctx);
    }
    demo->config = (s_w95_sheet_config){
        .row_height = 24, .column_width = 92, .type_to_edit = true,
        .frozen_rows = demo->freeze, .frozen_columns = demo->freeze,
        .flags = W95_SHEET_CONTEXT_MENU | (demo->stripes ? W95_SHEET_STRIPED : 0u),
        .style = demo_sheet_style, .draw = demo_sheet_draw, .validate = demo_sheet_validate, .event = demo_sheet_event, .user = demo
    };
    w95_sheet_view(ctx, "orders", demo->orders, &demo->view, &demo->config);
    w95_status(ctx, demo->status);
    w95_label(ctx, "F2 to edit. Drag to select. Ctrl+C / Ctrl+V to copy and paste.");
    w95_label(ctx, "Ctrl+End jumps to the last entry in row 1,000,000.");
}
