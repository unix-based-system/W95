#define W95_IMPLEMENTATION
#include "../w95.h"
#include "../demos/demo_symbols.h"
#include "layout_fixture.h"

typedef struct{
    int creates;
    int updates;
    int destroys;
    bool fail;
} s_font_backend;

/*========================================================================*/

static bool font_texture(void *user, e_w95_font_event event, const s_w95_font_page *page){
    s_font_backend *backend = user;
    s_w95_rect r = page->dirty;
    assert(page->alpha && page->width > 0 && page->height > 0);

    if(backend->fail){
        return false;
    }

    switch(event){
        case W95_FONT_CREATE:
            assert(!r.x && !r.y && r.w == page->width && r.h == page->height);
            ++backend->creates;
            break;
        case W95_FONT_UPDATE:
            assert(r.w > 0 && r.h > 0 && r.x >= 0 && r.y >= 0);
            assert(r.x + r.w <= page->width && r.y + r.h <= page->height);
            assert(r.w < page->width || r.h < page->height);
            ++backend->updates;
            break;
        case W95_FONT_DESTROY:
            ++backend->destroys;
            break;
    }

    return true;
}

/*========================================================================*/

static s_w95_font font_sample(s_w95 *ctx){
    s_w95_font id = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), NULL, 0, W95_FONT_BORROW);
    assert(id && id != W95_FONT_INVALID);

    return id;
}

/*========================================================================*/

static void font_registration(const char *path){
    s_w95 *ctx = w95_create(NULL);
    s_w95 *other = w95_create(NULL);
    s_w95_font_info info;
    assert(ctx && other);
    assert(!w95_font_current(ctx) && w95_font_line(ctx) == W95_FONT_LINE);
    assert(w95_font_info(ctx, W95_FONT_EMBEDDED, &info) && info.glyphs > 200);
    assert(w95_font_has_glyph(ctx, 0, ' ') && !w95_font_has_glyph(ctx, 0, 0x4000));
    assert(w95_font_load_memory(ctx, demo_symbols, 100, NULL, 0, W95_FONT_BORROW) == W95_FONT_INVALID);
    assert(w95_error(ctx) && w95_font_at(ctx, 1) == W95_FONT_INVALID);
    assert(w95_font_load_memory(ctx, demo_symbols, SIZE_MAX, NULL, 0, W95_FONT_COPY) == W95_FONT_INVALID);
    assert(w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols), NULL, 1, W95_FONT_COPY) == W95_FONT_INVALID);

    uint8_t bytes[sizeof(demo_symbols)];
    memcpy(bytes, demo_symbols, sizeof(bytes));
    s_w95_font copied = w95_font_load_memory(ctx, bytes, sizeof(bytes), "Example", 0, W95_FONT_COPY);
    memset(bytes, 0xff, sizeof(bytes));
    assert(w95_font_info(ctx, copied, &info));
    assert(!strcmp(info.family, "W95 Symbols") && info.bytes == sizeof(bytes));
    assert(w95_font_find(ctx, "Example") == copied && w95_font_at(ctx, 1) == copied);
    assert(w95_font_find(other, "Example") == W95_FONT_INVALID);
    assert(!w95_font_push(other, copied, 15) && !w95_font_current(other));
    assert(w95_font_has_glyph(ctx, copied, 0x1f5ab) && !w95_font_has_glyph(ctx, copied, 0xd800));
    assert(w95_font_has_glyph(ctx, copied, 0xc1) && !w95_font_has_glyph(ctx, copied, 'a'));
    assert(w95_font_set_default(ctx, copied, 20));
    assert(!w95_font_set_default(ctx, copied, INFINITY) && !w95_font_push(ctx, copied, 513));
    assert(w95_font_current(ctx) == copied && w95_font_size(ctx) == 20);
    s_w95_font_metrics metrics = w95_font_metrics(ctx);
    assert(metrics.baseline == 17 && metrics.line == 21 && metrics.descent < 0);
    assert(w95_text_width(ctx, "AV") == 23 && w95_text_width(ctx, "AA") == 25);
    assert(w95_text_width(ctx, "AV\nAA") == 25 && w95_text_width(ctx, "A\tA") == 38);
    assert(w95_font_push(ctx, W95_FONT_CURRENT, 40.5f));
    assert(w95_text_width(ctx, "AV") == 46);
    assert(w95_font_push(ctx, W95_FONT_EMBEDDED, W95_FONT_LINE));
    assert(!w95_font_remove(ctx, copied));
    assert(w95_text_width(ctx, "AV") == w95_text_width(other, "AV"));
    w95_font_pop(ctx);
    w95_font_pop(ctx);
    assert(w95_font_size(ctx) == 20 && !w95_font_remove(ctx, copied));
    assert(w95_font_set_default(ctx, W95_FONT_EMBEDDED, W95_FONT_LINE));
    assert(w95_font_remove(ctx, copied) && !w95_font_info(ctx, copied, &info));

    FILE *file = fopen(path, "wb");
    assert(file && fwrite(demo_symbols, 1, sizeof(bytes), file) == sizeof(bytes));
    assert(fclose(file) == 0);
    s_w95_font loaded = w95_font_load_file(ctx, path, NULL, 0);
    assert(loaded != copied && w95_font_remove(ctx, loaded));
    assert(!w95_font_push(ctx, copied, 16));

    uint8_t *take = malloc(sizeof(bytes));
    assert(take);
    memcpy(take, demo_symbols, sizeof(bytes));
    assert(w95_font_load_memory(ctx, take, 2, NULL, 0, W95_FONT_TAKE) == W95_FONT_INVALID);
    assert(w95_font_remove(ctx, w95_font_load_memory(ctx, take, sizeof(bytes), NULL, 0, W95_FONT_TAKE)));

