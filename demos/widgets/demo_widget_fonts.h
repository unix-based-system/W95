#include "../demo_symbols.h"

enum{
    DEMO_FONT_BUTTONS,
    DEMO_FONT_PREVIEW,
    DEMO_FONT_INSPECTOR
};

enum{
    DEMO_FONT_LIMIT = 32
};

typedef struct{
    s_w95 *ctx;
    s_w95_image tile;
    s_w95_font symbols;
    s_w95_font selected;
    s_w95_scroll atlas_scroll;
    int scale;
    int tab;
    int sizing;
    int preset;
    int gap;
    int icon;
    int atlas;
    float size;
    bool linear;
    bool locked;
    bool together;
    bool merged;
    bool enlarged;
    unsigned clicks;
    char sample[160];
    char probe[8];
    char status[160];
#ifndef __EMSCRIPTEN__
    s_demo_image_picker picker;
    bool pending;
#endif
} s_demo_fonts;

/*========================================================================*/

static float demo_font_scale(const s_demo_fonts *state, float automatic){
    static const float scales[] = {0, 1, 1.25f, 1.5f, 1.75f, 2, 2.5f, 3};

    return state->scale ? scales[state->scale] : automatic;
}

/*========================================================================*/

//<----- defer loading the sample until this gallery page is opened.
static void demo_fonts_init(s_w95 *ctx, s_demo_fonts *state){
    if(state->symbols){
        return;
    }

    state->ctx = ctx;
    state->symbols = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), "W95 Symbols", 0, W95_FONT_BORROW);
    state->selected = state->symbols;
    state->size = 32;
    state->gap = 6;
    state->icon = W95_ICON_PLAY;
    state->locked = true;
    snprintf(state->sample, sizeof(state->sample), "AVATAR 95");
    snprintf(state->probe, sizeof(state->probe), "E000");
    snprintf(state->status, sizeof(state->status), "W95 Symbols includes capitals, digits and four icons. Load a font for more scripts.");

    if(state->symbols != W95_FONT_INVALID){
        w95_font_merge(ctx, state->symbols, W95_FONT_EMBEDDED, (s_w95_font_range){.first = 0x20, .last = 0xfffd});

        //<----- make the four demo glyphs inspectable even when the preview is scrolled out of view.
        if(w95_font_push(ctx, state->symbols, 22)){
            w95_font_preload(ctx, "\xee\x80\x80\xee\x80\x81\xee\x80\x82\xee\x80\x83");
            w95_font_pop(ctx);
        }
    }
}

/*========================================================================*/

static bool demo_font_loaded(s_demo_fonts *state, s_w95_font font){
    s_w95_font_info info;

    if(!w95_font_info(state->ctx, font, &info)){
        const char *error = w95_error(state->ctx);
        snprintf(state->status, sizeof(state->status), "Open failed. %s", error ? error : "Unable to read this font.");
        return false;
    }

    state->selected = font;
    snprintf(state->status, sizeof(state->status), "Loaded %s. %d glyphs.", info.name, info.glyphs);

    return true;
}

#ifdef __EMSCRIPTEN__

/*========================================================================*/

EMSCRIPTEN_KEEPALIVE void demo_web_font(s_demo_fonts *state, const uint8_t *bytes, size_t count, const char *name){
    (void)name;
    demo_fonts_init(state->ctx, state);

    if(bytes){
        demo_font_loaded(state, w95_font_load_memory(state->ctx, bytes, count, NULL, 0, W95_FONT_COPY));
    }else{
        snprintf(state->status, sizeof(state->status), "%s", count > W95_FONT_FILE_LIMIT ? "Font exceeds the file size limit." : "Could not read the selected file.");
    }
}

/*========================================================================*/

EM_JS(void, demo_font_choose, (s_demo_fonts *state), {
    document.getElementById('font-file').click();
})
#else

/*========================================================================*/

static void demo_font_choose(s_demo_fonts *state){
    state->picker.fonts = true;
    demo_image_picker_open(&state->picker);

    if(!state->picker.open){
        snprintf(state->status, sizeof(state->status), "%s", state->picker.error);
    }
}
#endif

/*========================================================================*/

