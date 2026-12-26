#ifndef __EMSCRIPTEN__
#include <errno.h>
#endif

typedef struct{
    int id;
    s_w95_theme_file file;
} s_demo_style_version;

typedef struct{
    s_demo_style_version current;
    s_demo_style_version history[20];
    int used;
    int position;
    bool dragging;
    int page;
    int group;
    int group_count;
    const char *groups[W95_STYLE_COUNT + 1];
    int column;
    bool modified;
    char filter[64];
    //<----- leave room to detect truncated UTF-8 paste before trying to load a prefix.
    char transfer[32768 + 4];
#ifndef __EMSCRIPTEN__
    char path[256];
#endif
    bool overwrite;
    char message[128];
    s_w95_scroll scroll;
    bool skins;
    bool inverted;
    bool filtered;
    int source;
    int range;
    float gain;
    char title[48];
} s_demo_style;

typedef struct{
    s_w95_style *style;
    const s_w95_style *original;
    int keys[W95_STYLE_COUNT];
} s_demo_style_fields;

static const s_w95_layout_hint demo_style_fill = {.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING};

/*========================================================================*/

static void demo_style_record(s_demo_style *s, bool dragging){
    if(!s->dragging){
        if(s->position == (int)(sizeof(s->history) / sizeof(*s->history)) - 1){
            memmove(s->history, s->history + 1, sizeof(s->history) - sizeof(*s->history));
        }else{
            ++s->position;
        }
    }

    s->history[s->position] = s->current;
    s->used = s->position + 1;
    s->dragging = dragging;
}

/*========================================================================*/

static bool demo_style_modes(s_w95 *ctx, int key, const s_w95_style_property *property, int *value){
    static const char *const modes[][3] = {
        [W95_STYLE_ICON_SIDE - W95_STYLE_ICON_SIDE] = {"Before", "After"},
        [W95_STYLE_BUTTON_ALIGN - W95_STYLE_ICON_SIDE] = {"Left", "Center", "Right"},
        [W95_STYLE_TITLE_ALIGN - W95_STYLE_ICON_SIDE] = {"Left", "Center", "Right"},
        [W95_STYLE_SURFACE_MODE - W95_STYLE_ICON_SIDE] = {"Raised", "Flat", "Sunken"},
        [W95_STYLE_FOCUS_MODE - W95_STYLE_ICON_SIDE] = {"Dotted", "Solid", "Accent"},
        [W95_STYLE_CHECK_MODE - W95_STYLE_ICON_SIDE] = {"Classic", "Flat", "Switch"},
        [W95_STYLE_SCROLLBAR_MODE - W95_STYLE_ICON_SIDE] = {"Classic", "Slim"},
        [W95_STYLE_TITLE_MODE - W95_STYLE_ICON_SIDE] = {"Classic", "Center"},
        [W95_STYLE_TAB_MODE - W95_STYLE_ICON_SIDE] = {"Classic", "Underline"}
    };

    if(key >= W95_STYLE_ICON_SIDE && key <= W95_STYLE_TAB_MODE){
        return w95_combo(ctx, property->name, modes[key - W95_STYLE_ICON_SIDE], (int)property->maximum + 1, value);
    }

    return w95_stepper_int(ctx, property->name, value, (int)property->minimum, (int)property->maximum, 1);
}

/*========================================================================*/

