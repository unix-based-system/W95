#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/*========================================================================*/

static void expect_same(const s_w95_style *a, const s_w95_style *b){
    for(int key = 0; key < W95_STYLE_COUNT; ++key){
        assert(w95_style_equal(a, b, key));
    }

    assert(!w95_style_equal(a, b, W95_STYLE_COUNT));
    assert(!w95_style_equal(NULL, b, W95_COL_FACE));
}

/*========================================================================*/

static bool unused_skin(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    (void)ctx;
    (void)item;
    (void)user;

    return false;
}

/*========================================================================*/

static void test_roundtrip(s_w95 *ctx, int base){
    s_w95_theme_file expected = {.base = base, .name = "Field kit"};
    s_w95_theme_file result;
    char data[32768], message[128];
    assert(w95_theme_defaults(base, &expected.style));
    size_t before = w95_memory_used(ctx);
    size_t small = w95_theme_export(ctx, &expected, W95_THEME_DELTA, data, sizeof(data));
    assert(small && small < 110 && !strstr(data, "[Colors]"));
    assert(w95_theme_import(ctx, data, small, &result, message, sizeof(message)) && !*message);
    expect_same(&expected.style, &result.style);

    for(int i = 0; i < 2; ++i){
        if(i){
            expected.style.skin[W95_SKIN_BUTTON] = (s_w95_skin){.draw = unused_skin, .user = ctx};
            expected.style.type[W95_TYPE_UI].size = 19.375f;
            expected.style.series[4] = 0xace100f2u;
            expected.style.opacity = 0.123456789f;
            expected.style.frame_padding = (s_w95_pair){13, -1};
            expected.style.dark_palette = !expected.style.dark_palette;
            expected.style.button_radius = 9;
        }

        for(int format = W95_THEME_INI; format <= W95_THEME_C; ++format){
            size_t bytes = w95_theme_export(ctx, &expected, (e_w95_theme_format)format, NULL, 0);
            assert(bytes && bytes + 2 < sizeof(data));
            data[0] = 'x';
            data[bytes] = 'y';
            assert(w95_theme_export(ctx, &expected, (e_w95_theme_format)format, data, bytes) == bytes);
            assert(data[0] == 0 && data[bytes] == 'y');
            data[bytes + 1] = 'z';
            assert(w95_theme_export(ctx, &expected, (e_w95_theme_format)format, data, bytes + 1) == bytes);
            assert(strlen(data) == bytes && data[bytes + 1] == 'z');
            assert(!strstr(data, "skin") && !strstr(data, "user") && !strstr(data, "(void *)"));

            if(format == W95_THEME_C){
                assert(strstr(data, "static s_w95_style custom_theme(void)") && strstr(data, "W95_STYLE_ICON_FONT_SIZE"));
                assert(!strstr(data, expected.name));
                continue;
            }

            data[bytes] = '!';
            assert(w95_theme_import(ctx, data, bytes, &result, message, sizeof(message)));
            assert(!message[0] && !strcmp(result.name, expected.name) && result.base == base);
            assert(!result.style.skin[W95_SKIN_BUTTON].draw && !result.style.skin[W95_SKIN_BUTTON].user);
            expect_same(&expected.style, &result.style);
        }
    }

    assert(w95_memory_used(ctx) == before);
}

/*========================================================================*/

