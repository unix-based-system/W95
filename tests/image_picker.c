#include "../w95.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../demos/demo_image_picker.h"

#ifdef _WIN32
#include <direct.h>
#endif

/*========================================================================*/

static const char *image_picker_frame(s_w95 *ctx, s_demo_image_picker *picker, s_w95_input input){
    w95_begin_frame(ctx, 600, 450, &input);
    const char *path = demo_image_picker_dialog(ctx, picker, (s_w95_image){0}, (s_w95_image){0});
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return path;
}

/*========================================================================*/

void test_image_picker(const char *scratch){
    s_demo_image_picker picker = {0};
    s_w95 *ctx = w95_create(NULL);
    char before[DEMO_IMAGE_PATH], after[DEMO_IMAGE_PATH];
    assert(ctx && getcwd(before, sizeof(before)));
    int length = snprintf(picker.path, sizeof(picker.path), "%s.picker", scratch);
    assert(length > 0 && length < DEMO_IMAGE_PATH - 1);

#ifdef _WIN32
    assert(!_mkdir(picker.path));
#else
    assert(!mkdir(picker.path, 0700));
#endif
    strcat(picker.path, "/");

    const char *names[] = {"first image.JpEg", "second.PNG", "third.jpg", "skip.txt"};
    uint8_t rgb[] = {50, 100, 150};
    s_w95_bitmap pixel = {.pixels = rgb, .width = 1, .height = 1, .channels = 3, .depth = 8, .stride = 3, .size = 3};
    char path[DEMO_IMAGE_PATH];

    for(int i = 0; i < 4; ++i){
        assert(demo_image_join(path, picker.path, names[i], false));
        assert(w95_image_save(path, i == 1 ? W95_IMAGE_PNG : W95_IMAGE_JPEG, &pixel, NULL, NULL));
    }

    for(int i = 0; i < 3; ++i){
        demo_image_picker_open(&picker);
        assert(picker.open && picker.count == 3 && !strcmp(picker.names[i], names[i]));
        assert(!image_picker_frame(ctx, &picker, (s_w95_input){0}));
        strcpy(picker.name, picker.names[i]);

        const char *choice = image_picker_frame(ctx, &picker, (s_w95_input){.key = {[W95_KEY_ENTER] = true}});
        assert(choice && !picker.open && !picker.entries);
        assert(demo_image_join(path, picker.path, names[i], false) && !strcmp(path, choice));
        s_w95_image_info info;
        assert(w95_image_probe_file(choice, &info, NULL, NULL));
        assert(info.format == (i == 1 ? W95_IMAGE_PNG : W95_IMAGE_JPEG));
    }

    demo_image_picker_open(&picker);
    assert(!image_picker_frame(ctx, &picker, (s_w95_input){0}));
    assert(!image_picker_frame(ctx, &picker, (s_w95_input){.key = {[W95_KEY_ESCAPE] = true}}));
    assert(!picker.open && !picker.entries);
    assert(getcwd(after, sizeof(after)) && !strcmp(before, after));

    for(int i = 0; i < 4; ++i){
        assert(demo_image_join(path, picker.path, names[i], false) && !remove(path));
    }

    picker.path[length] = 0;
    assert(!rmdir(picker.path));
    demo_image_picker_destroy(&picker);
    w95_destroy(ctx);
}