#if !defined(W95_NO_IMAGES) && !defined(W95_NO_PNG_DECODE)
    //<----- single stored block, with the original fixture as its payload.
    size_t n = sizeof(bytes);
    uint8_t stream[sizeof(bytes) + 11] = {0x78, 1, 1, (uint8_t)n, (uint8_t)(n >> 8), (uint8_t)~n, (uint8_t)(~n >> 8)};
    memcpy(stream + 7, demo_symbols, n);
    uint32_t checksum = w95_png_adler(demo_symbols, n);

    for(int i = 0; i < 4; ++i){
        stream[n + 7 + i] = (uint8_t)(checksum >> (24 - 8 * i));
    }

    assert(w95_font_remove(ctx, w95_font_load_zlib(ctx, stream, sizeof(stream), n, NULL, 0)));
    assert(w95_font_load_zlib(ctx, stream, sizeof(stream) - 1, n, NULL, 0) == W95_FONT_INVALID);
#endif

    w95_destroy(ctx);
    w95_destroy(other);
}

/*========================================================================*/

static void font_fallback(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_font font = font_sample(ctx);
    int original = w95_text_width(ctx, "A");
    s_w95_font_range range = {.first = 'A', .last = 0xe003, .exclude_first = 'B', .exclude_last = 'Z', .advance = 17, .spacing = 2, .tint = 0x123456ffu};
    char wide[65536];
    memset(wide, 'A', sizeof(wide));
    assert(w95_font_merge(ctx, 0, font, (s_w95_font_range){.override = true, .advance = 4096, .spacing = 4096}));
    assert(w95_text_width_n(ctx, wide, sizeof(wide)) == INT_MAX / 4);
    w95_font_clear_merges(ctx, 0);

    assert(w95_font_merge(ctx, 0, font, range));
    assert(w95_text_width(ctx, "A") == original && w95_text_width(ctx, "\xee\x80\x80") == 19);
    assert(!w95_font_remove(ctx, font));
    range.override = true;
    assert(w95_font_merge(ctx, 0, font, range));
    assert(w95_text_width(ctx, "A") == 19 && w95_text_width(ctx, "B") != 19);
    assert(w95_font_merge(ctx, font, 0, (s_w95_font_range){0}));
    assert(w95_font_push(ctx, font, 15));
    assert(w95_text_width(ctx, "test") == w95_text_width(NULL, "test"));
    w95_font_pop(ctx);
    w95_begin_frame(ctx, 200, 80, NULL);
    w95_text(ctx, 0, 0, "A", 0x000000ffu);
    w95_text(ctx, 0, 20, "\xf0\x80\x80\x80漢", 0x000000ffu);
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    assert(draw.vertex_count == 24 && draw.vertices[0].r == 0x12 && draw.vertices[0].b == 0x56);
    assert(w95_font_stats(ctx).missing == 1);
    w95_font_clear_merges(ctx, 0);
    assert(w95_text_width(ctx, "A") == original && !w95_font_remove(ctx, font));
    w95_font_clear_merges(ctx, font);
    assert(w95_font_remove(ctx, font));
    w95_destroy(ctx);
}