static bool demo_style_field(s_w95 *ctx, int row, bool reset, void *user){
    s_demo_style_fields *fields = user;
    int key = fields->keys[row];
    const s_w95_style_property *p = w95_style_property(key);
    u_w95_value v;
    bool edited = false;
    w95_style_read(reset ? fields->original : fields->style, key, &v);

    switch(p->kind){
        case W95_STYLE_COLOR:
            edited = w95_color_picker(ctx, p->name, &v.color, true);
            break;
        case W95_STYLE_INT:
            edited = demo_style_modes(ctx, key, p, &v.integer);
            break;
        case W95_STYLE_BOOL:{
            bool on = v.integer != 0;
            edited = w95_checkbox(ctx, "Enabled", &on);
            v.integer = on;
            break;
        }
        case W95_STYLE_PAIR:
            w95_layout_box(ctx, W95_LAYOUT_HBOX);
            w95_layout_next_hint(ctx, demo_style_fill);
            edited = w95_stepper_int(ctx, "X", &v.pair.x, (int)p->minimum, (int)p->maximum, 1);
            w95_layout_next_hint(ctx, demo_style_fill);
            edited |= w95_stepper_int(ctx, "Y", &v.pair.y, (int)p->minimum, (int)p->maximum, 1);
            break;
        case W95_STYLE_FLOAT:
            if(w95_client_rect(ctx).w >= 150){
                w95_layout_box(ctx, W95_LAYOUT_HBOX);
                w95_layout_next_hint(ctx, demo_style_fill);
                edited = w95_slider(ctx, p->name, &v.number, p->minimum, p->maximum);
                w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 82, .policy = W95_SIZE_FIXED}, .y.policy = W95_SIZE_EXPANDING});
            }

            edited |= w95_stepper_float(ctx, "Amount", &v.number, p->minimum, p->maximum, p->maximum <= 1 ? 0.05f : 0.5f);
            break;
    }

    return (edited || reset) && w95_style_write(fields->style, key, v);
}

/*========================================================================*/

static bool demo_style_properties(s_w95 *ctx, s_demo_style *s, const s_w95_style *original){
    bool changed = false, reset = false;
    s_w95_style *style = &s->current.file.style;

    if(demo_row_begin(ctx, "Accent controls")){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 58, .policy = W95_SIZE_FIXED}});
        w95_label(ctx, "Accent");
        s_w95_color accent = style->accent;

        w95_layout_next_hint(ctx, demo_style_fill);

        if(w95_color_picker(ctx, "Linked accent", &accent, false)){
            w95_theme_accent(style, accent);
            changed = true;
        }

        w95_tooltip(ctx, "Sets the accent, selection, progress, focus and related colors together.");
        w95_checkbox(ctx, "Modified only", &s->modified);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Properties")){
        w95_layout_next_hint(ctx, demo_style_fill);
        w95_combo(ctx, "Section", s->groups, s->group_count, &s->group);
        w95_set_disabled(ctx, !s->group);
        reset = w95_button(ctx, "Reset section");
        w95_set_disabled(ctx, false);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Find properties")){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 58, .policy = W95_SIZE_FIXED}});
        w95_label(ctx, "Search");
        w95_layout_next_hint(ctx, demo_style_fill);
        w95_edit(ctx, "Filter", s->filter, sizeof(s->filter), false);

        if(w95_button(ctx, "Clear")){
            s->filter[0] = 0;
        }

        w95_end_container(ctx);
    }

    s_demo_style_fields fields = {.style = style, .original = original};
    s_w95_property rows[W95_STYLE_COUNT];
    int count = 0;

    for(int i = 0; i < W95_STYLE_COUNT; ++i){
        const s_w95_style_property *p = w95_style_property(i);

        if(s->group && strcmp(p->group, s->groups[s->group])){
            continue;
        }

        bool modified = !w95_style_equal(original, style, i);

        if(modified && reset){
            u_w95_value v;
            w95_style_read(original, i, &v);
            changed |= w95_style_write(style, i, v);
            modified = false;
        }
        if((s->modified && !modified) || (s->filter[0] && !w95_match_text(p->name, s->filter, NULL, NULL, NULL))){
            continue;
        }

        fields.keys[count] = i;
        rows[count++] = (s_w95_property){.label = p->name, .modified = modified};
    }

    if(count){
        w95_layout_next_hint(ctx, demo_style_fill);
        changed |= w95_property_inspector(ctx, s->groups[s->group], rows, count, &s->column, demo_style_field, &fields);
    }else{
        w95_label(ctx, "No matching properties.");
    }

    return changed;
}

