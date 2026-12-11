#ifndef W95_TEST_LAYOUT_FIXTURE_H
#define W95_TEST_LAYOUT_FIXTURE_H

#include <assert.h>

/*========================================================================*/

//<----- interaction recordings use known pointer locations. give their target a measured leaf
//<----- with the corresponding inset and fixed size, relative to the active client.
static inline void test_layout_fixture(s_w95 *ctx, s_w95_rect target){
    s_w95_layout_tree *tree = w95_layout_create(W95_LAYOUT_VBOX);
    s_w95_layout_hint hint = {
        .x = {.preferred = target.w, .policy = W95_SIZE_FIXED},
        .y = {.preferred = target.h, .policy = W95_SIZE_FIXED}
    };
    uint64_t item = w95_layout_add_widget(tree, (s_w95_cell){0}, hint);
    w95_layout_margins(tree, target.x, target.y, 0, 0);
    assert(item && w95_layout_bind(ctx, tree) && w95_layout_select(ctx, tree, item));
    w95_layout_destroy(tree);
}

#endif
