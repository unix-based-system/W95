#define W95_IMPLEMENTATION
#include "../w95.h"

#ifndef W95_TT_LIBFUZZER
#include "../demos/demo_symbols.h"
#endif

/*========================================================================*/

//<----- use -DW95_TT_LIBFUZZER with a fuzzing runtime to exercise arbitrary files.
//<----- cap the glyph count per run, including when a font reports many thousands.
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size){
    s_w95_tt tt;

    if(w95_tt_open(&tt, data, size, 0u)){
        return 0;
    }

    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    size_t before = ctx->memory;
    unsigned previous = 0u;
    const uint32_t probes[] = {'A', 'V', 0xc1u, 0xe000u, 0x1f5abu, 0xd800u, 0x10ffffu, 0x110000u};

    for(size_t i = 0; i < sizeof(probes) / sizeof(probes[0]); ++i){
        unsigned glyph = w95_tt_glyph(&tt, probes[i]);
        assert(glyph < (unsigned)tt.count);
        (void)w95_tt_kern(&tt, previous, glyph);
        (void)w95_tt_advance(&tt, glyph);
        previous = glyph;
    }

    for(unsigned i = 0; i < (unsigned)tt.count && i < 48u; ++i){
        unsigned glyph = tt.count <= 48 ? i : i * (unsigned)tt.count / 48u;
        s_w95_tt_bitmap bitmap;
        bool ok = w95_tt_raster(ctx, &tt, glyph, 14.0f / (float)tt.units, 2, &bitmap);
        assert(ok || (!bitmap.pixels && ctx->error));
        w95_release(ctx, bitmap.pixels, (size_t)bitmap.w * bitmap.h);
        assert(ctx->memory == before);
    }

    w95_destroy(ctx);

    return 0;
}

#ifndef W95_TT_LIBFUZZER

typedef struct{
    unsigned calls;
    unsigned fail;
} s_tt_heap;

/*========================================================================*/

static void *tt_alloc(void *user, size_t size){
    s_tt_heap *heap = user;

    return ++heap->calls == heap->fail ? NULL : malloc(size);
}

/*========================================================================*/

static void test_failures(void){
    s_tt_heap heap = {0};
    s_w95_allocator allocator = {&heap, tt_alloc, w95_default_free};
    s_w95 *ctx = w95_create(&allocator);
    assert(ctx);
    size_t before = ctx->memory;
    s_w95_tt tt;
    assert(!w95_tt_open(&tt, demo_symbols, sizeof(demo_symbols), 0u));
    unsigned glyph = w95_tt_glyph(&tt, 0x1f5abu);

    for(unsigned fail = 1u; fail <= 32u; ++fail){
        heap = (s_tt_heap){.fail = fail};
        s_w95_tt_bitmap bitmap;
        bool ok = w95_tt_raster(ctx, &tt, glyph, 0.036f, 4, &bitmap);
        assert(ok == (heap.calls < fail));
        assert(ok || (!bitmap.pixels && ctx->error));
        w95_release(ctx, bitmap.pixels, (size_t)bitmap.w * bitmap.h);
        assert(ctx->memory == before);

        if(ok){
            w95_destroy(ctx);
            return;
        }
    }

    assert(false);
}

/*========================================================================*/