static void demo_font_buttons(s_w95 *ctx, s_demo_fonts *state){
    static const char *const modes[] = {"Automatic", "Fixed 16 px", "Font height", "Fit", "Native", "Integer"};
    static const char *const labels[] = {"Save", "Open", "Print", "Upload", "##play", "##pattern", "Lock", "Delete"};
    static const char *const tips[] = {"Icon before text", "Icon after text", "Icon above text", "Font icon below text",
                                      "Icon only", "Wallpaper image only", "Toggle pressed state", "Disabled button"};
    const e_w95_stock_icon icons[] = {W95_ICON_SAVE, W95_ICON_OPEN_FILE, W95_ICON_PRINT, W95_ICON_EXPORT,
                                     (e_w95_stock_icon)state->icon, W95_ICON_PICTURE, state->locked ? W95_ICON_LOCK : W95_ICON_UNLOCK, W95_ICON_DELETE};

    if(demo_field_begin(ctx, "Icon size")){
        w95_combo(ctx, "##policy", modes, 6, &state->sizing);
        w95_checkbox(ctx, "Scale text too", &state->together);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Gap (pixels)")){
        w95_stepper_int(ctx, "##spacing", &state->gap, 0, 24, 1);
        w95_checkbox(ctx, "Bilinear filtering", &state->linear);
        w95_end_container(ctx);
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.minimum = 136, .policy = W95_SIZE_EXPANDING}});

    if(w95_panel_begin(ctx, "icon grid", 0)){
        w95_layout_grid(ctx, 4);

        for(int i = 0; i < 8; ++i){
            s_w95_image image = w95_stock_icon(ctx, icons[i], state->sizing == 1 || state->sizing == 5 ? 16 : 32, (int)ceilf(w95_pixel_scale(ctx)));
            s_w95_content c = w95_content(image);
            c.scale = state->sizing == 5 ? W95_ICON_AUTO : (e_w95_icon_scale)state->sizing;
            c.position = i < 4 ? (e_w95_icon_position)i : W95_ICON_BEFORE;
            c.integer_scale = state->sizing == 5;
            c.scale_together = state->together;
            c.linear = state->linear;
            c.spacing = state->gap;
            c.overflow = W95_CONTENT_ELLIPSIS;
            c.max_width = 56;

            if(c.scale == W95_ICON_FIXED){
                c.width = c.height = 16;
            }

            if(i == 3){
                c.image = (s_w95_image){0};
                c.glyph = "\xee\x80\x82";
                c.font = state->symbols;
                c.tint = w95_style(ctx)->link;
            }else if(i == 5){
                c.image = state->tile;
                c.background = w95_style(ctx)->title;
                c.tint = w95_style(ctx)->title_text;

                //<----- the wallpaper atlas has no padding between its neighboring tiles.
                if(c.linear && c.image.width > 0){
                    float inset = (c.image.u1 - c.image.u0) * 0.5f / c.image.width;
                    c.image.u0 += inset;
                    c.image.u1 -= inset;
                }
            }

            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 96, .policy = W95_SIZE_EXPANDING},
                                                          .y = {.preferred = 64, .policy = W95_SIZE_EXPANDING}});
            w95_set_disabled(ctx, i == 7);
            bool activated = i == 6 ? w95_content_toggle(ctx, labels[i], c, &state->locked) : w95_content_button(ctx, labels[i], c, W95_BUTTON_NORMAL);
            w95_set_disabled(ctx, false);
            w95_tooltip(ctx, tips[i]);

            if(activated){
                ++state->clicks;
            }
        }

        w95_end_container(ctx);
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = 130, .policy = W95_SIZE_FIXED}});

    if(w95_group_begin(ctx, "Choose an image for the icon-only button")){
        w95_layout_grid(ctx, 13);

        for(int i = 0; i < W95_ICON_COUNT; ++i){
            s_w95_content c = w95_content(w95_stock_icon(ctx, (e_w95_stock_icon)i, 24, (int)ceilf(w95_pixel_scale(ctx))));
            c.scale = W95_ICON_NATIVE;
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});

            if(w95_content_button(ctx, "##stock", c, i == state->icon ? W95_BUTTON_NORMAL : W95_BUTTON_TEXT)){
                state->icon = i;
            }
        }

        w95_group_end(ctx);
    }

    char status[128];
    snprintf(status, sizeof(status), "%u clicks. Resize the window, hover for details or press Tab and Space.", state->clicks);
    w95_status(ctx, status);
}

/*========================================================================*/

