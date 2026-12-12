#define W95_IMPLEMENTATION
#include "../w95.h"

void test_image_picker(const char *scratch);
void test_png(void);
void test_jpeg_decode(void);
void test_jpeg_encode(void);

typedef struct{
    size_t calls;
    size_t fail_at;
    size_t live;
} s_image_heap;

/*========================================================================*/

static void *image_alloc(void *user, size_t size){
    s_image_heap *heap = user;

    if(++heap->calls == heap->fail_at){
        return NULL;
    }

    void *p = malloc(size);
    assert(p);
    ++heap->live;

    return p;
}

/*========================================================================*/

static void image_free(void *user, void *p){
    s_image_heap *heap = user;
    assert(heap->live > 0 && p);
    --heap->live;
    free(p);
}

/*========================================================================*/

//<----- walk every allocation failure including output growth and the input file buffer.
static void image_failures(const char *path, e_w95_image_format format, const s_w95_bitmap *src){
    s_w95_image_options options = w95_image_defaults();

    for(size_t fail = 1; fail <= 100; ++fail){
        s_image_heap heap = {.fail_at = fail};
        options.allocator = (s_w95_allocator){&heap, image_alloc, image_free};
        s_w95_image_buffer buffer = {0};
        s_w95_image_info info = {0};
        s_w95_bitmap image = {0};
        const char *error = NULL;
        bool ok = w95_image_encode(format, src, &buffer, &options, &error) &&
                  w95_image_probe(buffer.data, buffer.size, &info, &options, &error) &&
                  w95_image_decode(buffer.data, buffer.size, &image, &options, &error);
        w95_image_buffer_free(&buffer);
        w95_image_buffer_free(&buffer);
        w95_bitmap_free(&image);
        w95_bitmap_free(&image);

        if(ok){
            ok = w95_image_load(path, &image, &options, &error);
            w95_bitmap_free(&image);
        }

        assert(!heap.live && !image.pixels && !buffer.data);

        if(ok){
            assert(!error && heap.calls < fail);
            return;
        }

        assert(heap.calls >= fail && error && strstr(error, "allocation"));
    }

    assert(false);
}

/*========================================================================*/

static void image_limits(const s_w95_bitmap *src, const s_w95_image_buffer *file){
    const char *error = NULL;
    s_w95_image_options options = w95_image_defaults();
    s_w95_image_buffer result;
    s_w95_bitmap image;
    s_w95_image_info info;
    assert(!w95_image_decode(NULL, SIZE_MAX, &image, NULL, &error));
    assert(!image.pixels && error);
    assert(!w95_image_probe(file->data, file->size, NULL, NULL, &error));
    assert(!w95_image_decode(file->data, file->size, NULL, NULL, &error));
    assert(!w95_image_encode(W95_IMAGE_PNG, src, NULL, NULL, &error));
    assert(!w95_image_encode(W95_IMAGE_UNKNOWN, src, &result, NULL, &error));
    assert(!w95_image_save(NULL, W95_IMAGE_PNG, src, NULL, &error));
    assert(!w95_image_load(NULL, &image, NULL, &error));
    assert(!w95_image_load("", &image, NULL, &error));
    assert(!w95_image_save("", W95_IMAGE_PNG, src, NULL, &error));

    options.max_width = src->width - 1;
    assert(!w95_image_probe(file->data, file->size, &info, &options, &error));
    assert(!info.format && !info.width && error);
    options = w95_image_defaults();
    options.max_height = src->height - 1;
    assert(!w95_image_decode(file->data, file->size, &image, &options, &error));
    options = w95_image_defaults();
    options.max_pixels = (size_t)src->width * src->height - 1;
    assert(!w95_image_decode(file->data, file->size, &image, &options, &error));
    options = w95_image_defaults();
    options.max_bytes = file->size - 1;
    assert(!w95_image_decode(file->data, file->size, &image, &options, &error));
    options.max_bytes = file->size;
    assert(!w95_image_decode(file->data, file->size, &image, &options, &error));
    assert(!image.pixels && error);
    options.max_bytes = 16;
    assert(!w95_image_encode(W95_IMAGE_PNG, src, &result, &options, &error));
    assert(!result.data && error);
    options = w95_image_defaults();
    options.allocator.alloc = image_alloc;
    assert(!w95_image_decode(file->data, file->size, &image, &options, &error));
    options = w95_image_defaults();
    options.channels = 5;
    assert(!w95_image_decode(file->data, file->size, &image, &options, &error));
    options = w95_image_defaults();
    options.png_level = 10;
    assert(!w95_image_encode(W95_IMAGE_PNG, src, &result, &options, &error));

    s_w95_bitmap invalid = *src;
    invalid.stride = SIZE_MAX;
    assert(!w95_image_encode(W95_IMAGE_PNG, &invalid, &result, NULL, &error));
    invalid.stride = 0;
    assert(!w95_image_encode(W95_IMAGE_JPEG, &invalid, &result, NULL, &error));
    invalid = *src;
    invalid.height = 2;
    invalid.size = SIZE_MAX;
    invalid.stride = SIZE_MAX - src->stride;
    assert(!w95_image_encode(W95_IMAGE_PNG, &invalid, &result, NULL, &error));
    invalid = *src;
    invalid.size--;
    assert(!w95_image_encode(W95_IMAGE_PNG, &invalid, &result, NULL, &error));
    invalid = *src;
    invalid.depth = 2;
    assert(!w95_image_encode(W95_IMAGE_JPEG, &invalid, &result, NULL, &error));
    invalid = *src;
    invalid.pixels = NULL;
    assert(!w95_image_encode(W95_IMAGE_PNG, &invalid, &result, NULL, &error));
}