/*========================================================================*/

static void demo_style_measure(const s_w95_skin_item *item, s_w95_pair *size, void *user){
    (void)user;

    if(item->kind == W95_SKIN_CHECKBOX){
        size->x += 24;
    }
}

/*========================================================================*/

//<----- replace just the two painters. W95 keeps capture, keyboard navigation and value changes.
static bool demo_style_skin(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    (void)user;
    const s_w95_style *style = item->style;
    s_w95_rect r = item->bounds;
    int h = r.h < 20 ? r.h - 2 : 18;
    s_w95_color accent = style->accent;
    s_w95_color ink = item->action.disabled ? style->disabled : style->text;

    if(h < 8 || r.w < h * 2){
        return false;
    }

    if(item->kind == W95_SKIN_CHECKBOX){
        s_w95_rect track = {r.x + 1, r.y + (r.h - h) / 2, h * 2, h};
        s_w95_rect thumb = {track.x + 3 + (item->selected ? h : 0), track.y + 3, h - 6, h - 6};
        w95_box(ctx, track, item->selected ? accent : style->shadow, 0, item->action.hovered ? ink : 0, 1, h / 2, W95_CORNER_ALL);
        w95_box(ctx, thumb, style->selection_text, 0, 0, 0, h, W95_CORNER_ALL);
        w95_text(ctx, track.x + track.w + 5, r.y + (r.h - w95_font_line(ctx)) / 2, item->text, ink);
    }else if(item->kind == W95_SKIN_SLIDER && !item->range){
        s_w95_rect track = {r.x + h / 2, r.y + r.h / 2 - 3, r.w - h, 6};
        int x = item->part.x + item->part.w / 2;
        w95_box(ctx, track, style->shadow, 0, 0, 0, 3, W95_CORNER_ALL);
        track.w = x - track.x;
        w95_box(ctx, track, accent, 0, 0, 0, 3, W95_CORNER_ALL);
        w95_box(ctx, (s_w95_rect){x - h / 2, r.y + (r.h - h) / 2, h, h}, item->action.held ? accent : style->field, 0, accent, 3, h, W95_CORNER_ALL);
    }else{
        return false;
    }

    if(item->action.focused){
        w95_focus_ring(ctx, r);
    }

    return true;
}

/*========================================================================*/

