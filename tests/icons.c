#define W95_IMPLEMENTATION
#include "../w95.h"
#include "layout_fixture.h"
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const s_w95_image picture = {17, 16, 8, 0, 0, 1, 1};

/*========================================================================*/

static void test_stock(s_w95 *ctx){
    size_t bytes = 4u * W95_ICON_ATLAS_WIDTH * W95_ICON_ATLAS_HEIGHT;
    uint8_t *atlas = malloc(bytes);
    assert(atlas && w95_icon_atlas(atlas) && !w95_icon_atlas(NULL));
    assert(!w95_stock_icon(ctx, W95_ICON_SAVE, 16, 1).texture);
    w95_bind_icon_atlas(ctx, 19);
    assert(!w95_stock_icon(ctx, W95_ICON_COUNT, 16, 1).texture);
    assert(!w95_stock_icon(ctx, W95_ICON_SAVE, 0, 1).texture);

    for(int icon = 0; icon < W95_ICON_COUNT; ++icon){
        for(int size = 16; size <= 32; size += 8){
            s_w95_image img = w95_stock_icon(ctx, (e_w95_stock_icon)icon, size, 1);
            int x = (int)lround(img.u0 * W95_ICON_ATLAS_WIDTH);
            int y = (int)lround(img.v0 * W95_ICON_ATLAS_HEIGHT);
            int visible = 0;
            assert(img.texture == 19 && img.width == size && img.height == size);
            assert(x >= 0 && y >= 0 && x + size <= W95_ICON_ATLAS_WIDTH && y + size <= W95_ICON_ATLAS_HEIGHT);
            assert(lround(img.u1 * W95_ICON_ATLAS_WIDTH) == x + size);
            assert(lround(img.v1 * W95_ICON_ATLAS_HEIGHT) == y + size);

            for(int j = 0; j < size; ++j){
                for(int i = 0; i < size; ++i){
                    visible += atlas[4 * ((y + j) * W95_ICON_ATLAS_WIDTH + x + i) + 3] != 0;
                }
            }

            assert(visible > 0 && (icon < W95_ICON_NEW || visible < size * size));
        }
    }

    free(atlas);
}

/*========================================================================*/

static s_w95_rect test_image_rect(s_w95 *ctx, s_w95_texture texture, bool linear){
    s_w95_draw_data draw = w95_draw_data(ctx);

    for(size_t i = 0; i < draw.command_count; ++i){
        const s_w95_command *cmd = &draw.commands[i];

        if(cmd->texture == texture){
            assert(cmd->linear == linear && cmd->count == 6);
            const s_w95_vertex *v = draw.vertices + draw.indices[cmd->first];
            assert(v[0].x >= cmd->clip.x && v[0].y >= cmd->clip.y);
            assert(v[2].x <= cmd->clip.x + cmd->clip.w && v[2].y <= cmd->clip.y + cmd->clip.h);

            return (s_w95_rect){(int)v[0].x, (int)v[0].y, (int)(v[2].x - v[0].x), (int)(v[2].y - v[0].y)};
        }
    }

    assert(false);
    return (s_w95_rect){0};
}

/*========================================================================*/

static s_w95_rect test_content(s_w95 *ctx, s_w95_rect r, const char *label, s_w95_content content){
    w95_begin_frame(ctx, 640, 480, NULL);
    w95_draw_content(ctx, r, label, content);
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return test_image_rect(ctx, content.image.texture, content.linear);
}

/*========================================================================*/