/*========================================================================*/

static void image_mutations(s_w95_image_buffer *file){
    uint32_t seed = 12;
    s_w95_image_options options = w95_image_defaults();
    options.max_pixels = 65536;
    options.max_bytes = 1024 * 1024;

    for(int i = 0; i < 500; ++i){
        seed = 1664525u * seed + 1013904223u;
        size_t pos = seed % file->size;
        uint8_t mask = (uint8_t)(1u << (seed >> 29));
        file->data[pos] ^= mask;
        s_w95_bitmap result;
        const char *error = NULL;
        bool ok = w95_image_decode(file->data, file->size, &result, &options, &error);
        assert(ok == (result.pixels != NULL) && ok == !error);
        w95_bitmap_free(&result);
        file->data[pos] ^= mask;
    }
}

/*========================================================================*/

static void image_files(const char *path, e_w95_image_format format){
    uint8_t pixels[61 * 77 * 3];
    uint32_t seed = 42;

    for(size_t i = 0; i < sizeof(pixels); ++i){
        seed = 1664525u * seed + 1013904223u;
        pixels[i] = (uint8_t)(seed >> 24);
    }

    s_w95_bitmap src = {.pixels = pixels, .width = 61, .height = 77, .channels = 3, .depth = 8, .stride = 61 * 3, .size = sizeof(pixels)};
    s_w95_image_buffer file;
    const char *error = NULL;
    assert(w95_image_encode(format, &src, &file, NULL, &error));
    image_limits(&src, &file);
    image_mutations(&file);

    for(int i = 0; i < 5; ++i){
        s_w95_bitmap result;
        s_w95_image_info info;
        s_w95_image_options options = w95_image_defaults();
        options.channels = i;
        assert(w95_image_save(path, format, &src, NULL, &error));
        assert(w95_image_probe_file(path, &info, NULL, &error));
        assert(info.format == format && info.width == src.width && info.height == src.height);
        assert(w95_image_load(path, &result, &options, &error));
        assert(!error && result.channels == (i ? i : 3) && result.depth == 8);

        if(result.channels == 3 && format == W95_IMAGE_PNG){
            assert(result.size == src.size && !memcmp(result.pixels, src.pixels, src.size));
        }

        w95_bitmap_free(&result);
    }

    image_failures(path, format, &src);
    w95_image_buffer_free(&file);
}

/*========================================================================*/

static void image_large(void){
    s_w95_bitmap src = {.width = 2049, .height = 1025, .channels = 3, .depth = 8, .stride = 2049 * 3};
    src.size = src.stride * src.height;
    src.pixels = malloc(src.size);
    assert(src.pixels);
    memset(src.pixels, 127, src.size);

    for(int i = 0; i < 2; ++i){
        s_w95_image_buffer buffer;
        s_w95_bitmap image;
        assert(w95_image_encode(i ? W95_IMAGE_JPEG : W95_IMAGE_PNG, &src, &buffer, NULL, NULL));
        assert(w95_image_decode(buffer.data, buffer.size, &image, NULL, NULL));
        assert(image.size == src.size);

        if(i){
            for(size_t j = 0; j < image.size; ++j){
                assert(abs(image.pixels[j] - src.pixels[j]) <= 1);
            }
        }else{
            assert(!memcmp(src.pixels, image.pixels, src.size));
        }

        w95_image_buffer_free(&buffer);
        w95_bitmap_free(&image);
    }

    free(src.pixels);
}

/*========================================================================*/

int main(int argc, char **argv){
    assert(argc == 2);
    FILE *scratch = fopen(argv[1], "wbx");

    if(!scratch){
        fprintf(stderr, "Cannot create a new scratch file at %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    assert(!fclose(scratch));
    test_png();
    test_jpeg_decode();
    test_jpeg_encode();
    image_files(argv[1], W95_IMAGE_PNG);
    image_files(argv[1], W95_IMAGE_JPEG);
    test_image_picker(argv[1]);
    assert(!remove(argv[1]));
    image_large();
    puts("PNG, JPEG, file, memory and allocator tests passed.");

    return 0;
}
