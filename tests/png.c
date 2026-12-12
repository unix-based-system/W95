#include "../w95.h"
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

//<----- independent fixtures generated with a Python scanline writer and zlib.
//<----- rows cycle through all filters. palette entries are (30i, 255 - 10i, i)
//<----- with tRNS alpha 0, 128 and opaque. gray and RGB keys select pixel (1, 0).
static const uint8_t gray1[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 9,
    0, 0, 0, 5, 1, 0, 0, 0, 1, 200, 47, 203, 80, 0, 0, 0, 2, 116, 82, 78,
    83, 0, 1, 1, 148, 253, 174, 0, 0, 0, 28, 73, 68, 65, 84, 120, 156, 99, 96, 96,
    1, 66, 38, 6, 70, 16, 254, 192, 92, 193, 240, 129, 113, 213, 53, 230, 208, 215, 0, 30,
    160, 5, 46, 186, 28, 21, 156, 0, 0, 0, 0, 73, 69, 78, 68, 174, 66, 96, 130
};

static const uint8_t gray2[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 9,
    0, 0, 0, 5, 2, 0, 0, 0, 1, 143, 143, 177, 128, 0, 0, 0, 2, 116, 82, 78,
    83, 0, 1, 1, 148, 253, 174, 0, 0, 0, 34, 73, 68, 65, 84, 120, 156, 99, 96, 96,
    1, 66, 166, 5, 140, 11, 152, 58, 26, 24, 203, 153, 23, 49, 148, 51, 30, 99, 248, 197,
    204, 121, 121, 21, 0, 71, 39, 7, 52, 54, 145, 23, 242, 0, 0, 0, 0, 73, 69, 78,
    68, 174, 66, 96, 130
};

static const uint8_t gray4[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 9,
    0, 0, 0, 5, 4, 0, 0, 0, 1, 0, 207, 68, 32, 0, 0, 0, 2, 116, 82, 78,
    83, 0, 1, 1, 148, 253, 174, 0, 0, 0, 44, 73, 68, 65, 84, 120, 156, 99, 224, 96,
    113, 96, 57, 208, 192, 164, 198, 248, 136, 41, 99, 205, 3, 70, 97, 23, 230, 130, 80, 134,
    251, 194, 140, 38, 74, 74, 74, 98, 204, 13, 46, 46, 38, 14, 0, 165, 37, 8, 212, 48,
    81, 90, 16, 0, 0, 0, 0, 73, 69, 78, 68, 174, 66, 96, 130
};

//<----- dynamic DEFLATE, non-interlaced.
static const uint8_t gray8[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 9,
    0, 0, 0, 8, 8, 0, 0, 0, 0, 14, 166, 138, 105, 0, 0, 0, 2, 116, 82, 78,
    83, 0, 1, 1, 148, 253, 174, 0, 0, 0, 39, 73, 68, 65, 84, 120, 156, 61, 200, 201,
    9, 0, 0, 8, 196, 192, 120, 246, 95, 178, 130, 184, 175, 144, 1, 243, 200, 106, 140, 203,
    30, 253, 136, 63, 82, 66, 5, 29, 194, 1, 33, 26, 0, 212, 175, 81, 122, 87, 0, 0,
    0, 0, 73, 69, 78, 68, 174, 66, 96, 130
};

static const uint8_t index1[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 9,
    0, 0, 0, 5, 1, 3, 0, 0, 1, 218, 154, 100, 190, 0, 0, 0, 6, 80, 76, 84,
    69, 0, 255, 0, 30, 245, 1, 103, 119, 213, 87, 0, 0, 0, 2, 116, 82, 78, 83, 0,
    128, 155, 43, 78, 24, 0, 0, 0, 28, 73, 68, 65, 84, 120, 156, 99, 96, 96, 1, 66,
    38, 6, 70, 16, 254, 192, 92, 193, 240, 129, 113, 213, 53, 230, 208, 215, 0, 30, 160, 5,
    46, 186, 28, 21, 156, 0, 0, 0, 0, 73, 69, 78, 68, 174, 66, 96, 130
};

