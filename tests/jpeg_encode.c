#include "../w95.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

/*========================================================================*/

//<----- inspect the baseline frame independently of the decoder.
static void jpeg_frame(const s_w95_image_buffer *file, int channels, int sampling){
    const uint8_t *p = file->data;
    size_t i = 2;

    assert(file->size > 16 && p[0] == 0xff && p[1] == 0xd8);
    assert(p[2] == 0xff && p[3] == 0xe0 && !memcmp(p + 6, "JFIF", 5));
    assert(p[file->size - 2] == 0xff && p[file->size - 1] == 0xd9);

    while(i + 4 <= file->size){
        assert(p[i] == 0xff);
        size_t length = 256u * p[i + 2] + p[i + 3];
        assert(length >= 2 && length <= file->size - i - 2);

        if(p[i + 1] == 0xc0){
            assert(length == 8u + 3u * channels && p[i + 4] == 8 && p[i + 9] == channels);
            assert(p[i + 11] == sampling);

            for(int j = 1; j < channels; ++j){
                assert(p[i + 11 + 3 * j] == 0x11);
            }

            return;
        }

        i += length + 2;
    }

    assert(0);
}

/*========================================================================*/

static void jpeg_gradient(e_w95_jpeg_subsampling sampling, int factor){
    uint8_t pixels[18 * 112 + 105];
    s_w95_bitmap src = {.pixels = pixels, .width = 35, .height = 19, .channels = 3, .depth = 8, .stride = 112, .size = sizeof(pixels)};
    s_w95_image_options opts = w95_image_defaults();
    opts.subsampling = sampling;
    memset(pixels, 255, sizeof(pixels));

    for(int y = 0; y < src.height; ++y){
        for(int x = 0; x < src.width; ++x){
            uint8_t *p = pixels + y * src.stride + 3 * x;
            p[0] = (uint8_t)(6 * x);
            p[1] = (uint8_t)(13 * y);
            p[2] = (uint8_t)(4 * (x + y));
        }
    }

    const int quality[] = {1, 50, 100};
    int errors[3];
    size_t sizes[3];

    for(int q = 0; q < 3; ++q){
        s_w95_image_buffer file;
        s_w95_bitmap out;
        opts.jpeg_quality = quality[q];
        assert(w95_image_encode(W95_IMAGE_JPEG, &src, &file, &opts, NULL));
        jpeg_frame(&file, 3, factor);
        assert(w95_image_decode(file.data, file.size, &out, NULL, NULL));
        assert(out.width == src.width && out.height == src.height && out.channels == 3 && out.depth == 8);
        sizes[q] = file.size;
        errors[q] = 0;

        for(int y = 0; y < src.height; ++y){
            for(int i = 0; i < src.width * 3; ++i){
                errors[q] += abs(pixels[y * src.stride + i] - out.pixels[y * out.stride + i]);
            }
        }

        w95_bitmap_free(&out);
        w95_image_buffer_free(&file);
    }

    assert(sizes[0] < sizes[1] && sizes[1] < sizes[2]);
    assert(errors[0] > errors[1] && errors[1] > errors[2]);
    assert(errors[2] < src.width * src.height * 3 * (sampling == W95_JPEG_444 ? 2 : 5));
}

/*========================================================================*/

static void jpeg_alpha(int channels, int depth, uint8_t alpha, s_w95_color background, int expected_channels, const uint8_t expected[3]){
    uint8_t pixels[9];
    s_w95_bitmap src = {.pixels = pixels + 1, .width = 1, .height = 1, .channels = channels, .depth = depth, .stride = 8, .size = 8};
    s_w95_image_options opts = w95_image_defaults();
    s_w95_image_buffer file;
    s_w95_bitmap out;
    uint8_t rgba[] = {200, 80, 40, alpha};
    opts.jpeg_quality = 100;
    opts.background = background;

    if(channels == 2){
        rgba[1] = alpha;
    }

    for(int i = 0; i < channels; ++i){
        if(depth == 16){
            uint16_t value = rgba[i] * 257u;
            memcpy(src.pixels + i * 2, &value, sizeof(value));
        }else{
            src.pixels[i] = rgba[i];
        }
    }

    assert(w95_image_encode(W95_IMAGE_JPEG, &src, &file, &opts, NULL));
    jpeg_frame(&file, expected_channels, expected_channels == 1 ? 0x11 : 0x22);
    assert(w95_image_decode(file.data, file.size, &out, NULL, NULL));
    assert(out.width == 1 && out.height == 1 && out.channels == expected_channels);

    for(int i = 0; i < expected_channels; ++i){
        assert(abs(out.pixels[i] - expected[i]) <= 2);
    }

    w95_bitmap_free(&out);
    w95_image_buffer_free(&file);
}

/*========================================================================*/

void test_jpeg_encode(void){
    jpeg_gradient(W95_JPEG_444, 0x11);
    jpeg_gradient(W95_JPEG_422, 0x21);
    jpeg_gradient(W95_JPEG_420, 0x22);

    const s_w95_color bg = W95_RGBA(20, 60, 120, 0);

    for(int depth = 8; depth <= 16; depth += 8){
        jpeg_alpha(1, depth, 0, bg, 1, (uint8_t[]){200, 0, 0});
        jpeg_alpha(2, depth, 128, W95_RGBA(40, 40, 40, 255), 1, (uint8_t[]){120, 0, 0});
        jpeg_alpha(2, depth, 0, bg, 3, (uint8_t[]){20, 60, 120});
        jpeg_alpha(4, depth, 0, bg, 3, (uint8_t[]){20, 60, 120});
        jpeg_alpha(4, depth, 128, bg, 3, (uint8_t[]){110, 70, 80});
        jpeg_alpha(4, depth, 255, bg, 3, (uint8_t[]){200, 80, 40});
    }

    uint8_t pixel = 0;
    s_w95_bitmap src = {.pixels = &pixel, .width = 1, .height = 1, .channels = 1, .depth = 8, .stride = 1, .size = 1};
    s_w95_image_options opts = w95_image_defaults();
    s_w95_image_buffer file;
    const char *error = NULL;

    for(int quality = 0; quality <= 101; quality += 101){
        opts.jpeg_quality = quality;
        assert(!w95_image_encode(W95_IMAGE_JPEG, &src, &file, &opts, &error));
        assert(error && !file.data && !file.size);
    }

    opts.jpeg_quality = 80;
    opts.subsampling = (e_w95_jpeg_subsampling)99;
    assert(!w95_image_encode(W95_IMAGE_JPEG, &src, &file, &opts, &error));
    assert(error && !file.data && !file.size);

    opts.subsampling = W95_JPEG_444;
    opts.max_bytes = 128;
    assert(!w95_image_encode(W95_IMAGE_JPEG, &src, &file, &opts, &error));
    assert(error && !file.data && !file.size);
}
