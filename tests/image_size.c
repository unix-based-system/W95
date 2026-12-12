//<----- isolated size measurement for the same in-memory transcoding task.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#ifdef SIZE_W95
#define W95_IMPLEMENTATION
#define W95_NO_IMAGE_FILES
#include "../w95.h"
#elif defined(SIZE_STB)
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#define STBI_WRITE_NO_STDIO
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

/*========================================================================*/

static void write_data(void *ctx, void *data, int count){
    fwrite(data, 1, (size_t)count, (FILE *)ctx);
}
#endif

/*========================================================================*/

int main(int argc, char **argv){
    uint8_t *input = malloc(4u * 1024u * 1024u);

    if(!input){
        return EXIT_FAILURE;
    }

    size_t size = fread(input, 1, 4u * 1024u * 1024u, stdin);
    bool png = argc > 1 && argv[1][0] == 'p';
    bool ok = false;

#ifdef SIZE_W95
    s_w95_bitmap image;
    s_w95_image_buffer output;

    if(w95_image_decode(input, size, &image, NULL, NULL)){
        if(w95_image_encode(png ? W95_IMAGE_PNG : W95_IMAGE_JPEG, &image, &output, NULL, NULL)){
            ok = fwrite(output.data, 1, output.size, stdout) == output.size;
            w95_image_buffer_free(&output);
        }

        w95_bitmap_free(&image);
    }
#elif defined(SIZE_STB)
    int w, h, n;
    uint8_t *pixels = stbi_load_from_memory(input, (int)size, &w, &h, &n, 0);

    if(pixels){
        ok = png ? stbi_write_png_to_func(write_data, stdout, w, h, n, pixels, w * n)
                 : stbi_write_jpg_to_func(write_data, stdout, w, h, n, pixels, 90);
        stbi_image_free(pixels);
    }
#else
    (void)png;
    ok = fwrite(input, 1, size, stdout) == size;
#endif

    free(input);
    return !ok;
}