//<----- the zlib header and trailer straddle IDAT boundaries with empty chunks and tEXt.
static const uint8_t index2[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 9,
    0, 0, 0, 5, 2, 3, 0, 0, 1, 157, 58, 30, 110, 0, 0, 0, 12, 80, 76, 84,
    69, 0, 255, 0, 30, 245, 1, 60, 235, 2, 90, 225, 3, 99, 222, 237, 167, 0, 0, 0,
    2, 116, 82, 78, 83, 0, 128, 155, 43, 78, 24, 0, 0, 0, 9, 116, 69, 88, 116, 107,
    101, 121, 0, 118, 97, 108, 117, 101, 4, 190, 2, 132, 0, 0, 0, 1, 73, 68, 65, 84,
    120, 118, 230, 132, 230, 0, 0, 0, 0, 73, 68, 65, 84, 53, 175, 6, 30, 0, 0, 0,
    8, 73, 68, 65, 84, 156, 99, 96, 96, 1, 66, 166, 5, 254, 106, 3, 125, 0, 0, 0,
    24, 73, 68, 65, 84, 140, 11, 152, 58, 26, 24, 203, 153, 23, 49, 148, 51, 30, 99, 248,
    197, 204, 121, 121, 21, 0, 71, 39, 7, 71, 88, 233, 73, 0, 0, 0, 1, 73, 68, 65,
    84, 52, 9, 140, 137, 93, 0, 0, 0, 0, 73, 68, 65, 84, 53, 175, 6, 30, 0, 0,
    0, 0, 73, 69, 78, 68, 174, 66, 96, 130
};

static const uint8_t index4[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 9,
    0, 0, 0, 5, 4, 3, 0, 0, 1, 18, 122, 235, 206, 0, 0, 0, 24, 80, 76, 84,
    69, 0, 255, 0, 30, 245, 1, 60, 235, 2, 90, 225, 3, 120, 215, 4, 150, 205, 5, 180,
    195, 6, 210, 185, 7, 151, 26, 102, 198, 0, 0, 0, 2, 116, 82, 78, 83, 0, 128, 155,
    43, 78, 24, 0, 0, 0, 44, 73, 68, 65, 84, 120, 156, 99, 96, 96, 113, 96, 113, 96,
    96, 82, 99, 76, 98, 74, 80, 73, 96, 20, 118, 97, 206, 184, 200, 16, 46, 204, 104, 162,
    36, 181, 72, 142, 249, 7, 3, 139, 205, 1, 0, 101, 101, 7, 36, 164, 223, 235, 37, 0,
    0, 0, 0, 73, 69, 78, 68, 174, 66, 96, 130
};

static const uint8_t index8[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 9,
    0, 0, 0, 5, 8, 3, 0, 0, 1, 215, 138, 6, 207, 0, 0, 0, 24, 80, 76, 84,
    69, 0, 255, 0, 30, 245, 1, 60, 235, 2, 90, 225, 3, 120, 215, 4, 150, 205, 5, 180,
    195, 6, 210, 185, 7, 151, 26, 102, 198, 0, 0, 0, 2, 116, 82, 78, 83, 0, 128, 155,
    43, 78, 24, 0, 0, 0, 47, 73, 68, 65, 84, 120, 156, 21, 202, 177, 13, 0, 48, 8,
    3, 193, 199, 16, 216, 127, 220, 72, 20, 113, 238, 229, 206, 64, 217, 150, 212, 209, 171, 70,
    213, 17, 146, 114, 22, 56, 19, 233, 236, 122, 201, 231, 59, 15, 147, 95, 5, 91, 154, 47,
    18, 193, 0, 0, 0, 0, 73, 69, 78, 68, 174, 66, 96, 130
};

static const uint8_t rgb16[] = {
    137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 3,
    0, 0, 0, 3, 16, 2, 0, 0, 1, 254, 221, 206, 61, 0, 0, 0, 6, 116, 82, 78,
    83, 1, 1, 3, 6, 5, 11, 100, 7, 3, 21, 0, 0, 0, 53, 73, 68, 65, 84, 120,
    156, 77, 193, 193, 13, 192, 48, 8, 3, 64, 108, 2, 56, 132, 72, 85, 247, 31, 182, 223,
    222, 153, 25, 99, 53, 201, 85, 57, 204, 212, 233, 71, 234, 59, 47, 0, 207, 56, 94, 165,
    189, 7, 238, 161, 186, 248, 249, 0, 41, 91, 1, 64, 251, 157, 170, 95, 0, 0, 0, 0,
    73, 69, 78, 68, 174, 66, 96, 130
};

