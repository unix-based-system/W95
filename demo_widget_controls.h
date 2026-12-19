typedef struct{
    int display_sample;
    int align;
    int max_scale;
    int icon_size;
    e_w95_light light_color;
    bool wrap;
    bool filled;
    bool lit;
    bool edit_alpha;
    bool custom_ink;
    s_w95_color ink;
    char label[128];
    char value[48];
    char image_caption[48];
    char light_caption[48];
    int button_kind;
    int check_state;
    int radio;
    unsigned presses;
    bool disabled;
    bool icon_only;
    bool tips;
    bool latched;
    bool checked;
    int layout_sample;
    int tab;
    int offset;
    int page_size;
    int group_size;
    int scroll_items;
    bool titled;
    bool horizontal;
    bool extra_tab;
    bool wide_tabs;
    bool vertical_scroll;
} s_demo_widget_controls;

/*========================================================================*/

static void demo_widget_controls_init(s_demo_widget_controls *state){
    *state = (s_demo_widget_controls){
        .ink = 0x000080ffu, .edit_alpha = true, .max_scale = 3, .wrap = true, .filled = true, .lit = true,
        .label = "Copy the selected files to the destination folder.",
        .value = "32.5 MB", .image_caption = "My Computer", .light_caption = "Ready",
        .tips = true, .check_state = 2, .page_size = 20, .scroll_items = 100,
        .titled = true, .horizontal = true, .extra_tab = true
    };
}

/*========================================================================*/

static void demo_widget_display(s_w95 *ctx, s_demo_widget_controls *state, s_w95_image image){
    static const char *const samples[] = {"Text label", "Value label", "Image label", "Status light"};
    static const char *const alignment[] = {"Left", "Center", "Right"};
    static const char *const icon_sizes[] = {"16 pixels", "24 pixels", "32 pixels"};
    const s_w95_style *style = w95_style(ctx);
    s_w95_color bg = state->filled ? style->field : 0u;

    if(!state->custom_ink){
        state->ink = style->link;
    }

    e_w95_align align = (e_w95_align)state->align;

    if(demo_field_begin(ctx, "Widget")){
        w95_combo(ctx, "##display-sample", samples, 4, &state->display_sample);
        w95_end_container(ctx);
    }

    if(w95_group_begin(ctx, "Preview")){
        switch(state->display_sample){
            case 0: {
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 225, .maximum = 225}, .y.preferred = 64});
                w95_label_ex(ctx, state->label, align, state->ink, bg, state->wrap);
                break;
            }
            case 1:
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 88, .policy = W95_SIZE_FIXED}});
                w95_value_label(ctx, state->value, align, state->ink, state->max_scale);
                break;
            case 2:
                image.width = image.height = 16 + state->icon_size * 8;
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 64, .policy = W95_SIZE_FIXED}});
                w95_image_label(ctx, image, state->image_caption, align, bg);
                break;
            case 3:
                w95_status_light(ctx, state->light_caption, state->light_color, state->lit);
                break;
        }

        w95_group_end(ctx);
    }

    char *captions[] = {state->label, state->value, state->image_caption, state->light_caption};
    const size_t capacities[] = {sizeof(state->label), sizeof(state->value), sizeof(state->image_caption), sizeof(state->light_caption)};
    static const char *const caption_ids[] = {"##label-text", "##value-text", "##image-text", "##light-text"};

    if(demo_field_begin(ctx, "Text")){
        w95_edit(ctx, caption_ids[state->display_sample], captions[state->display_sample], capacities[state->display_sample], false);
        w95_end_container(ctx);
    }

    if(state->display_sample < 3){
        if(demo_field_begin(ctx, "Alignment")){
            w95_combo(ctx, "##label-align", alignment, 3, &state->align);
            w95_end_container(ctx);
        }
    }

    if(state->display_sample < 2){
        if(demo_field_begin(ctx, "Text color")){
            state->custom_ink |= w95_color_picker(ctx, "##label-ink", &state->ink, state->edit_alpha);
            w95_end_container(ctx);
        }

        w95_checkbox(ctx, "Edit alpha channel", &state->edit_alpha);
    }

    switch(state->display_sample){
        case 0:
            if(demo_row_begin(ctx, "label options")){
                w95_checkbox(ctx, "Word wrap", &state->wrap);

                w95_checkbox(ctx, "Fill background", &state->filled);
                w95_end_container(ctx);
            }
            break;
        case 1:
            if(demo_field_begin(ctx, "Max scale (1-16)")){
                w95_input_int(ctx, "##value-scale", &state->max_scale);
                w95_end_container(ctx);
            }
            state->max_scale = demo_widget_clamp(state->max_scale, 1, 16);
            break;
        case 2:
            if(demo_field_begin(ctx, "Image size")){
                w95_combo(ctx, "##image-size", icon_sizes, 3, &state->icon_size);
                w95_end_container(ctx);
            }

            w95_checkbox(ctx, "Fill background", &state->filled);
            break;
        case 3:
            if(demo_field_begin(ctx, "Lens color")){
                demo_light_selector(ctx, &state->light_color, false);
                w95_end_container(ctx);
            }

            w95_checkbox(ctx, "Lit", &state->lit);
            break;
    }
}

