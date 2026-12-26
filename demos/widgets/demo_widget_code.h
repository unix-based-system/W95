typedef struct{
    s_w95_code *code;
    s_w95_code_options options;
} s_demo_widget_code;

/*========================================================================*/

static void demo_widget_code_init(s_demo_widget_code *g){
    static const char source[] =
        "#include <stdio.h>\n\n"
        "static int square(int x){\n"
        "    return x * x;\n"
        "}\n\n"
        "int main(void){\n"
        "    for(int i = 0; i < 10; ++i){\n"
        "        printf(\"%d squared = %d\\n\", i, square(i));\n"
        "    }\n\n"
        "    return 0;\n"
        "}\n";
    *g = (s_demo_widget_code){.code = w95_code_create(source, NULL), .options = {.flags = W95_CODE_DEFAULT, .tab_width = 4}};
    w95_code_mark(g->code, 2, W95_CODE_BOOKMARK, 0);
    w95_code_mark(g->code, 8, W95_CODE_ERROR, W95_COLOR_ORANGE);
}

/*========================================================================*/

static void demo_widget_code_destroy(s_demo_widget_code *g){
    w95_code_destroy(g->code);
    g->code = NULL;
}

/*========================================================================*/

static bool demo_code_document(s_w95 *ctx, s_demo_widget_code *g){
    if(!g->code){
        w95_label(ctx, "Unable to allocate the source document.");

        return false;
    }

    bool read_only = (g->options.flags & W95_CODE_READ_ONLY) != 0;

    if(demo_row_begin(ctx, "editor commands")){
        if(w95_button(ctx, "Find...")){
            w95_code_open_find(g->code, false);
        }

        w95_set_disabled(ctx, read_only);

        if(w95_button(ctx, "Replace...")){
            w95_code_open_find(g->code, true);
        }

        if(w95_button(ctx, "Undo")){
            w95_code_undo(g->code);
        }

        if(w95_button(ctx, "Redo")){
            w95_code_redo(g->code);
        }

        w95_set_disabled(ctx, false);
        w95_end_container(ctx);
    }

    w95_code_editor(ctx, "Source", g->code, &g->options);

    return true;
}

/*========================================================================*/

static void demo_widget_code(s_w95 *ctx, s_demo_widget_code *g){
    if(!demo_code_document(ctx, g)){
        return;
    }

    demo_widget_flag(ctx, "Wrap lines", &g->options.flags, W95_CODE_WRAP);
    demo_widget_flag(ctx, "Show whitespace", &g->options.flags, W95_CODE_WHITESPACE);
    demo_widget_flag(ctx, "Read only", &g->options.flags, W95_CODE_READ_ONLY);
    demo_widget_flag(ctx, "Line numbers", &g->options.flags, W95_CODE_LINES);
    demo_widget_flag(ctx, "Code folding", &g->options.flags, W95_CODE_FOLDING);
    demo_widget_flag(ctx, "Highlight matching brackets", &g->options.flags, W95_CODE_BRACKETS);
    demo_widget_flag(ctx, "Highlight current line", &g->options.flags, W95_CODE_CURRENT_LINE);
    demo_widget_flag(ctx, "Show caret position", &g->options.flags, W95_CODE_POSITION);
    demo_widget_flag(ctx, "Automatic indentation", &g->options.flags, W95_CODE_INDENT);
    demo_widget_flag(ctx, "Insert spaces for Tab", &g->options.flags, W95_CODE_SPACES);

    if(demo_field_begin(ctx, "Tab width")){
        w95_stepper_int(ctx, "##code tab width", &g->options.tab_width, 1, 32, 1);
        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void demo_widget_code_dialog(s_w95 *ctx, s_demo_widget_code *g){
    w95_code_find_dialog(ctx, "Search source", g->code, (g->options.flags & W95_CODE_READ_ONLY) != 0);
}