/*========================================================================*/

static void png_fixture(const uint8_t *data, size_t size, int depth, bool indexed){
    s_w95_image_info info;
    s_w95_bitmap image;
    int width = depth == 16 ? 3 : 9;
    int height = depth == 16 ? 3 : !indexed && depth == 8 ? 8 : 5;
    s_w95_image_options opts = w95_image_defaults();
    opts.keep_16 = true;

    assert(w95_image_probe(data, size, &info, &opts, NULL));
    assert(info.format == W95_IMAGE_PNG && info.depth == depth);
    assert(info.width == width && info.height == height);
    assert(info.channels == (indexed || depth == 16 ? 4 : 2));
    assert(info.source_channels == (depth == 16 ? 3 : 1));
    assert(w95_image_decode(data, size, &image, &opts, NULL));
    assert(image.depth == (depth == 16 ? 16 : 8) && image.channels == info.channels);

    for(int y = 0; y < height; ++y){
        for(int x = 0; x < width; ++x){
            int pos = x + 3 * y;
            const uint8_t *p = image.pixels + y * image.stride + x * image.channels * (image.depth / 8);

            if(indexed){
                int i = pos % (depth >= 4 ? 8 : 1 << depth);
                assert(p[0] == 30 * i && p[1] == 255 - 10 * i && p[2] == i);
                assert(p[3] == (i < 2 ? i * 128 : 255));
            }else if(depth == 16){
                uint16_t rgba[4];
                memcpy(rgba, p, sizeof(rgba));

                for(int k = 0; k < 3; ++k){
                    assert(rgba[k] == (pos + 2 * k) * 257 + k * 3);
                }

                assert(rgba[3] == (pos == 1 ? 0 : 65535));
            }else{
                int mask = (1 << depth) - 1;
                int gray = depth == 8 ? pos % 7 : pos & mask;
                assert(p[0] == gray * 255 / mask && p[1] == (gray == 1 ? 0 : 255));
            }
        }
    }

    w95_bitmap_free(&image);
}

/*========================================================================*/

static void png_roundtrip(int width, int height, int channels, int depth, int level, bool noise){
    size_t bytes = (size_t)width * channels * (depth / 8);
    size_t stride = bytes + 3;
    size_t size = (size_t)height * stride - 3;
    uint8_t *pixels = (uint8_t *)malloc(size + 1);
    assert(pixels);
    s_w95_bitmap input = {.pixels = pixels + 1, .width = width, .height = height, .channels = channels, .depth = depth, .stride = stride, .size = size};
    s_w95_image_options opts = w95_image_defaults();
    s_w95_image_buffer encoded;
    s_w95_bitmap decoded;
    const char *error = NULL;
    uint32_t state = 42;
    opts.keep_16 = true;
    opts.png_level = level;

    for(size_t i = 0; i < size; ++i){
        state = state * 1664525u + 1013904223u;
        input.pixels[i] = noise ? (uint8_t)(state >> 24) : (uint8_t)((i % 79) * 31);
    }

    assert(w95_image_encode(W95_IMAGE_PNG, &input, &encoded, &opts, &error) && !error);
    assert(w95_image_decode(encoded.data, encoded.size, &decoded, &opts, &error) && !error);
    assert(decoded.width == width && decoded.height == height && decoded.channels == channels && decoded.depth == depth);

    for(int y = 0; y < height; ++y){
        assert(!memcmp(decoded.pixels + decoded.stride * y, input.pixels + stride * y, bytes));
    }

    w95_bitmap_free(&decoded);
    w95_image_buffer_free(&encoded);
    free(pixels);
}

/*========================================================================*/