static void demo_style_preview(s_w95 *ctx, s_demo_style *s){
    static const char *sources[] = {"Input A", "Input B", "Differential"};
    s_w95_style *style = &s->current.file.style;
    w95_checkbox(ctx, "Custom switch and slider skins", &s->skins);
#ifndef W95_NO_APPLICATION
    char contrast[112];
    snprintf(contrast, sizeof(contrast), "Text contrast %.2f to 1     Selection %.2f to 1", w95_contrast(style->text, style->face), w95_contrast(style->selection_text, style->selection));
    w95_label(ctx, contrast);
#endif

    if(!w95_style_push(ctx, style)){
        return;
    }

    if(w95_group_begin(ctx, "Live preview")){
        if(demo_row_begin(ctx, "Session")){
            w95_layout_next_hint(ctx, demo_style_fill);
            w95_edit(ctx, "Name", s->title, sizeof(s->title), false);
            w95_layout_next_hint(ctx, demo_style_fill);
            w95_combo(ctx, "Source", sources, 3, &s->source);
            w95_end_container(ctx);
        }

        s_w95_skin skin = {.draw = demo_style_skin, .measure = demo_style_measure};
        bool check = s->skins && w95_push_skin(ctx, W95_SKIN_CHECKBOX, skin);
        bool slider = s->skins && w95_push_skin(ctx, W95_SKIN_SLIDER, skin);

        if(demo_row_begin(ctx, "Input options")){
            w95_checkbox(ctx, "Filter", &s->filtered);
            w95_radio(ctx, "1 V", &s->range, 0);
            w95_radio(ctx, "5 V", &s->range, 1);
            w95_end_container(ctx);
        }

        if(demo_row_begin(ctx, "Input gain")){
            char caption[32];
            snprintf(caption, sizeof(caption), "Gain  %.0f%%", s->gain * 100);
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 82, .policy = W95_SIZE_FIXED}});
            w95_label(ctx, caption);
            w95_layout_next_hint(ctx, demo_style_fill);
            w95_slider(ctx, "Gain", &s->gain, 0, 1);
            w95_end_container(ctx);
        }

        if(slider){
            w95_style_pop(ctx);
        }
        if(check){
            w95_style_pop(ctx);
        }

        if(demo_row_begin(ctx, "Actions")){
            bool pushed = w95_push_color(ctx, W95_COL_BUTTON, style->selection);
            bool text = w95_push_color(ctx, W95_COL_BUTTON_TEXT, style->selection_text);

            if(w95_button(ctx, s->inverted ? "Restore" : "Invert")){
                s->inverted = !s->inverted;
            }

            if(text){
                w95_style_pop(ctx);
            }
            if(pushed){
                w95_style_pop(ctx);
            }

            if(w95_image_button(ctx, "Reset", w95_stock_icon(ctx, W95_ICON_DISPLAY, style->icon_size, 1))){
                s->gain = 0.72f;
                s->inverted = false;
                s->filtered = true;
                s->range = 0;
                s->source = 0;
            }

            w95_set_disabled(ctx, true);
            w95_button(ctx, "Save");
            w95_set_disabled(ctx, false);
            w95_end_container(ctx);
        }

        w95_progress(ctx, s->gain);
        w95_layout_next_hint(ctx, demo_style_fill);

        if(w95_plot_begin(ctx, "Signal", W95_PLOT_TOOLTIPS | W95_PLOT_NO_LEGEND)){
            double signal[96], reference[96];

            for(int i = 0; i < 96; ++i){
                double t = i * 0.16 + s->source;
                reference[i] = (s->range ? 5 : 1) * sin(t);
                signal[i] = (s->inverted ? -s->gain : s->gain) * (reference[i] + (s->filtered ? 0 : 0.16 * sin(7 * t)));
            }

            w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Reference", .pattern = W95_PATTERN_DASH}, w95_xy(NULL, reference, 96), (s_w95_plot_options){0});
            w95_plot_series(ctx, W95_LINE, (s_w95_series){.label = "Sample"}, w95_xy(NULL, signal, 96), (s_w95_plot_options){0});
            w95_plot_end(ctx);
        }

        w95_group_end(ctx);
    }

    w95_style_pop(ctx);
}

/*========================================================================*/

static bool demo_style_load(s_w95 *ctx, s_demo_style *s, const char *text, size_t bytes){
    if(bytes >= 32768){
        strcpy(s->message, "Theme text exceeds the editor limit of 32767 bytes.");

        return false;
    }
    if(!w95_theme_import(ctx, text, bytes, &s->current.file, s->message, sizeof(s->message))){
        return false;
    }

    if(text != s->transfer){
        memcpy(s->transfer, text, bytes);
        s->transfer[bytes] = 0;
    }

    s->current.id = s->current.file.base;
    snprintf(s->message, sizeof(s->message), "Loaded %.63s. Register to keep a copy.", s->current.file.name);

    return true;
}

#ifndef __EMSCRIPTEN__

/*========================================================================*/

static void demo_style_save(s_demo_style *s){
    size_t bytes = strlen(s->transfer);

    if(!bytes || bytes >= 32768){
        strcpy(s->message, "Export a theme to the text field first.");

        return;
    }

    if(!s->overwrite){
        FILE *existing = fopen(s->path, "rb");

        if(existing){
            fclose(existing);
            s->overwrite = true;
            strcpy(s->message, "File exists. Choose Replace to overwrite.");

            return;
        }
        if(errno != ENOENT){
            strcpy(s->message, "Cannot check the destination.");

            return;
        }
    }

    s->overwrite = false;
    FILE *output = fopen(s->path, "wb");

    if(!output){
        strcpy(s->message, "Cannot create file.");

        return;
    }

    bool ok = fwrite(s->transfer, 1, bytes, output) == bytes;

    if(fclose(output) || !ok){
        strcpy(s->message, "Write failed. File may be incomplete.");
    }else{
        snprintf(s->message, sizeof(s->message), "Saved %zu bytes.", bytes);
    }
}