/*========================================================================*/

static void demo_widget_buttons(s_w95 *ctx, s_demo_widget_controls *state, s_w95_image image){
    static const char *const kinds[] = {"Normal", "Default", "Text only"};
    static const char *const checks[] = {"Clear", "Checked", "Mixed"};
    char status[96];

    if(demo_field_begin(ctx, "Button style")){
        w95_combo(ctx, "##button-kind", kinds, 3, &state->button_kind);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "button options")){
        w95_checkbox(ctx, "Disabled", &state->disabled);

        w95_checkbox(ctx, "Icon only", &state->icon_only);

        w95_checkbox(ctx, "Show tooltips", &state->tips);
        w95_end_container(ctx);
    }

    if(w95_group_begin(ctx, "Push buttons")){
        w95_layout_box(ctx, W95_LAYOUT_HBOX);
        w95_set_disabled(ctx, state->disabled);

        if(w95_button_ex(ctx, "Press", (e_w95_button_kind)state->button_kind)){
            ++state->presses;
        }

        if(state->tips){
            w95_tooltip(ctx, "Add one to the press count");
        }

        if(w95_image_button(ctx, state->icon_only ? "##image-press" : "Image button##image-press", image)){
            ++state->presses;
        }

        if(state->tips){
            w95_tooltip(ctx, "Add one with the image button");
        }

        if(w95_button(ctx, "Reset count")){
            state->presses = 0u;
        }

        if(state->tips){
            w95_tooltip(ctx, "Set the press count to zero");
        }

        w95_set_disabled(ctx, false);
        w95_group_end(ctx);
    }

    if(w95_group_begin(ctx, "Toggle and choices")){
        w95_set_disabled(ctx, state->disabled);

        if(demo_row_begin(ctx, "toggle options")){
            w95_toggle(ctx, "Toggle", &state->latched);

            w95_checkbox(ctx, "Check box", &state->checked);

            w95_check3(ctx, "Three-state", &state->check_state);
            w95_end_container(ctx);
        }

        if(demo_row_begin(ctx, "radio choices")){
            w95_radio(ctx, "Option A", &state->radio, 0);

            w95_radio(ctx, "Option B", &state->radio, 1);
            w95_end_container(ctx);
        }

        w95_set_disabled(ctx, false);

        snprintf(status, sizeof(status), "Toggle %s   |   Check box %s   |   Three-state %s", state->latched ? "on" : "off", state->checked ? "on" : "off", checks[state->check_state]);
        w95_label(ctx, status);
        w95_group_end(ctx);
    }

    snprintf(status, sizeof(status), "Button presses: %u   |   Option %c selected", state->presses, state->radio ? 'B' : 'A');
    w95_status(ctx, status);
}