//<----- repair a chunk after deliberate damage so testing reaches the inner checks.
static void png_repair(uint8_t *chunk, size_t n){
    uint32_t crc = 0xffffffffu;

    for(size_t i = 0; i < n; ++i){
        crc ^= chunk[i];

        for(int j = 0; j < 8; ++j){
            crc = (crc >> 1) ^ ((crc & 1u) ? 0xedb88320u : 0u);
        }
    }

    for(int i = 0; i < 4; ++i){
        chunk[n + i] = (uint8_t)(~crc >> (24 - 8 * i));
    }
}

/*========================================================================*/

static void png_bad(const uint8_t *data, size_t n, const char *message){
    const char *error = NULL;
    s_w95_bitmap image;

    assert(!w95_image_decode(data, n, &image, NULL, &error));
    assert(!image.pixels && error && (!message || strstr(error, message)));
}

/*========================================================================*/

static void png_corrupt(void){
    uint8_t data[sizeof(gray8)];

    for(size_t n = 0; n < sizeof(index2); ++n){
        png_bad(index2, n, NULL);
    }

    memcpy(data, gray8, sizeof(data));
    data[24] = 3;
    png_bad(data, sizeof(data), "CRC");
    png_repair(data + 12, 17);
    png_bad(data, sizeof(data), "depth");

    memcpy(data, gray8, sizeof(data));
    data[37] = 'T';
    png_repair(data + 37, 6);
    png_bad(data, sizeof(data), "critical");

    //<----- gray8 has one IDAT after the tRNS chunk and before IEND.
    memcpy(data, gray8, sizeof(data));
    uint8_t *idat = data + 51;
    size_t n = sizeof(data) - 51 - 16;
    idat[n - 1] ^= 1;
    png_repair(idat, n);
    png_bad(data, sizeof(data), "Adler");

    memcpy(data, gray8, sizeof(data));
    idat[6] |= 6;
    png_repair(idat, n);
    png_bad(data, sizeof(data), "DEFLATE");

    //<----- three one-bit codes oversubscribe the code-length alphabet.
    memcpy(data, gray8, sizeof(data));
    idat[8] = 0x93;
    idat[9] = 0;
    png_repair(idat, n);
    png_bad(data, sizeof(data), "DEFLATE");

    //<----- valid stream whose output exceeds the declared image dimensions.
    memcpy(data, gray8, sizeof(data));
    data[23] = 1;
    png_repair(data + 12, 17);
    png_bad(data, sizeof(data), NULL);

    //<----- PNG section 11.2.3 permits padding after the final zlib trailer.
    uint8_t padded[sizeof(gray8) + 2];
    memcpy(padded, gray8, sizeof(gray8) - 16);
    padded[50] += 2;
    memset(padded + sizeof(gray8) - 16, 0, 2);
    png_repair(padded + 51, n + 2);
    memcpy(padded + sizeof(padded) - 12, gray8 + sizeof(gray8) - 12, 12);
    png_fixture(padded, sizeof(padded), 8, false);
}

/*========================================================================*/

void test_png(void){
    png_fixture(gray1, sizeof(gray1), 1, false);
    png_fixture(gray2, sizeof(gray2), 2, false);
    png_fixture(gray4, sizeof(gray4), 4, false);
    png_fixture(gray8, sizeof(gray8), 8, false);
    png_fixture(index1, sizeof(index1), 1, true);
    png_fixture(index2, sizeof(index2), 2, true);
    png_fixture(index4, sizeof(index4), 4, true);
    png_fixture(index8, sizeof(index8), 8, true);
    png_fixture(rgb16, sizeof(rgb16), 16, false);
    png_corrupt();

    for(int depth = 8; depth <= 16; depth += 8){
        for(int channels = 1; channels <= 4; ++channels){
            png_roundtrip(1, 1, channels, depth, 6, true);

            for(int level = 0; level <= 9; ++level){
                png_roundtrip(23, 17, channels, depth, level, false);
            }
        }
    }

    png_roundtrip(513, 333, 4, 8, 0, true);
    png_roundtrip(513, 333, 4, 8, 1, true);
    png_roundtrip(513, 333, 4, 8, 9, false);
}
