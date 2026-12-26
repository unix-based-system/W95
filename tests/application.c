#define W95_IMPLEMENTATION
#define W95_DIAGNOSTICS
#include "../w95.h"
#include <assert.h>

typedef struct{
    int value;
    int released;
    bool fail;
    int live;
} s_model;

/*========================================================================*/

static void *model_alloc(void *user, size_t bytes){
    s_model *model = user;
    void *p = model->fail ? NULL : malloc(bytes);

    if(p){
        ++model->live;
    }

    return p;
}

/*========================================================================*/

static void model_free(void *user, void *memory){
    --((s_model *)user)->live;
    free(memory);
}

/*========================================================================*/

static void apply_change(void *user, bool redo){
    ((s_model *)user)->value += redo ? 1 : -1;
}

/*========================================================================*/

static void release_change(void *user){
    ++((s_model *)user)->released;
}

/*========================================================================*/

static void test_history(void){
    s_model m = {0};
    s_w95_allocator a = {&m, model_alloc, model_free};
    s_w95_history *h = w95_history_create(2, &a);
    assert(h && !w95_history_create(SIZE_MAX, NULL));
    assert(w95_history_begin(h, "Drag"));

    for(int i = 0; i <= 500; ++i){
        assert(w95_history_set(h, NULL, &m.value, &i, sizeof(i)));
    }

    assert(m.live == 2 && !w95_history_undo(h));
    assert(w95_history_push(h, NULL, apply_change, release_change, &m));
    assert(w95_history_end(h, true) && m.value == 501);
    assert(!strcmp(w95_history_description(h, 0), "Drag"));
    assert(w95_history_undo(h) && !m.value);
    assert(w95_history_redo(h) && m.value == 501);
    assert(w95_history_begin(h, "Cancel"));
    assert(w95_history_push(h, NULL, apply_change, release_change, &m));
    assert(w95_history_end(h, false) && m.value == 501 && m.released == 1);
    assert(w95_history_push(h, "One", apply_change, release_change, &m));
    assert(w95_history_push(h, "Two", apply_change, release_change, &m));
    assert(w95_history_count(h) == 2 && m.released == 2);
    assert(w95_history_undo(h) && w95_history_position(h) == 1);
    m.fail = true;
    assert(!w95_history_set(h, "Fail", &m.value, &(int){9}, sizeof(int)));
    assert(m.value == 502 && w95_history_redo(h));
    m.fail = false;
    assert(w95_history_undo(h));
    assert(w95_history_set(h, "Branch", &m.value, &(int){9}, sizeof(int)));
    assert(!w95_history_redo(h) && m.value == 9 && m.released == 3);
    w95_history_destroy(h);
    assert(m.live == 0 && m.released == 4);
}

/*========================================================================*/

int main(void){
    test_history();

    return 0;
}