static void test_partial(s_w95 *ctx){
    static const char partial[] = "\xef\xbb\xbf; field kit\r\n[theme]\r\nversion = 1\nname=  Kit A \r\nbase=Modern Dark\n"
                                  "accent=#AACCFF\n[colors]\nbutton = #AbcdEF\nfocus=#FE011012\nfuture = ignored\n"
                                  "[Appearance]\nopacity=7.5e-1\nwindow_overflow=1\n[Spacing]\nframe_padding= 8 , -1\n"
                                  "[future_section]\nbutton=private\n# end";
    s_w95_theme_file result;
    s_w95_style expected;
    assert(w95_theme_import(ctx, partial, sizeof(partial) - 1, &result, NULL, 0));
    assert(result.base == W95_THEME_MODERN_DARK && !strcmp(result.name, "Kit A"));
    assert(w95_theme_defaults(W95_THEME_MODERN_DARK, &expected));
    assert(w95_theme_accent(&expected, 0xaaccffffu));
    expected.button = 0xabcdefffu;
    expected.focus = 0xfe011012u;
    expected.opacity = 0.75f;
    expected.window_overflow = true;
    expected.frame_padding = (s_w95_pair){8, -1};
    expect_same(&expected, &result.style);
    assert(w95_theme_import(ctx, "[theme]\nversion=1", 17, &result, NULL, 0));
    assert(result.base == W95_THEME_CLASSIC);
    assert(w95_theme_defaults(W95_THEME_CLASSIC, &expected));
    expect_same(&expected, &result.style);
}

/*========================================================================*/

static void test_invalid(s_w95 *ctx){
    static const char *const invalid[] = {
        "", "[theme]", "[theme]\nversion=2", "[theme]\nversion=1\nversion=1", "[theme]\nversion=1\n[theme]",
        "[theme]\nversion=1\nbase=Unknown", "[theme]\nversion=1\nname=", "[theme]\nversion=1\naccent=#aaccdd00",
        "[theme]\nversion=1\n[Colors", "[theme]\nversion=1\n[]", "[theme]\nversion=1\n[Colors]\nface",
        "[theme]\nversion=1\n[Colors]\nbutton=#12345", "[theme]\nversion=1\n[Colors]\nbutton=#00FFXXFF",
        "[theme]\nversion=1\n[Colors]\nbutton=#001122\nbutton=#334455", "[theme]\nversion=1\n[Colors]\nbutton=0xFF112233",
        "[theme]\nversion=1\n[Spacing]\nframe_padding=1", "[theme]\nversion=1\n[Spacing]\nframe_padding=1,2,3",
        "[theme]\nversion=1\n[Spacing]\nspacing=-1", "[theme]\nversion=1\n[Spacing]\nspacing=9999999999999999999999",
        "[theme]\nversion=1\n[Appearance]\nopacity=1.5", "[theme]\nversion=1\n[Appearance]\nopacity=NaN",
        "[theme]\nversion=1\n[Appearance]\nopacity=1e9999", "[theme]\nversion=1\n[Appearance]\nopacity=1e-999",
        "[theme]\nversion=1\n[Appearance]\nopacity=0,5", "[theme]\nversion=1\n[Appearance]\nopacity=0x1p0",
        "[theme]\nversion=1\n[Appearance]\nopacity=0.1junk", "[theme]\nversion=1\n[Appearance]\ngradients=2",
        "[theme]\nversion=1\n[Appearance]\ncheck_mode=3", "[theme]\nversion=1\n[Appearance]\nscrollbar_mode=2",
        "[theme]\nversion=1\n[Appearance]\ntitle_mode=2"
    };

    s_w95_theme_file file = {.base = W95_THEME_CLASSIC, .name = "Sentinel"};
    char message[128];
    assert(w95_theme_defaults(file.base, &file.style));

    for(size_t i = 0; i < sizeof(invalid) / sizeof(*invalid); ++i){
        assert(!w95_theme_import(ctx, invalid[i], strlen(invalid[i]), &file, message, sizeof(message)));
        assert(!strncmp(message, "Line ", 5) && !strcmp(file.name, "Sentinel"));
    }

    char large[512];
    memset(large, 'x', sizeof(large));
    memcpy(large, "[theme]\nversion=1\nname=", 23);
    assert(!w95_theme_import(ctx, large, sizeof(large), &file, NULL, 0));
    assert(!w95_theme_import(ctx, large, 90, &file, NULL, 0));
    assert(!w95_theme_import(ctx, "[theme]\nversion=1", 18, &file, NULL, 0));
    assert(!w95_theme_import(ctx, "", SIZE_MAX, &file, NULL, 0));
    assert(!w95_theme_import(NULL, "", 0, &file, NULL, 0));
    assert(!w95_theme_import(ctx, NULL, 0, &file, NULL, 0));
    assert(!w95_theme_import(ctx, "", 0, NULL, NULL, 0));
    assert(!w95_theme_export(ctx, &file, (e_w95_theme_format)99, large, sizeof(large)));
    file.style.opacity = NAN;
    assert(!w95_theme_export(ctx, &file, W95_THEME_INI, large, sizeof(large)) && !large[0]);
    file.style.opacity = 1;
    strcpy(file.name, "name\n[Colors]");
    assert(!w95_theme_export(ctx, &file, W95_THEME_INI, large, sizeof(large)));
    memset(file.name, 'x', sizeof(file.name));
    assert(!w95_theme_export(ctx, &file, W95_THEME_INI, large, sizeof(large)));
}

