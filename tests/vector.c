#define W95_VECTOR
#define W95_SOFTWARE
#define W95_IMPLEMENTATION
#include "../w95.h"
#include <assert.h>

/*========================================================================*/

int main(void){
    s_w95 *source = w95_create(NULL);
    s_w95 *target = w95_create(NULL);
    s_w95_software *sw = w95_software_create(target);
    s_w95_transforms stack = {0};
    assert(source && target && sw);
    assert(!w95_affine_pop(&stack));
    assert(w95_affine_push(&stack, w95_affine_translate(10, 20)));
    assert(w95_affine_push(&stack, w95_affine_scale(2, 1)));
    assert(w95_affine_push(&stack, w95_affine_rotate(1.5707963267948966)));
    s_w95_point p = w95_affine_point(w95_affine_current(&stack), (s_w95_point){1, 2});
    assert(fabs(p.x - 6) < 1e-9 && p.y == 21);
    assert(w95_affine_pop(&stack));
    assert(!w95_affine_push(&stack, w95_affine_scale(NAN, 1)));
    static const s_w95_path_part path[] = {
        {W95_PATH_MOVE, {0, 0}, {0, 0}, {0, 0}},
        {W95_PATH_LINE, {20, 0}, {0, 0}, {0, 0}},
        {W95_PATH_QUADRATIC, {10, 20}, {20, 20}, {0, 0}},
        {W95_PATH_CUBIC, {0, 5}, {6, 20}, {0, 12}},
        {.verb = W95_PATH_CLOSE}
    };
    s_w95_brush ink = {.fill = 0xff0000ffu, .end = 0x0000ffffu, .finish.x = 20, .stroke = UINT32_MAX, .width = 2, .join = W95_JOIN_MITER};
    w95_begin_frame(source, 64, 64, NULL);
    assert(w95_path_draw(source, path, 5, w95_affine_current(&stack), ink));
    assert(!w95_path_draw(source, &path[1], 2, w95_affine_current(&stack), ink));
    w95_end_frame(source);
    s_w95_draw_data draw = w95_draw_data(source);
    assert(draw.vertex_count > 20);
    s_w95_point clip[32];
    int count = w95_rounded_clip((s_w95_rect){12, 20, 38, 19}, 5, clip);
    assert(count == 32);
    w95_begin_frame(target, 64, 64, NULL);
    assert(w95_draw_replay(target, draw, w95_affine_identity(), clip, count));
    assert(!w95_draw_replay(target, w95_draw_data(target), w95_affine_identity(), NULL, 0));
    w95_end_frame(target);
    uint8_t bytes[64][64][4] = {0};
    s_w95_framebuffer frame = {&bytes[0][0][0], 64, 64, 64 * 4, W95_FRAME_RGBA};
    assert(w95_software_render(sw, w95_draw_data(target), frame, NULL, false));
    assert(bytes[26][17][0] > bytes[26][17][2] && bytes[26][42][0] < bytes[26][42][2]);
    assert(!bytes[20][12][3] && !bytes[20][49][3] && bytes[23][24][3]);
    w95_software_destroy(sw);
    w95_destroy(target);
    w95_destroy(source);
    puts("vector drawing passed");

    return 0;
}