/*========================================================================*/

static void demo_widget_layout(s_w95 *ctx, s_demo_widget_controls *state){
    static const char *const samples[] = {"Group box", "Tabs", "Scrollbar"};
    if(demo_field_begin(ctx, "Widget")){
        w95_combo(ctx, "##layout-sample", samples, 3, &state->layout_sample);
        w95_end_container(ctx);
    }

    if(state->layout_sample == 0){
        static const char *const group_sizes[] = {"Fit contents", "152 pixels"};
        if(demo_field_begin(ctx, "Group height")){
            w95_combo(ctx, "##group-height", group_sizes, 2, &state->group_size);
            w95_end_container(ctx);
        }

        if(demo_row_begin(ctx, "group options")){
            w95_checkbox(ctx, "Show group title", &state->titled);

            w95_checkbox(ctx, "Horizontal flow", &state->horizontal);
            w95_end_container(ctx);
        }

        static const char *const labels[] = {"Readme.txt", "Text file", "1 KB"};
        const s_w95_style *style = w95_style(ctx);
        int rows = state->horizontal ? 1 : (int)(sizeof(labels) / sizeof(labels[0]));
        int height = (state->titled ? W95_FONT_LINE : 2) + 2 * style->padding + rows * style->control_h + (rows - 1) * style->spacing;
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = state->group_size ? 152 : height, .policy = W95_SIZE_FIXED}});

        if(w95_group_begin(ctx, state->titled ? "File properties" : "")){
            w95_layout_box(ctx, state->horizontal ? W95_LAYOUT_HBOX : W95_LAYOUT_VBOX);

            for(size_t i = 0; i < sizeof(labels) / sizeof(labels[0]); ++i){
                w95_status(ctx, labels[i]);
            }

            w95_group_end(ctx);
        }
    }else if(state->layout_sample == 1){
        if(demo_row_begin(ctx, "tab options")){
            w95_checkbox(ctx, "Fixed tab width", &state->wide_tabs);

            w95_checkbox(ctx, "Show Notes tab", &state->extra_tab);
            w95_end_container(ctx);
        }

        int width = state->wide_tabs ? 144 : 0;
        s_w95_tab tabs[] = {{"General", width, NULL}, {"Details", width, NULL}, {"Notes", width, &state->extra_tab}};

        if(w95_tabs_begin(ctx, "##layout-tabs", tabs, 3, &state->tab)){
            static const char *const text[] = {"Readme.txt\nText document", "Size: 1,024 bytes\nEncoding: UTF-8", "Close this tab with its x button."};
            w95_label(ctx, text[state->tab]);
            w95_tabs_end(ctx);
        }
    }else{
        w95_checkbox(ctx, "Vertical scrollbar", &state->vertical_scroll);

        if(demo_field_begin(ctx, "Total rows")){
            w95_input_int(ctx, "##scroll-items", &state->scroll_items);
            w95_end_container(ctx);
        }

        if(demo_field_begin(ctx, "Rows per page")){
            w95_input_int(ctx, "##scroll-page", &state->page_size);
            w95_end_container(ctx);
        }

        if(state->scroll_items < 1){
            state->scroll_items = 1;
        }

        state->page_size = demo_widget_clamp(state->page_size, 1, state->scroll_items);

        if(w95_group_begin(ctx, "Scroll range")){
            w95_scrollbar(ctx, "##sample-scroll", state->vertical_scroll, &state->offset, state->scroll_items, state->page_size);
            char range[80];
            snprintf(range, sizeof(range), "Rows %d to %d of %d", state->offset + 1, state->offset + state->page_size, state->scroll_items);
            w95_status(ctx, range);
            w95_group_end(ctx);
        }
    }
}