static void test_positioning(void){
    //<----- a single kern feature pointing to a format 1 pair adjustment.
    uint8_t gpos[] = {
        0, 1, 0, 0, 0, 0, 0, 10, 0, 24,
        0, 1, 'k', 'e', 'r', 'n', 0, 8,
        0, 0, 0, 1, 0, 0,
        0, 1, 0, 4,
        0, 2, 0, 0, 0, 1, 0, 8,
        0, 1, 0, 18, 0, 4, 0, 0, 0, 1, 0, 12,
        0, 1, 0, 5, 255, 246,
        0, 1, 0, 1, 0, 3
    };
    s_w95_tt tt = {.count = 8};
    w95_tt_pairs(&tt, (s_w95_tt_table){gpos, sizeof(gpos)});
    assert(w95_tt_kern(&tt, 3, 5) == -10);
    assert(!w95_tt_kern(&tt, 3, 4) && !w95_tt_kern(&tt, 5, 3));

    for(size_t size = 0; size < sizeof(gpos); ++size){
        tt.pair_count = 0;
        w95_tt_pairs(&tt, (s_w95_tt_table){gpos, size});
        assert(!w95_tt_kern(&tt, 3, 5));
    }

    //<----- format 2, range coverage and class definitions of both kinds.
    uint8_t classes[] = {
        0, 2, 0, 24, 0, 4, 0, 0, 0, 34, 0, 42, 0, 2, 0, 2,
        0, 0, 0, 0, 0, 0, 255, 239,
        0, 2, 0, 1, 0, 3, 0, 3, 0, 0,
        0, 1, 0, 3, 0, 1, 0, 1,
        0, 2, 0, 1, 0, 5, 0, 6, 0, 1
    };
    tt.pair_count = 1;
    tt.pairs[0] = (s_w95_tt_table){classes, sizeof(classes)};
    assert(w95_tt_kern(&tt, 3, 5) == -17 && w95_tt_kern(&tt, 3, 6) == -17);
    assert(!w95_tt_kern(&tt, 3, 4) && !w95_tt_kern(&tt, 4, 5));
    memset(classes + 12, 255, 4);
    assert(!w95_tt_kern(&tt, 3, 5));
}

/*========================================================================*/

static void test_cmap(void){
    //<----- format 4, delta applied after range lookup. zero means missing.
    uint8_t data[] = {
        0, 0, 0, 1, 0, 3, 0, 1, 0, 0, 0, 12,
        0, 4, 0, 36, 0, 0, 0, 4, 0, 4, 0, 1, 0, 0,
        0, 66, 255, 255, 0, 0, 0, 65, 255, 255,
        0, 2, 0, 1, 0, 4, 0, 0, 0, 3, 0, 0
    };
    s_w95_tt tt = {.count = 8};
    s_w95_tt_table table = {data, sizeof(data)};
    assert(w95_tt_cmap(&tt, table));
    assert(w95_tt_glyph(&tt, 'A') == 5u && !w95_tt_glyph(&tt, 'B'));
    data[41] = 6;
    assert(!w95_tt_cmap(&tt, table));
    data[41] = 4;
    data[45] = 6;
    assert(!w95_tt_cmap(&tt, table));
}

/*========================================================================*/