static void demo_font_selector(s_w95 *ctx, s_demo_fonts *state){
    const char *names[DEMO_FONT_LIMIT];
    int selected = 0;
    int count = 0;
    s_w95_font_info info;

    while(count < DEMO_FONT_LIMIT && w95_font_info(ctx, w95_font_at(ctx, count), &info)){
        if(w95_font_at(ctx, count) == state->selected){
            selected = count;
        }

        names[count++] = info.name;
    }

    if(demo_field_begin(ctx, "Typeface")){
        if(w95_combo(ctx, "##face", names, count, &selected)){
            state->selected = w95_font_at(ctx, selected);
        }

        w95_set_disabled(ctx, count == DEMO_FONT_LIMIT);

        if(w95_button(ctx, "Load font...")){
            demo_font_choose(state);
        }

        w95_set_disabled(ctx, state->selected == state->symbols || !state->selected || state->selected == w95_font_current(ctx));

        if(w95_button(ctx, "Unload") && w95_font_remove(ctx, state->selected)){
            state->selected = state->symbols;
            snprintf(state->status, sizeof(state->status), "Unloaded the selected font.");
        }

        w95_set_disabled(ctx, false);
        w95_end_container(ctx);
    }

    if(demo_field_begin(ctx, "Size (pixels)")){
        w95_slider(ctx, "##font size", &state->size, 8, 72);
        state->size = roundf(state->size * 2) * 0.5f;
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 82, .policy = W95_SIZE_FIXED}});
        w95_stepper_float(ctx, "##size", &state->size, 8, 72, 0.5f);
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_font_preview(s_w95 *ctx, s_demo_fonts *state){
    static const char *const names[] = {"Kerning", "Latin", "Greek", "Cyrillic", "CJK", "Math", "Icons"};
    static const char *const samples[] = {"AVATAR 95", "ÁGUA   Ångström   Café", "Αθήνα   Δ λ π", "Привет, мир", "中文   日本語   한글", "∑  √  ∞  →  ±  µ  ×  10³", "\xee\x80\x80  \xee\x80\x81  \xee\x80\x82  \xee\x80\x83  \xf0\x9f\x96\xab"};
    const s_w95_style *style = w95_style(ctx);

    if(demo_field_begin(ctx, "Sample text")){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 84, .policy = W95_SIZE_FIXED}});

        if(w95_combo(ctx, "##preset", names, 7, &state->preset)){
            snprintf(state->sample, sizeof(state->sample), "%s", samples[state->preset]);
        }

        w95_edit(ctx, "##sample", state->sample, sizeof(state->sample), false);
        w95_end_container(ctx);
    }

    if(w95_font_push(ctx, state->selected, state->size)){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.minimum = 68, .policy = W95_SIZE_EXPANDING}});
        w95_label_ex(ctx, state->sample, W95_CENTER, style->text, style->field, false);
        w95_font_pop(ctx);
    }

    if(w95_font_push(ctx, state->symbols, 22)){
        w95_label_ex(ctx, "W95 SYMBOLS   0123456789   Á   \xee\x80\x80  \xee\x80\x81  \xee\x80\x82  \xee\x80\x83", W95_CENTER, style->text, style->face, false);
        w95_font_pop(ctx);
    }

    if(w95_checkbox(ctx, "Merge W95 Symbols into the original font (U+E000 to U+E003)", &state->merged)){
        if(state->merged){
            s_w95_font_range range = {.first = 0xe000, .last = 0xe003, .scale = 1.1f, .advance = 18, .spacing = 2, .tint = style->link};
            state->merged = w95_font_merge(ctx, W95_FONT_EMBEDDED, state->symbols, range);
        }else{
            w95_font_clear_merges(ctx, W95_FONT_EMBEDDED);
        }
    }

    if(w95_font_push(ctx, W95_FONT_EMBEDDED, W95_FONT_LINE)){
        w95_label(ctx, state->merged ? "W95 with icons      \xee\x80\x80 Save      \xee\x80\x81 Open      \xee\x80\x82 Upload      \xee\x80\x83 Done" : "Original W95      Save      Open      Upload      Done");
        w95_font_pop(ctx);
    }

    if(demo_row_begin(ctx, "ui font")){
        //<----- keep the restore command readable when an icon-only face is selected.
        bool text_face = state->selected == state->symbols || (w95_font_has_glyph(ctx, state->selected, 'A') && w95_font_has_glyph(ctx, state->selected, 'a'));
        w95_set_disabled(ctx, !text_face);

        if(w95_button(ctx, "Use for desktop (15 px)")){
            w95_font_set_default(ctx, state->selected, W95_FONT_LINE);
        }

        w95_set_disabled(ctx, false);

        if(w95_button(ctx, "Restore W95")){
            w95_font_clear_merges(ctx, W95_FONT_EMBEDDED);
            state->merged = false;
            w95_font_set_default(ctx, W95_FONT_EMBEDDED, W95_FONT_LINE);
        }

        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_font_inspector(s_w95 *ctx, s_demo_fonts *state){
    s_w95_font_info info;
    char line[180];

    if(!w95_font_info(ctx, state->selected, &info) || !w95_font_push(ctx, state->selected, state->size)){
        return;
    }

    s_w95_font_metrics metrics = w95_font_metrics(ctx);
    int advance = w95_text_width(ctx, state->sample);
    w95_font_pop(ctx);
    snprintf(line, sizeof(line), "%s    %d glyphs    %zu bytes    Sample width %d px", info.family, info.glyphs, info.bytes, advance);
    w95_label(ctx, line);
    snprintf(line, sizeof(line), "Ascent %.1f    Descent %.1f    Gap %.1f    Baseline %d    Line %d", metrics.ascent, metrics.descent, metrics.line_gap, metrics.baseline, metrics.line);
    w95_label(ctx, line);

    if(demo_field_begin(ctx, "Code point U+")){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 84, .policy = W95_SIZE_FIXED}});
        w95_edit(ctx, "##probe", state->probe, sizeof(state->probe), false);
        unsigned long cp = strtoul(state->probe, NULL, 16);
        bool valid = state->probe[0] && !state->probe[strspn(state->probe, "0123456789ABCDEFabcdef")] && cp <= 0x10ffff && !(cp >= 0xd800 && cp <= 0xdfff);
        w95_label(ctx, !valid ? "Invalid code point" : w95_font_has_glyph(ctx, state->selected, (uint32_t)cp) ? "Present in this face" : "Missing from this face");
        w95_end_container(ctx);
    }

    s_w95_font_stats stats = w95_font_stats(ctx);
    snprintf(line, sizeof(line), "Cached %zu    Rasterized %zu    Hits %zu    Missing %zu    %zu KiB", stats.glyphs, stats.rasterizations, stats.hits, stats.missing, stats.bytes / 1024);
    w95_label(ctx, line);

    if(demo_field_begin(ctx, "Atlas")){
        const char *names[W95_FONT_MAX_PAGES + 2] = {"Stock icons", "Embedded W95"};
        char pages[W95_FONT_MAX_PAGES][24];

        for(int i = 0; i < stats.pages; ++i){
            snprintf(pages[i], sizeof(pages[i]), "Glyph page %d", i + 1);
            names[i + 2] = pages[i];
        }

        state->atlas = demo_widget_clamp(state->atlas, 0, stats.pages + 1);
        w95_combo(ctx, "##atlas", names, stats.pages + 2, &state->atlas);
        w95_checkbox(ctx, "Actual size", &state->enlarged);
        w95_end_container(ctx);
    }

    s_w95_font_page page = {.texture = W95_FONT_TEXTURE, .width = W95_FONT_WIDTH, .height = W95_FONT_HEIGHT};

    if(!state->atlas){
        page.texture = w95_stock_icon(ctx, W95_ICON_COMPUTER, 16, 1).texture;
        page.width = W95_ICON_ATLAS_WIDTH;
        page.height = W95_ICON_ATLAS_HEIGHT;
    }else if(state->atlas > 1 && !w95_font_page(ctx, state->atlas - 2, &page)){
        return;
    }

    if(state->atlas > 1){
        snprintf(line, sizeof(line), "%d x %d pixels    %.1f%% used    %d dynamic pages", page.width, page.height, 100.0 * page.used / page.width / page.height, stats.pages);
    }else{
        snprintf(line, sizeof(line), "%d x %d pixels    Static atlas", page.width, page.height);
    }

    w95_label(ctx, line);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.minimum = 85, .policy = W95_SIZE_EXPANDING}});

    if(w95_scroll_panel_begin(ctx, "atlas preview", state->enlarged ? page.width : 0, state->enlarged ? page.height : 0, &state->atlas_scroll)){
        const s_w95_style *style = w95_style(ctx);
        s_w95_rect area = w95_client_rect(ctx);
        w95_fill(ctx, area, style->field);
        s_w95_content preview = w95_content((s_w95_image){page.texture, page.width, page.height, 0, 0, 1, 1});
        preview.scale = state->enlarged ? W95_ICON_NATIVE : W95_ICON_FIT;
        preview.tint = state->atlas ? style->text : 0xffffffffu;
        w95_draw_content(ctx, area, "", preview);
        w95_scroll_panel_end(ctx);
    }
}

/*========================================================================*/

static void demo_widget_fonts(s_w95 *ctx, s_demo_fonts *state){
    static const s_w95_tab tabs[] = {{.label = "Buttons"}, {.label = "Fonts"}, {.label = "Inspector"}};
    static const char *const scales[] = {"Automatic", "100%", "125%", "150%", "175%", "200%", "250%", "300%"};
    demo_fonts_init(ctx, state);

    if(demo_field_begin(ctx, "Desktop scale")){
        w95_combo(ctx, "##dpi", scales, 8, &state->scale);
        w95_end_container(ctx);
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.minimum = 472, .policy = W95_SIZE_EXPANDING}, .y = {.minimum = 390, .policy = W95_SIZE_EXPANDING}});

    if(!w95_tabs_begin(ctx, "Fonts and Icons", tabs, 3, &state->tab)){
        return;
    }

    if(state->tab == DEMO_FONT_BUTTONS){
        demo_font_buttons(ctx, state);
    }else{
        demo_font_selector(ctx, state);

        if(state->tab == DEMO_FONT_PREVIEW){
            demo_font_preview(ctx, state);
        }else{
            demo_font_inspector(ctx, state);
        }

        w95_status(ctx, state->status);
    }

    w95_tabs_end(ctx);
}