/*========================================================================*/

static void font_cache(void){
    s_w95 *ctx = w95_create(NULL);
    s_font_backend backend = {0};
    w95_font_renderer(ctx, font_texture, &backend);
    assert(!w95_font_configure(ctx, (s_w95_font_config){.initial_size = INT_MAX}));
    assert(w95_font_configure(ctx, (s_w95_font_config){.initial_size = 32, .max_size = 128, .max_bytes = 1024 * 1024, .size_step = 1}));
    s_w95_font font = font_sample(ctx);
    assert(w95_font_set_default(ctx, font, 16));
    size_t bytes = w95_memory_used(ctx);

    for(int i = 0; i < 100; ++i){
        assert(w95_text_width(ctx, "AVATAR") > 0);
    }

    assert(w95_memory_used(ctx) == bytes && !w95_font_stats(ctx).rasterizations);
    assert(w95_font_preload(ctx, "A") && w95_font_sync(ctx));
    assert(backend.creates == 1 && !backend.updates);
    assert(w95_font_preload(ctx, "VA"));
    backend.fail = true;
    assert(!w95_font_sync(ctx));
    backend.fail = false;
    assert(w95_font_sync(ctx) && backend.updates == 1);
    assert(w95_font_sync(ctx) && backend.updates == 1);
    assert(w95_font_push(ctx, W95_FONT_CURRENT, 16.2f));
    assert(w95_font_preload(ctx, "AV") && w95_font_stats(ctx).glyphs == 2);
    w95_font_pop(ctx);
    w95_begin_frame(ctx, 200, 160, NULL);
    w95_text(ctx, 0, 0, "AV", 0xffffffffu);
    s_w95_draw_data first = w95_draw_data(ctx);
    assert(first.command_count == 1 && first.commands[0].linear);
    float u = first.vertices[0].u;
    const char *letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789Á";

    for(int i = 0; i < 5; ++i){
        assert(w95_font_push(ctx, font, 18 + i * 2));
        assert(w95_font_preload(ctx, letters));
        w95_font_pop(ctx);
    }

    s_w95_font_stats stats = w95_font_stats(ctx);
    assert(stats.pages > 2 && stats.rasterizations == stats.glyphs && stats.used > 0);
    assert(w95_font_preload(ctx, "AV") && stats.rasterizations == w95_font_stats(ctx).rasterizations);
    assert(w95_set_pixel_scale(ctx, 1.5f) && !w95_set_pixel_scale(ctx, NAN));
    assert(w95_font_preload(ctx, "AV"));
    assert(w95_set_pixel_scale(ctx, 3) && w95_font_preload(ctx, "AV"));
    assert(w95_font_stats(ctx).glyphs == stats.glyphs + 2);
    w95_font_clear_cache(ctx);
    w95_end_frame(ctx);
    s_w95_draw_data last = w95_draw_data(ctx);
    assert(last.vertices[0].u == u && last.commands[0].texture == W95_FONT_PAGE_TEXTURE(0));
    assert(w95_font_sync(ctx) && backend.creates == stats.pages && !backend.destroys);
    w95_begin_frame(ctx, 120, 80, NULL);
    assert(backend.creates == backend.destroys && !w95_font_stats(ctx).pages);
    w95_label(ctx, "AV");
    assert(w95_last_rect(ctx).h == w95_font_line(ctx) + 1);
    w95_end_frame(ctx);
    assert(w95_font_sync(ctx));
    w95_destroy(ctx);
    assert(backend.creates == backend.destroys);
}