static void test_geometry(s_w95 *ctx){
    s_w95_content c = w95_content(picture);
    s_w95_rect area = {10, 10, 140, 50};
    c.scale = W95_ICON_FIXED;
    c.height = 10;
    c.spacing = 4;
    c.padding_x = 3;
    c.padding_y = 2;
    c.linear = true;
    c.tint = 0x11223344u;
    int width = w95_text_width(ctx, "Save");

    for(int pos = W95_ICON_BEFORE; pos <= W95_ICON_BELOW; ++pos){
        c.position = (e_w95_icon_position)pos;
        s_w95_rect m = w95_measure_content(ctx, "Save", c);
        s_w95_rect icon = test_content(ctx, area, "Save", c);
        assert(icon.w == 20 && icon.h == 10);
        const s_w95_vertex *v = w95_draw_data(ctx).vertices;
        assert(v->r == 0x11 && v->g == 0x22 && v->b == 0x33 && v->a == 0x44);

        if(pos == W95_ICON_BEFORE || pos == W95_ICON_AFTER){
            assert(m.w == width + 20 + 4 + 6 && m.h == W95_FONT_LINE + 4);
            assert(icon.x == area.x + (area.w - m.w) / 2 + 3 + (pos == W95_ICON_AFTER ? width + 4 : 0));
        }else{
            assert(m.w == (width > 20 ? width : 20) + 6 && m.h == 10 + 4 + W95_FONT_LINE + 4);
            assert(icon.y == area.y + (area.h - m.h) / 2 + 2 + (pos == W95_ICON_BELOW ? W95_FONT_LINE + 4 : 0));
        }
    }

    c.align = W95_RIGHT;
    c.valign = W95_BOTTOM;
    s_w95_rect image = test_content(ctx, area, NULL, c);
    assert(image.x == 127 && image.y == 48);

    c = w95_content(picture);
    c.scale = W95_ICON_FONT;
    image = test_content(ctx, area, "Save", c);
    assert(image.h == W95_FONT_LINE && image.w == W95_FONT_LINE * 2);
    c.scale = W95_ICON_NATIVE;
    c.factor = 3;
    c.integer_scale = true;
    c.max_height = 23;
    image = test_content(ctx, area, NULL, c);
    assert(image.h == 16 && image.w == 32);
    c.min_height = 21;
    image = test_content(ctx, area, NULL, c);
    assert(image.h == 23 && image.w == 46);

    c = w95_content(picture);
    c.scale = W95_ICON_FIT;
    image = test_content(ctx, (s_w95_rect){0, 0, width + 24, 50}, "Save", c);
    assert(image.w == 20 && image.h == 10);
    c.scale = W95_ICON_NATIVE;
    c.scale_together = true;
    image = test_content(ctx, (s_w95_rect){0, 0, 400, 30}, "Save", c);
    assert(image.w == 32 && image.h == 16);
    c.scale_together = false;
    c.overflow = W95_CONTENT_SHRINK;
    image = test_content(ctx, (s_w95_rect){0, 0, width + 8, 16}, "Save", c);
    assert(image.w < 16 && image.h < 8);
    assert(w95_font_size(ctx) == W95_FONT_LINE);

    c.overflow = W95_CONTENT_ELLIPSIS;
    c.position = W95_ICON_AFTER;
    int dots = w95_text_width(ctx, "...");
    image = test_content(ctx, (s_w95_rect){0, 0, 20 + dots, 24}, "éééééé", c);
    assert(image.x == dots + 4 && w95_draw_data(ctx).vertex_count == 16);

    c = w95_content(w95_stock_icon(ctx, W95_ICON_SAVE, 16, 1));
    assert(w95_set_pixel_scale(ctx, 1.5f));
    image = test_content(ctx, (s_w95_rect){0, 0, 80, 16}, NULL, c);
    const s_w95_vertex *v = w95_draw_data(ctx).vertices;
    assert(image.w == 16 && lround((v[2].u - v[0].u) * W95_ICON_ATLAS_WIDTH) == 24);
    assert(w95_set_pixel_scale(ctx, 1));
}

/*========================================================================*/

static void test_resize(s_w95 *ctx){
    s_w95_content c = w95_content(picture);

    for(int frame = 0; frame < 80; ++frame){
        int width = 128 + (frame * 13) % 87;
        int height = 28 + frame / 4;
        w95_begin_frame(ctx, width, height, NULL);
        assert(w95_layout_grid(ctx, 1));
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
        w95_content_button(ctx, "Save##command", c, W95_BUTTON_NORMAL);
        s_w95_rect r = w95_last_rect(ctx);
        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        s_w95_rect icon = test_image_rect(ctx, picture.texture, false);
        assert(icon.h == r.h - 6 && icon.w == icon.h * 2);
        assert(icon.x >= r.x + 3 && icon.y == r.y + 3 && icon.x + icon.w <= r.x + r.w - 3);
    }
}

/*========================================================================*/

static bool test_button_frame(s_w95 *ctx, s_w95_input input, bool *value, bool disabled){
    w95_begin_frame(ctx, 180, 90, &input);
    test_layout_fixture(ctx, (s_w95_rect){10, 10, 140, 30});
    w95_set_disabled(ctx, disabled);
    s_w95_content c = w95_content(picture);
    bool clicked = w95_content_toggle(ctx, "Save##toggle", c, value);
    w95_tooltip(ctx, "Save changes");
    w95_end_frame(ctx);
    assert(!w95_error(ctx));

    return clicked;
}

/*========================================================================*/

static void test_activation(s_w95 *ctx){
    bool value = false;
    assert(!test_button_frame(ctx, (s_w95_input){0}, &value, false));
    s_w95_id id = w95_last_widget_id(ctx);
    s_w95_rect icon = test_image_rect(ctx, picture.texture, false);
    assert(id && !value);

    for(int i = 0; i < 2; ++i){
        int x = icon.x + (i ? icon.w + 8 : 3);
        assert(!test_button_frame(ctx, (s_w95_input){.mx = x, .my = 20, .pressed = {true}, .down = {true}}, &value, false));
        assert(test_button_frame(ctx, (s_w95_input){.mx = x, .my = 20, .released = {true}}, &value, false));
        assert(value == (i == 0) && w95_focused_widget(ctx) == id);
    }

    assert(test_button_frame(ctx, (s_w95_input){.key = {[W95_KEY_SPACE] = true}}, &value, false));
    assert(value);
    assert(test_button_frame(ctx, (s_w95_input){.key = {[W95_KEY_ENTER] = true}}, &value, false));
    assert(!value);
    assert(!test_button_frame(ctx, (s_w95_input){.key = {[W95_KEY_SPACE] = true}}, &value, true));
    assert(!value);
}

