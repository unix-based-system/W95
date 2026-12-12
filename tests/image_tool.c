//<----- small conversion example used by the independent interoperability tests.
#define W95_IMPLEMENTATION
#include "../w95.h"

/*========================================================================*/

int main(int argc, char **argv){
    if(argc != 4 || (strcmp(argv[3], "jpeg") && strcmp(argv[3], "png"))){
        fprintf(stderr, "Usage: %s INPUT OUTPUT png|jpeg\n", argv[0]);
        return EXIT_FAILURE;
    }

    e_w95_image_format format = !strcmp(argv[3], "png") ? W95_IMAGE_PNG : W95_IMAGE_JPEG;
    s_w95_image_options options = w95_image_defaults();
    options.keep_16 = true;
    const char *error = NULL;
    s_w95_bitmap image = {0};
    bool ok = w95_image_load(argv[1], &image, &options, &error) && w95_image_save(argv[2], format, &image, &options, &error);
    w95_bitmap_free(&image);

    if(!ok){
        fprintf(stderr, "%s\n", error);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