/*========================================================================*/

static void test_high_contrast(s_w95 *ctx, const char *path){
    FILE *source = fopen(path, "rb");
    char data[4096];
    char message[128];
    s_w95_theme_file theme;

    assert(source);
    size_t bytes = fread(data, 1, sizeof(data), source);
    assert(bytes && feof(source) && !ferror(source));
    assert(!fclose(source));
    assert(w95_theme_import(ctx, data, bytes, &theme, message, sizeof(message)));
    assert(!*message && !strcmp(theme.name, "High Contrast") && theme.base == W95_THEME_MODERN_DARK);

    const s_w95_style *s = &theme.style;
    assert(s->reduce_motion && s->disabled_opacity == 1 && s->focus_width >= 2);
    assert(s->check_mode == W95_CHECK_FLAT && s->selection == s->accent);
#ifndef W95_NO_APPLICATION
    assert(w95_contrast(s->text, s->face) >= 7);
    assert(w95_contrast(s->text, s->input) >= 7);
    assert(w95_contrast(s->text, s->alternate) >= 7);
    assert(w95_contrast(s->disabled, s->button_disabled) >= 7);
    assert(w95_contrast(s->button_text, s->button) >= 7);
    assert(w95_contrast(s->button_text, s->button_hover) >= 7);
    assert(w95_contrast(s->button_text, s->button_active) >= 7);
    assert(w95_contrast(s->selection_text, s->selection) >= 7);
    assert(w95_contrast(s->title_text, s->title) >= 7);
    assert(w95_contrast(s->inactive_text, s->inactive_title) >= 7);
    assert(w95_contrast(s->tooltip_text, s->tip) >= 7);
    assert(w95_contrast(s->link, s->face) >= 7);
    assert(w95_contrast(s->code_comment, s->field) >= 7);
    assert(w95_contrast(s->plot_label, s->plot_background) >= 7);
    assert(w95_contrast(s->plot_legend_text, s->plot_legend) >= 7);
    assert(w95_contrast(s->focus, s->face) >= 3);
    assert(w95_contrast(s->focus, s->button_hover) >= 3);
    assert(w95_contrast(s->focus, s->selection) >= 3);
    assert(w95_contrast(s->border_color, s->check) >= 3);
    assert(w95_contrast(s->check_mark, s->accent) >= 3);
    assert(w95_contrast(s->scroll_thumb, s->scroll_track) >= 3);
#endif
}

/*========================================================================*/

int main(int argc, char **argv){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    w95_style(ctx)->padding = 31;

    for(int id = 0; id < W95_THEME_CUSTOM; ++id){
        test_roundtrip(ctx, id);
    }

    test_high_contrast(ctx, argc > 1 ? argv[1] : "docs/themes/high-contrast.ini");
    test_partial(ctx);
    test_invalid(ctx);

    if(setlocale(LC_NUMERIC, "nl_NL.UTF-8")){
        test_roundtrip(ctx, W95_THEME_MODERN_LIGHT);
        test_partial(ctx);
        test_invalid(ctx);
    }

    assert(w95_theme_current(ctx) == W95_THEME_CLASSIC && w95_style(ctx)->padding == 31);
    w95_destroy(ctx);
    puts("Theme import and export passed.");

    return 0;
}