/*========================================================================*/

static void test_shared_widgets(s_w95 *ctx){
    s_w95_content c = w95_content(picture);
    s_w95_tab tab = {.label = "Preview"};
    s_w95_column col = {.title = "Size"};
    int selected = 0;
    bool checked = false;
    bool open = true;
    const s_w95_rect area = {10, 10, 240, 100};

    for(int widget = 0; widget < 9; ++widget){
        w95_begin_frame(ctx, 600, 400, NULL);

        if(widget < 7){
            test_layout_fixture(ctx, area);
        }

        switch(widget){
            case 0:
                w95_content_checkbox(ctx, "Enabled", c, &checked);
                break;
            case 1:
                w95_content_radio(ctx, "Small", c, &selected, 0);
                break;
            case 2:
                w95_content_status(ctx, "Ready", c);
                break;
            case 3:
                if(w95_content_group_begin(ctx, "Preview", c)){
                    w95_group_end(ctx);
                }

                break;
            case 4:
                if(w95_content_tabs_begin(ctx, "Settings", &tab, 1, &selected, &c)){
                    w95_tabs_end(ctx);
                }

                break;
            case 5:
                w95_content_table(ctx, "Summary", &col, 1, 0, 24, W95_TABLE_HEADER, NULL, NULL, NULL, &c);
                break;
            case 6:
                w95_image_button(ctx, "Save##image", picture);
                break;
            case 7:
                if(w95_begin_window_image(ctx, "Document", area, &open, W95_WINDOW_DEFAULT, picture)){
                    w95_end_window(ctx);
                }

                break;
            case 8:
                w95_image_message_box(ctx, "Confirm", "Saved.", &open, picture);
                break;
        }

        w95_end_frame(ctx);
        assert(!w95_error(ctx));
        test_image_rect(ctx, picture.texture, false);
    }
}

/*========================================================================*/

static void test_glyph(s_w95 *ctx){
    s_w95_content c = w95_content((s_w95_image){0});
    c.glyph = "A";
    c.font = W95_FONT_EMBEDDED;
    c.tint = 0x112233ffu;
    c.text_color = 0xaabbccffu;
    c.text_scale = 1.5f;
    w95_begin_frame(ctx, 220, 100, NULL);
    w95_draw_content(ctx, (s_w95_rect){0, 0, 220, 40}, "B", c);
    w95_end_frame(ctx);
    s_w95_draw_data draw = w95_draw_data(ctx);
    assert(draw.vertex_count == 8);
    assert(draw.vertices[0].r == 0x11 && draw.vertices[4].r == 0xaa);
    assert(draw.vertices[0].y < draw.vertices[4].y);
    assert(w95_font_size(ctx) == W95_FONT_LINE && w95_font_current(ctx) == W95_FONT_EMBEDDED);
    assert(!w95_error(ctx));
}

/*========================================================================*/

static void test_invalid(s_w95 *ctx){
    s_w95_content c = w95_content(picture);
    s_w95_rect area = {0, 0, 48, 24};
    assert(!w95_content_button(NULL, "Button", c, W95_BUTTON_NORMAL));
    assert(!w95_content_button(ctx, "Button", c, W95_BUTTON_NORMAL));
    assert(!w95_content_group_begin(NULL, "Group", c));
    w95_content_label(ctx, "Outside the frame", c);
    w95_begin_frame(ctx, 200, 80, NULL);
    assert(!w95_content_button(ctx, NULL, c, W95_BUTTON_NORMAL));
    c.image.u1 = NAN;
    w95_draw_content(ctx, area, NULL, c);
    c.image = picture;
    c.image.height = -1;
    w95_draw_content(ctx, area, NULL, c);
    c.image = picture;
    c.padding_x = INT_MAX;
    w95_draw_content(ctx, area, NULL, c);
    w95_end_frame(ctx);
    assert(!w95_draw_data(ctx).vertex_count && !w95_error(ctx));

    char bad[512];
    memset(bad, 0x80, sizeof(bad) - 1);
    bad[sizeof(bad) - 1] = 0;
    c = w95_content(picture);
    c.overflow = W95_CONTENT_ELLIPSIS;
    c.scale = W95_ICON_NATIVE;
    test_content(ctx, area, bad, c);

    c.scale = W95_ICON_FIXED;
    c.width = INT_MAX;
    c.height = INT_MAX;
    c.spacing = INT_MAX;
    c.factor = INFINITY;
    c.text_scale = NAN;
    s_w95_rect icon = test_content(ctx, area, "Save", c);
    assert(icon.w == area.h && icon.h == area.h);
}

/*========================================================================*/

int main(void){
    s_w95 *ctx = w95_create(NULL);
    assert(ctx);
    test_stock(ctx);
    test_invalid(ctx);
    test_geometry(ctx);
    test_resize(ctx);
    test_activation(ctx);
    test_glyph(ctx);
    test_shared_widgets(ctx);
    w95_destroy(ctx);
    puts("icon and content tests passed");

    return 0;
}
