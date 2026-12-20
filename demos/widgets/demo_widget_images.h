#ifndef W95_NO_IMAGES
#if defined(__EMSCRIPTEN__) || !defined(W95_NO_IMAGE_FILES)
#define DEMO_IMAGE_PICKER
#ifndef __EMSCRIPTEN__
#include "../demo_image_picker.h"
#endif
#endif

typedef struct{
    s_w95_glfw *backend;
#if !defined(__EMSCRIPTEN__) && !defined(W95_NO_IMAGE_FILES)
    s_demo_image_picker picker;
#endif
    s_w95_bitmap source;
    s_w95_image original;
    s_w95_image preview;
    s_w95_image_options options;
    s_w95_image_buffer encoded;
    int format;
    int sampling;
    bool capture;
    bool refresh;
    char name[256];
    char status[128];
} s_demo_images;

/*========================================================================*/

//<----- generate the sample on demand so the gallery works offline and without asset files.
static s_w95_bitmap demo_image_sample(void){
    enum{
        WIDTH = 256,
        HEIGHT = 160
    };

    static uint8_t sample[HEIGHT][WIDTH][3];

    for(int x = 0; x < WIDTH; ++x){
        int ridge = 79 + (int)(15 * sin(x * 0.045) + 7 * sin(x * 0.107) + 2 * cos(x * 0.39));

        for(int y = 0; y < HEIGHT; ++y){
            uint8_t *p = sample[y][x];
            int level = y < 102 ? y : 203 - y;
            int dx = x - 170, dy = level - 60;
            int ripple = (x * 7 + y * 137 + y * y) % 47;

            if(level > ridge){
                p[0] = 42;
                p[1] = 34;
                p[2] = 88;
            }else if(dx * dx + dy * dy < 24 * 24){
                p[0] = 255;
                p[1] = 236;
                p[2] = 155;
            }else{
                p[0] = (uint8_t)(51 + level * 2);
                p[1] = (uint8_t)(49 + level);
                p[2] = (uint8_t)(145 + level / 3);
            }

            if(y >= 102){
                if(abs(dx) < 14 + (y - 100) / 3 && ripple < 14){
                    p[0] = 255;
                    p[1] = 178;
                    p[2] = 110;
                }else{
                    p[0] = (uint8_t)(p[0] / 2 + ripple);
                    p[1] = (uint8_t)(p[1] / 2 + 34);
                    p[2] = (uint8_t)(p[2] / 2 + 70);
                }
            }
        }
    }

    return (s_w95_bitmap){.pixels = &sample[0][0][0], .width = WIDTH, .height = HEIGHT, .channels = 3,
                          .depth = 8, .stride = WIDTH * 3, .size = sizeof(sample)};
}

/*========================================================================*/

static void demo_image_release(s_demo_images *state){
    w95_glfw_delete_texture(state->backend, state->original.texture);
    w95_glfw_delete_texture(state->backend, state->preview.texture);
    state->original = (s_w95_image){0};
    state->preview = (s_w95_image){0};
    w95_image_buffer_free(&state->encoded);
    w95_bitmap_free(&state->source);
}

/*========================================================================*/

//<----- keep the current bitmap, texture and encoded preview until the replacement is usable.
static bool demo_image_replace(s_demo_images *state, s_w95_bitmap source, const char *name){
    s_w95_image image = w95_glfw_image(state->backend, &source);

    if(!image.texture){
        w95_bitmap_free(&source);
        snprintf(state->status, sizeof(state->status), "Could not upload this image to the graphics device.");
        return false;
    }

    demo_image_release(state);
    state->source = source;
    state->original = image;
    state->refresh = true;
    snprintf(state->name, sizeof(state->name), "%s", name);

    return true;
}

#ifndef W95_NO_IMAGE_FILES

/*========================================================================*/

static bool demo_image_load(s_demo_images *state, const char *path){
    const char *error = NULL;
    s_w95_bitmap bitmap = {0};

    if(!w95_image_load(path, &bitmap, &state->options, &error)){
        snprintf(state->status, sizeof(state->status), "Open failed. %s", error);
        return false;
    }

    const char *name = strrchr(path, '/');
#ifdef _WIN32
    const char *backslash = strrchr(path, '\\');

    if(backslash && (!name || backslash > name)){
        name = backslash;
    }
#endif

    return demo_image_replace(state, bitmap, name ? name + 1 : path);
}
#endif

#ifdef __EMSCRIPTEN__