/*========================================================================*/

static bool demo_style_disk(s_w95 *ctx, s_demo_style *s){
    bool loaded = false;

    if(demo_row_begin(ctx, "Local file")){
        w95_layout_next_hint(ctx, demo_style_fill);

        if(w95_edit(ctx, "Filename", s->path, sizeof(s->path), false)){
            s->overwrite = false;
        }

        if(w95_button(ctx, "Open INI")){
            s->overwrite = false;
            FILE *input = fopen(s->path, "rb");

            if(input){
                char text[32768];
                size_t bytes = fread(text, 1, sizeof(text), input);

                if(ferror(input)){
                    strcpy(s->message, "Cannot read file.");
                }else{
                    loaded = demo_style_load(ctx, s, text, bytes);
                }

                fclose(input);
            }else{
                strcpy(s->message, "Cannot open file.");
            }
        }

        if(w95_button(ctx, s->overwrite ? "Replace" : "Save text")){
            demo_style_save(s);
        }

        w95_tooltip(ctx, "Saves the text below. Export your current values before saving.");
        w95_end_container(ctx);
    }

    return loaded;
}

#endif

/*========================================================================*/

static bool demo_style_transfer(s_w95 *ctx, s_demo_style *s){
    s_w95_theme_file *file = &s->current.file;
    bool changed = false;

    if(demo_row_begin(ctx, "Identity")){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 90, .policy = W95_SIZE_FIXED}});
        w95_label(ctx, "Name");
        w95_layout_next_hint(ctx, demo_style_fill);
        w95_edit(ctx, "Theme name", file->name, sizeof(file->name), false);

        if(w95_button(ctx, "Register")){
            int id = w95_theme_add(ctx, file->name, "From the style editor", &file->style);

            if(id >= 0){
                s->current.id = id;
                changed = true;
            }

            snprintf(s->message, sizeof(s->message), "%s", changed ? "Added to the theme list." : "Choose a valid name.");
        }

        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Base theme")){
        const char *names[W95_THEME_CUSTOM];

        for(int i = 0; i < W95_THEME_CUSTOM; ++i){
            names[i] = w95_theme_name(ctx, i);
        }

        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 90, .policy = W95_SIZE_FIXED}});
        w95_label(ctx, "Compare with");
        w95_layout_next_hint(ctx, demo_style_fill);
        w95_combo(ctx, "INI base", names, W95_THEME_CUSTOM, &file->base);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "Transfer actions")){
        static const char *const labels[] = {"Full INI", "Changes", "C code"};

        for(int i = 0; i < 3; ++i){
            w95_layout_next_hint(ctx, demo_style_fill);

            if(w95_button(ctx, labels[i])){
                s->overwrite = false;
                size_t n = w95_theme_export(ctx, file, (e_w95_theme_format)i, s->transfer, sizeof(s->transfer));

                if(!n || n >= sizeof(s->transfer)){
                    snprintf(s->message, sizeof(s->message), "Check the name and style values.");
                }else{
                    snprintf(s->message, sizeof(s->message), "%zu bytes. Ctrl+A then Ctrl+C to copy.", n);
                }
            }
        }

        w95_layout_next_hint(ctx, demo_style_fill);

        if(w95_button(ctx, "Load INI")){
            s->overwrite = false;
            changed |= demo_style_load(ctx, s, s->transfer, strlen(s->transfer));
        }

        w95_end_container(ctx);
    }

#ifndef __EMSCRIPTEN__
    changed |= demo_style_disk(ctx, s);