/*========================================================================*/

static void font_budget(void){
    s_w95 *ctx = w95_create(NULL);
    s_w95_font_config config = {.initial_size = 16, .max_size = 16, .max_bytes = 256, .clear_on_full = true};
    assert(!w95_font_configure(ctx, config));
    config.max_bytes += W95_FONT_INITIAL_SLOTS * sizeof(s_w95_cached_glyph);
    assert(w95_font_configure(ctx, config));
    assert(w95_font_set_default(ctx, font_sample(ctx), 14));
    w95_begin_frame(ctx, 200, 80, NULL);
    w95_text(ctx, 0, 0, "AAAA", 0xffffffffu);
    assert(!w95_error(ctx));
    assert(!w95_font_preload(ctx, "BCDEFG") && w95_error(ctx));
    assert(w95_font_stats(ctx).bytes <= config.max_bytes);
    w95_end_frame(ctx);
    w95_begin_frame(ctx, 200, 80, NULL);
    assert(!w95_font_stats(ctx).pages);
    assert(w95_font_preload(ctx, "B") && !w95_error(ctx));
    w95_end_frame(ctx);
    w95_destroy(ctx);
}

/*========================================================================*/

static void font_edit_frame(s_w95 *ctx, char *text, s_w95_input input){
    w95_begin_frame(ctx, 300, 180, &input);
    test_layout_fixture(ctx, (s_w95_rect){0, 0, 200, 36});
    w95_edit(ctx, "input", text, 64, false);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void font_unicode(void){
    s_w95 *ctx = w95_create(NULL);
    size_t offset, length;
    assert(w95_match_text("Été Москва", "МОСКВА", NULL, &offset, &length));
    assert(offset == strlen("Été ") && length == strlen("МОСКВА"));
    assert(w95_match_text("αβΓ", "ΑΒγ", NULL, NULL, NULL));
    assert(w95_match_text("日漢字", "漢字", NULL, NULL, NULL));
    assert(w95_match_text("Český", "čESKÝ", NULL, NULL, NULL));
    assert(w95_font_set_default(ctx, font_sample(ctx), 22));
    char text[64] = "";
    font_edit_frame(ctx, text, (s_w95_input){.mx = 10, .my = 10, .pressed = {true}, .down = {true}});
    font_edit_frame(ctx, text, (s_w95_input){.mx = 10, .my = 10, .released = {true}});
    font_edit_frame(ctx, text, (s_w95_input){.text = "Á🖫漢"});
    assert(!strcmp(text, "Á🖫漢"));
    font_edit_frame(ctx, text, (s_w95_input){.key = {[W95_KEY_LEFT] = true}});
    font_edit_frame(ctx, text, (s_w95_input){.key = {[W95_KEY_BACKSPACE] = true}});
    assert(!strcmp(text, "Á漢"));
    font_edit_frame(ctx, text, (s_w95_input){.key = {[W95_KEY_DELETE] = true}});
    assert(!strcmp(text, "Á"));
    w95_destroy(ctx);
}

/*========================================================================*/

int main(int argc, char **argv){
    assert(argc == 2);
    font_registration(argv[1]);
    font_fallback();
    font_cache();
    font_budget();
    font_unicode();
    puts("Dynamic fonts, ownership, Unicode and texture lifecycle tests passed.");

    return 0;
}
