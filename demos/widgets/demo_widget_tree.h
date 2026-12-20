typedef struct{
    s_w95_tree_node nodes[9];
    int selected;
    int width;
    int height;
    bool stacked;
} s_demo_widget_tree;

/*========================================================================*/

static void demo_widget_tree_init(s_demo_widget_tree *g){
    *g = (s_demo_widget_tree){
        .nodes = {{"Desktop", 0, true}, {"My Computer", 1, true}, {"Local Disk (C:)", 2, true},
                  {"Documents", 3, false}, {"Program Files", 3, false}, {"Control Panel", 2, false},
                  {"Network", 1, false}, {"Workgroup", 2, false}, {"Recycle Bin", 1, false}},
        .selected = 2, .width = 210, .height = 135
    };
}

/*========================================================================*/

static void demo_widget_tree(s_w95 *ctx, s_demo_widget_tree *g){
    int count = (int)(sizeof(g->nodes) / sizeof(g->nodes[0]));
    w95_checkbox(ctx, "Stack panes vertically", &g->stacked);
    bool expand = w95_button(ctx, "Expand all");

    bool collapse = w95_button(ctx, "Collapse all");

    if(expand || collapse){
        for(int i = 0; i + 1 < count; ++i){
            if(g->nodes[i + 1].depth > g->nodes[i].depth){
                g->nodes[i].expanded = expand;
            }
        }
    }

    s_w95_split_region tree, details;
    w95_splitter(ctx, "##tree divider", !g->stacked, g->stacked ? &g->height : &g->width, g->stacked ? 50 : 96, 56, &tree, &details);

    if(w95_split_region_begin(ctx, "folders pane", tree, 0)){
        w95_layout_next_hint(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING});
        w95_tree(ctx, "folders", g->nodes, count, &g->selected);
        w95_end_container(ctx);
    }

    if(w95_split_region_begin(ctx, "selection pane", details, w95_style(ctx)->padding)){
        const s_w95_tree_node *node = &g->nodes[g->selected];
        w95_label(ctx, "Selected item");
        w95_value_label(ctx, node->label, W95_LEFT, w95_style(ctx)->text, 2);
        w95_separator(ctx);
        char info[64];
        snprintf(info, sizeof(info), "Depth %d", node->depth);
        w95_label(ctx, info);

        if(g->selected + 1 < count && g->nodes[g->selected + 1].depth > node->depth){
            w95_checkbox(ctx, "Expanded", &g->nodes[g->selected].expanded);
        }

        w95_end_container(ctx);
    }
}