/*========================================================================*/

EMSCRIPTEN_KEEPALIVE void demo_web_image(s_demo_images *state, const uint8_t *bytes, size_t count, const char *name){
    const char *error = NULL;
    s_w95_bitmap bitmap = {0};

    if(!bytes || !name){
        snprintf(state->status, sizeof(state->status), "%s", count > state->options.max_bytes ? "The selected file exceeds the image size limit." : "Could not read the selected file.");
    }else if(!w95_image_decode(bytes, count, &bitmap, &state->options, &error)){
        snprintf(state->status, sizeof(state->status), "Open failed. %s", error);
    }else{
        demo_image_replace(state, bitmap, name);
    }
}

/*========================================================================*/

//<----- a newer selection or a closed demo invalidates any outstanding browser read.
EM_JS(void, demo_web_images, (s_demo_images *state, size_t limit), {
    const input = document.getElementById('image-file');
    let serial = 0;
    const select = async () => {
        const file = input.files[0];
        input.value = "";
        Module['canvas'].focus();
        if(!file){
            return;
        }

        const ticket = ++serial;
        if(file.size > limit){
            _demo_web_image(state, 0, limit + 1, 0);
            return;
        }

        let buffer;
        try {
            buffer = await file.arrayBuffer();
        } catch {
            buffer = null;
        }
        if(input.onchange !== select || ticket !== serial){
            return;
        }

        const bytes = buffer ? _malloc(file.size || 1) : 0;
        const name = stringToNewUTF8(file.name);
        try {
            if(bytes){
                HEAPU8.set(new Uint8Array(buffer), bytes);
            }
            _demo_web_image(state, bytes, file.size, name);
        } finally {
            _free(name);
            _free(bytes);
        }
    };
    input.onchange = state ? select : null;
})

/*========================================================================*/

EM_JS(void, demo_image_choose, (s_demo_images *state), {
    document.getElementById('image-file').click();
})
#elif !defined(W95_NO_IMAGE_FILES)

/*========================================================================*/

static void demo_image_choose(s_demo_images *state){
    demo_image_picker_open(&state->picker);

    if(!state->picker.open){
        snprintf(state->status, sizeof(state->status), "%s", state->picker.error);
    }
}
#endif

/*========================================================================*/

static void demo_image_preview(s_demo_images *state){
    const char *error = NULL;
    s_w95_bitmap result = {0};
    e_w95_image_format format = state->format ? W95_IMAGE_JPEG : W95_IMAGE_PNG;
    state->options.subsampling = (e_w95_jpeg_subsampling)state->sampling;
    w95_glfw_delete_texture(state->backend, state->preview.texture);
    state->preview = (s_w95_image){0};
    w95_image_buffer_free(&state->encoded);

    if(w95_image_encode(format, &state->source, &state->encoded, &state->options, &error) &&
       w95_image_decode(state->encoded.data, state->encoded.size, &result, NULL, &error)){
        state->preview = w95_glfw_image(state->backend, &result);
        w95_bitmap_free(&result);
        snprintf(state->status, sizeof(state->status), "%d x %d   |   %s   |   %zu bytes", state->source.width, state->source.height,
                 state->format ? "JPEG" : "PNG", state->encoded.size);
    }else{
        snprintf(state->status, sizeof(state->status), "%s", error);
    }
}

#ifdef __EMSCRIPTEN__

/*========================================================================*/

EM_JS(void, demo_download, (const uint8_t *bytes, size_t count, const char *name), {
    const link = document.createElement('a');
    link.download = UTF8ToString(name);
    link.href = URL.createObjectURL(new Blob([HEAPU8.slice(bytes, bytes + count)]));
    link.click();
    setTimeout(() => URL.revokeObjectURL(link.href), 1000);
})
#endif

/*========================================================================*/

static void demo_image_export(s_demo_images *state, const s_w95_image_buffer *buffer, const char *name){
#ifdef __EMSCRIPTEN__
    demo_download(buffer->data, buffer->size, name);
    snprintf(state->status, sizeof(state->status), "Download requested for %s", name);
#else
    FILE *file = fopen(name, "wbx");
    bool ok = file && fwrite(buffer->data, 1, buffer->size, file) == buffer->size;

    if(file && fclose(file)){
        ok = false;
    }

    snprintf(state->status, sizeof(state->status), ok ? "Saved %s" : "Could not create %s. Check permissions or move the existing file.", name);
#endif
}

/*========================================================================*/