static void test_outline(s_w95 *ctx){
    s_w95_tt tt;
    uint8_t source[sizeof(demo_symbols)];
    memcpy(source, demo_symbols, sizeof(source));
    assert(!w95_tt_open(&tt, source, sizeof(source), 0u));
    assert(!strcmp(tt.family, "W95 Symbols") && tt.units == 1000 && tt.ascent == 840 && tt.descent == -160);
    assert(w95_tt_glyph(&tt, 0xe000u) && w95_tt_glyph(&tt, 0xe000u) == w95_tt_glyph(&tt, 0x1f5abu));
    unsigned a = w95_tt_glyph(&tt, 'A');
    assert(w95_tt_advance(&tt, a) == 620 && w95_tt_bearing(&tt, a) == 60);
    assert(w95_tt_kern(&tt, a, w95_tt_glyph(&tt, 'V')) == -100);

    s_w95_tt_bitmap bitmap;
    float scale = 32.0f / (float)tt.units;
    assert(w95_tt_raster(ctx, &tt, w95_tt_glyph(&tt, 'O'), scale, 4, &bitmap));
    assert(bitmap.pixels && bitmap.w > 8 && bitmap.h > 8);
    assert(!bitmap.pixels[(bitmap.h / 2) * bitmap.w + bitmap.w / 2]);
    int partial = 0, solid = 0;

    for(int i = 0; i < bitmap.w * bitmap.h; ++i){
        partial += bitmap.pixels[i] > 0u && bitmap.pixels[i] < 255u;
        solid += bitmap.pixels[i] == 255u;
    }

    assert(partial > 8 && solid > 8);
    w95_release(ctx, bitmap.pixels, (size_t)bitmap.w * bitmap.h);
    unsigned composite = w95_tt_glyph(&tt, 0xc1u);
    assert(w95_tt_raster(ctx, &tt, composite, scale, 4, &bitmap));
    assert(bitmap.y < -23 && bitmap.h > 23);
    w95_release(ctx, bitmap.pixels, (size_t)bitmap.w * bitmap.h);

    //<----- point a composite back at itself. the outline must fail without
    //<----- corrupting a subsequent lookup or leaving scratch storage behind.
    size_t offset = (size_t)(tt.glyf.p - source) + w95_tt_offset(&tt, composite);
    assert(w95_tt_i16(source + offset) == -1 && composite < 256u);
    source[offset + 12u] = 0u;
    source[offset + 13u] = (uint8_t)composite;
    assert(!w95_tt_open(&tt, source, sizeof(source), 0u));
    assert(!w95_tt_raster(ctx, &tt, composite, scale, 4, &bitmap));
    assert(!bitmap.pixels && ctx->error);
    assert(!w95_tt_raster(ctx, &tt, (unsigned)tt.count, scale, 4, &bitmap));
    assert(!w95_tt_raster(ctx, &tt, a, NAN, 4, &bitmap));
    assert(!w95_tt_raster(ctx, &tt, a, FLT_MAX, 4, &bitmap));
    assert(w95_tt_raster(ctx, &tt, a, scale, 4, &bitmap));
    w95_release(ctx, bitmap.pixels, (size_t)bitmap.w * bitmap.h);
}

/*========================================================================*/

static void test_collection(void){
    //<----- two faces may share both the table directory and data. offsets in
    //<----- both directories are absolute within the collection.
    uint8_t collection[20u + sizeof(demo_symbols)] = {'t', 't', 'c', 'f', 0, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 20, 0, 0, 0, 20};
    uint8_t *face = collection + 20u;
    memcpy(face, demo_symbols, sizeof(demo_symbols));

    for(unsigned i = 0; i < w95_tt_u16(face + 4); ++i){
        uint8_t *p = face + 20u + 16u * i;
        uint32_t value = w95_tt_u32(p) + 20u;
        p[0] = (uint8_t)(value >> 24);
        p[1] = (uint8_t)(value >> 16);
        p[2] = (uint8_t)(value >> 8);
        p[3] = (uint8_t)value;
    }

    s_w95_tt tt;
    assert(!w95_tt_open(&tt, collection, sizeof(collection), 1u));
    assert(w95_tt_glyph(&tt, 0xe000u));
    assert(w95_tt_open(&tt, collection, sizeof(collection), 2u));
    memset(collection + 16, 255, 4);
    assert(w95_tt_open(&tt, collection, sizeof(collection), 1u));
    memcpy(face, "OTTO", 4);
    assert(w95_tt_open(&tt, collection, sizeof(collection), 0u));
}

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    size_t before = ctx->memory;
    test_outline(ctx);
    test_collection();
    test_cmap();
    test_positioning();
    test_failures();
    assert(ctx->memory == before);
    w95_destroy(ctx);

    uint8_t source[sizeof(demo_symbols)];
    memcpy(source, demo_symbols, sizeof(source));

    for(size_t i = 0; i < sizeof(source); ++i){
        s_w95_tt tt;
        assert(w95_tt_open(&tt, source, i, 0u));
        source[i] ^= 0xffu;
        LLVMFuzzerTestOneInput(source, sizeof(source));
        source[i] ^= 0xffu;
    }

    puts("TrueType parser, outlines, collection and mutation tests passed");

    return 0;
}
#endif
