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

static bool model_validate(void *user, size_t index, const u_w95_property *value){
    (void)user;

    return !index || value->integer % 2 == 0;
}

/*========================================================================*/

static void model_changed(void *user, size_t index){
    ++((s_model *)user)[index].live;
}

/*========================================================================*/

static void test_bindings(void){
    s_model models[2] = {{.value = 1}, {.value = 2}};
    s_w95_history *h = w95_history_create(4, NULL);
    s_w95_binding b = {
        .type = W95_PROP_INT, .data = &models[0].value, .stride = sizeof(s_model), .objects = 2,
        .bounded = true, .minimum = 0, .maximum = 10, .validate = model_validate, .user = models, .changed = model_changed
    };
    bool mixed;
    u_w95_property value;
    assert(w95_property_read(&b, &value, &mixed) && mixed && value.integer == 1);
    assert(!w95_property_write(&b, &(u_w95_property){.integer = 3}, h));
    assert(!w95_property_write(&b, &(u_w95_property){.integer = 12}, h));
    assert(models[0].value == 1 && !models[0].live);
    assert(w95_property_write(&b, &(u_w95_property){.integer = 4}, h));
    assert(models[0].value == 4 && models[1].value == 4 && models[1].live == 1);
    assert(w95_history_undo(h) && models[0].value == 1 && models[1].value == 2);
    assert(w95_history_redo(h) && models[0].live == 3);
    b.read_only = true;
    assert(!w95_property_write(&b, &(u_w95_property){.integer = 8}, h));
    char text[4] = "ok";
    b = (s_w95_binding){.type = W95_PROP_TEXT, .data = text, .capacity = sizeof(text)};
    assert(!w95_property_write(&b, &(u_w95_property){.text = "long"}, h));
    double matrix[4] = {0};
    b = (s_w95_binding){.type = W95_PROP_MATRIX, .data = matrix, .count = 4};
    assert(!w95_property_write(&b, &(u_w95_property){.elements = {1, NAN}}, h));
    assert(w95_property_write(&b, &(u_w95_property){.elements = {1, 2, 3, 4}}, h));
    assert(matrix[3] == 4 && w95_history_undo(h) && !matrix[0]);
    s_w95 *ctx = w95_create(NULL);
    bool expanded = false;
    bool enabled = false;
    int width = 110;
    s_w95_binding rows[] = {
        {.label = "Settings", .type = W95_PROP_GROUP, .expanded = &expanded},
        {.label = "Enabled", .key = "stable", .depth = 1, .type = W95_PROP_BOOL, .data = &enabled, .initial = &(u_w95_property){0}}
    };

    for(int i = 0; i < 4; ++i){
        s_w95_input in = {.mx = 132, .my = 34, .down = {i == 1}, .pressed = {i == 1}, .released = {i == 2}};
        w95_begin_frame(ctx, 420, 286, &in);
        w95_inspector(ctx, "test", rows, 2, &width, "enable", h);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
    }

    assert(enabled && !expanded && w95_history_undo(h) && !enabled);
    w95_destroy(ctx);
    w95_history_destroy(h);
}

/*========================================================================*/

int main(void){
    test_history();

    test_bindings();

    return 0;
}