#endif

    w95_layout_next_hint(ctx, demo_style_fill);

    if(w95_edit(ctx, "Theme data", s->transfer, sizeof(s->transfer), true)){
        s->message[0] = 0;
        s->overwrite = false;
    }

    w95_status(ctx, s->message[0] ? s->message : "Paste INI here with Ctrl+V, then choose Load INI.");

    return changed;
}

/*========================================================================*/

static void demo_style_select(s_w95 *ctx, s_demo_style *s, int id){
    const char *name = w95_theme_name(ctx, id);

    if(!name){
        return;
    }

    s->current.id = id;
    s->current.file.base = id < W95_THEME_CUSTOM ? id : W95_THEME_CLASSIC;
    snprintf(s->current.file.name, sizeof(s->current.file.name), "%s", name);

    if(!w95_theme_defaults(id, &s->current.file.style)){
        w95_theme_get(ctx, id, &s->current.file.style);
    }
}

/*========================================================================*/

static const char **demo_style_names(s_w95 *ctx, int count, int current, int *index){
    if(!ctx || count <= 0 || !index){
        return NULL;
    }

    //<----- w95_state retains each size, so doubling bounds retained storage to less than two arrays.
    size_t capacity = 16;

    while(capacity < (size_t)count){
        if(capacity > SIZE_MAX / sizeof(const char *) / 2){
            return NULL;
        }

        capacity *= 2;
    }

    char key[64];
    snprintf(key, sizeof(key), "Theme names %zu", capacity);
    const char **names = w95_state(ctx, w95_id(ctx, key), capacity * sizeof(*names));

    if(!names){
        return NULL;
    }

    *index = 0;

    for(int i = 0; i < count; ++i){
        int id = w95_theme_id(ctx, i);
        names[i] = w95_theme_name(ctx, id);

        if(current == id){
            *index = i;
        }
    }

    return names;
}

/*========================================================================*/

static bool demo_style_toolbar(s_w95 *ctx, s_demo_style *s, float *scale, bool narrow, bool *restore){
    int count = w95_theme_count(ctx);
    int index;
    const char **names = demo_style_names(ctx, count, s->current.id, &index);
    bool changed = false;

    if(!names || !demo_row_begin(ctx, "Theme selection")){
        return false;
    }

    w95_layout_next_hint(ctx, demo_style_fill);

    if(w95_combo(ctx, "Theme", names, count, &index)){
        demo_style_select(ctx, s, w95_theme_id(ctx, index));
        changed = true;
    }

    w95_tooltip(ctx, w95_theme_description(ctx, s->current.id));

    if(w95_button(ctx, "Duplicate")){
        char name[64];
        snprintf(name, sizeof(name), "%.42s copy %d", s->current.file.name, count - W95_THEME_CUSTOM + 1);
        int id = w95_theme_add(ctx, name, "Duplicate from the style editor", &s->current.file.style);

        if(id >= 0){
            s->current.id = id;
            strcpy(s->current.file.name, name);
            changed = true;
        }
    }

    if(w95_button(ctx, "Reset all")){
        demo_style_select(ctx, s, s->current.id);
        changed = true;
    }

    if(narrow){
        w95_end_container(ctx);

        if(!demo_row_begin(ctx, "History and DPI")){
            return changed;
        }
    }

    w95_set_disabled(ctx, s->position == 0);

    if(w95_button(ctx, "Undo") && s->position > 0){
        s->current = s->history[--s->position];
        *restore = true;
    }

    w95_set_disabled(ctx, s->position + 1 >= s->used);

    if(w95_button(ctx, "Redo") && s->position + 1 < s->used){
        s->current = s->history[++s->position];
        *restore = true;
    }

    w95_set_disabled(ctx, false);
    static const char *const scales[] = {"DPI  75%", "DPI  100%", "DPI  125%", "DPI  150%", "DPI  175%", "DPI  200%"};
    int step = (int)lroundf(fminf(2, fmaxf(0.75f, *scale > 0 ? *scale : w95_pixel_scale(ctx))) * 4) - 3;
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 110, .policy = W95_SIZE_FIXED}});

    if(w95_combo(ctx, "DPI", scales, 6, &step)){
        *scale = (step + 3) * 0.25f;
    }

    w95_end_container(ctx);

    return changed;
}