static void demo_image_screenshot(s_demo_images *state){
    s_w95_bitmap frame = {0};
    s_w95_image_buffer png = {0};
    const char *error = NULL;
    state->capture = false;

    if(w95_glfw_capture(state->backend, &frame, NULL, &error) && w95_image_encode(W95_IMAGE_PNG, &frame, &png, NULL, &error)){
        demo_image_export(state, &png, "w95-screen.png");
    }else{
        snprintf(state->status, sizeof(state->status), "%s", error);
    }

    w95_image_buffer_free(&png);
    w95_bitmap_free(&frame);
}

/*========================================================================*/

static void demo_image_view(s_w95 *ctx, s_w95_image image){
    const s_w95_style *style = w95_style(ctx);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
    w95_label_ex(ctx, "", W95_CENTER, style->text, style->shadow, false);
    s_w95_rect area = w95_last_rect(ctx);

    if(image.texture && area.w > 4 && area.h > 4){
        double scale = fmin((area.w - 4.0) / image.width, (area.h - 4.0) / image.height);
        int width = (int)(image.width * scale + 0.5);
        int height = (int)(image.height * scale + 0.5);
        s_w95_rect bounds = {area.x + (area.w - width) / 2, area.y + (area.h - height) / 2, width, height};
        w95_picture(ctx, bounds, image.texture, 0, 0, 1, 1, 0xffffffffu);
    }

    w95_bevel(ctx, area, true);
}

/*========================================================================*/

static void demo_widget_images(s_w95 *ctx, s_demo_images *state){
    static const char *const formats[] = {"PNG", "JPEG"};
    static const char *const sampling[] = {"4:4:4", "4:2:2", "4:2:0"};
    if(!state->source.pixels){
        demo_image_replace(state, demo_image_sample(), "Sample landscape");
    }

#ifdef DEMO_IMAGE_PICKER
    if(demo_row_begin(ctx, "image source")){
        if(w95_button(ctx, "Load PNG/JPEG...")){
            demo_image_choose(state);
        }

        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.minimum = 0, .policy = W95_SIZE_EXPANDING}});
        w95_label(ctx, state->name);
        w95_end_container(ctx);
    }
#endif

    bool refresh = state->refresh;
    state->refresh = false;

    if(demo_field_begin(ctx, "Output format")){
        refresh |= w95_combo(ctx, "##format", formats, 2, &state->format);
        w95_end_container(ctx);
    }

    if(state->format){
        if(demo_field_begin(ctx, "JPEG quality")){
            refresh |= w95_stepper_int(ctx, "##quality", &state->options.jpeg_quality, 1, 100, 1);
            refresh |= w95_combo(ctx, "##sampling", sampling, 3, &state->sampling);
            w95_end_container(ctx);
        }
    }else if(demo_field_begin(ctx, "Compression")){
        refresh |= w95_stepper_int(ctx, "##compression", &state->options.png_level, 0, 9, 1);
        w95_end_container(ctx);
    }

    if(refresh && state->source.pixels){
        demo_image_preview(state);
    }

    if(demo_row_begin(ctx, "captions")){
        const s_w95_style *style = w95_style(ctx);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_label_ex(ctx, "Original", W95_CENTER, style->text, 0, false);
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
        w95_label_ex(ctx, "Decoded preview", W95_CENTER, style->text, 0, false);
        w95_end_container(ctx);
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.minimum = 64, .policy = W95_SIZE_EXPANDING}});

    if(w95_panel_begin(ctx, "comparison", 0)){
        w95_layout_box(ctx, W95_LAYOUT_HBOX);
        demo_image_view(ctx, state->original);
        demo_image_view(ctx, state->preview);
        w95_end_container(ctx);
    }

    if(demo_row_begin(ctx, "export")){
        if(w95_button(ctx, state->format ? "Save JPEG" : "Save PNG") && state->encoded.data){
            demo_image_export(state, &state->encoded, state->format ? "w95-image.jpg" : "w95-image.png");
        }

        if(w95_button(ctx, "Save screenshot as PNG")){
            state->capture = true;
        }

        w95_end_container(ctx);
    }

    w95_status(ctx, state->status);
}

/*========================================================================*/

static void demo_images_destroy(s_demo_images *state){
#ifdef __EMSCRIPTEN__
    demo_web_images(NULL, 0);
#elif !defined(W95_NO_IMAGE_FILES)
    demo_image_picker_destroy(&state->picker);
#endif
    demo_image_release(state);
}
#endif