/*========================================================================*/

static void demo_style(s_w95 *ctx, float *scale){
    s_demo_style *s = w95_state(ctx, w95_id(ctx, "Style editor"), sizeof(*s));

    if(!s){
        return;
    }

    int active = w95_theme_current(ctx);

    if(!s->used){
        s->gain = 0.72f;
        s->filtered = true;
        s->column = 154;
        s->group = 1;
        s->groups[0] = "All properties";
        s->group_count = 1;

        for(int i = 0; i < W95_STYLE_COUNT; ++i){
            const char *group = w95_style_property(i)->group;
            int j = 1;

            while(j < s->group_count && strcmp(s->groups[j], group)){
                ++j;
            }

            if(j == s->group_count){
                s->groups[s->group_count++] = group;
            }
        }

        strcpy(s->title, "Bench test");
#ifndef __EMSCRIPTEN__
        strcpy(s->path, "w95-theme.ini");
#endif
    }

    if(!s->used || s->current.id != active){
        demo_style_select(ctx, s, active);
        s->current.file.style = *w95_style(ctx);
        s->position = -1;
        s->dragging = false;
        demo_style_record(s, false);
    }

    //<----- keep the editor controls usable even with invisible text or extreme custom spacing.
    s_w95_style chrome;
    w95_theme_defaults(s->current.file.base, &chrome);

    if(!w95_style_push(ctx, &chrome)){
        return;
    }

    s_w95_rect area = w95_client_rect(ctx);
    bool narrow = area.w < 770;
    bool scroll = area.h < 450 || area.w < 390;
    bool changed = false, restore = false;
    w95_fill(ctx, area, chrome.face);

    if(!scroll || w95_scroll_panel_begin(ctx, "Editor workspace", 390, 450, &s->scroll)){
        changed = demo_style_toolbar(ctx, s, scale, narrow, &restore);
        w95_layout_next_hint(ctx, demo_style_fill);

        if(w95_panel_begin(ctx, "Inspector and preview", 0)){
            const s_w95_tab pages[] = {{.label = "Properties"}, {.label = "Import / export"}, {.label = "Preview"}};

            if(!narrow){
                w95_layout_grid(ctx, 2);

                if(s->page == 2){
                    s->page = 0;
                }
            }

            w95_layout_next_hint(ctx, demo_style_fill);

            if(w95_tabs_begin(ctx, "Style pages", pages, narrow ? 3 : 2, &s->page)){
                if(s->page == 0){
                    s_w95_style original;

                    if(!w95_theme_defaults(s->current.id, &original)){
                        w95_theme_get(ctx, s->current.id, &original);
                    }

                    changed |= demo_style_properties(ctx, s, &original);
                }else if(s->page == 1){
                    changed |= demo_style_transfer(ctx, s);
                }else{
                    demo_style_preview(ctx, s);
                }

                w95_tabs_end(ctx);
            }

            if(!narrow){
                w95_layout_next_hint(ctx, demo_style_fill);

                if(w95_panel_begin(ctx, "Sample controls", 0)){
                    demo_style_preview(ctx, s);
                    w95_end_container(ctx);
                }
            }

            w95_end_container(ctx);
        }

        if(scroll){
            w95_scroll_panel_end(ctx);
        }
    }

    w95_style_pop(ctx);
    bool dragging = w95_input(ctx)->down[W95_MOUSE_LEFT];

    if(changed || restore){
        if(!restore){
            demo_style_record(s, dragging);
        }

        if(active != s->current.id){
            w95_theme_apply(ctx, s->current.id);
        }

        w95_style_apply(ctx, &s->current.file.style);
    }

    s->dragging &= dragging;
}
