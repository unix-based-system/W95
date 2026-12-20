typedef struct{
    s_w95_hierarchy *tree;
    s_w95_tree_view view;
    s_w95_column columns[3];
    s_w95_check_item checks[4];
    s_w95_image folder_image;
    s_w95_image file_image;
    uint8_t selected_nodes;
    uint8_t selected_checks;
    int built[7];
    char notes[7][64];
    char virtual_label[64];
    int checklist_row;
    int virtual_row;
    int browser_node;
    bool multiple;
    bool variable;
} s_demo_widget_hierarchy;

/*========================================================================*/

static s_w95_item_cell demo_project_cell(int node, int column, void *user){
    s_demo_widget_hierarchy *g = user;

    if(column == 0){
        return (s_w95_item_cell){.image = w95_hierarchy_children(g->tree, node) ? g->folder_image : g->file_image};
    }
    if(column == 1){
        return (s_w95_item_cell){.check = g->built + node};
    }

    return (s_w95_item_cell){.edit = g->notes[node], .capacity = sizeof(g->notes[node]),
        .foreground = node == 4 ? 0x000000ffu : 0u, .background = node == 4 ? W95_COLOR_YELLOW : 0u};
}

/*========================================================================*/

static int demo_project_compare(int left, int right, int column, void *user){
    s_demo_widget_hierarchy *g = user;

    if(column == 1){
        return g->built[left] - g->built[right];
    }
    if(column == 2){
        return strcmp(g->notes[left], g->notes[right]);
    }

    return strcmp(w95_hierarchy_label(g->tree, left), w95_hierarchy_label(g->tree, right));
}

/*========================================================================*/

static void demo_widget_hierarchy_init(s_demo_widget_hierarchy *g){
    const s_w95_tree_node nodes[] = {{"Project", 0, true}, {"Source", 1, true}, {"main.c", 2, false}, {"draw.c", 2, false}, {"w95.h", 2, false}, {"Tests", 1, true}, {"views.c", 2, false}};
    static const unsigned row_flags[] = {0, 0, 0, 0, W95_ITEM_READ_ONLY, 0, W95_ITEM_DISABLED};
    *g = (s_demo_widget_hierarchy){
        .columns = {{"File", W95_COL_FIXED, 138, 0}, {"Build", W95_COL_FIXED, 48, 0}, {"Notes", W95_COL_WEIGHT, 1, 0}},
        .checks = {{"Compile", 1, 0}, {"Run tests", 2, W95_ITEM_THREE_STATE}, {"Package", 0, 0}, {"Deploy", 0, W95_ITEM_DISABLED}},
        .notes = {"Desktop app", "", "Entry point", "Renderer", "Public interface", "", "View tests"},
        .view = {.node = 2, .column = 0, .row_flags = row_flags, .cell = demo_project_cell, .compare = demo_project_compare, .user = g},
        .virtual_row = -1, .checklist_row = -1, .browser_node = 2, .selected_nodes = 4, .multiple = true
    };
    g->tree = w95_hierarchy_create(nodes, (int)(sizeof(nodes) / sizeof(nodes[0])), NULL);
}

/*========================================================================*/

static void demo_widget_hierarchy_destroy(s_demo_widget_hierarchy *g){
    w95_hierarchy_destroy(g->tree);
    g->tree = NULL;
}

/*========================================================================*/

static void demo_widget_project_tree(s_w95 *ctx, s_demo_widget_hierarchy *g){
    if(!g->tree){
        w95_label(ctx, "Project tree unavailable");
        return;
    }

    g->view.selection = g->multiple ? &g->selected_nodes : NULL;
    w95_tree_table(ctx, "Project files", g->tree, g->columns, 3, 21, &g->view);
}

/*========================================================================*/

static s_w95_icon demo_virtual_record(int index, void *user){
    s_demo_widget_hierarchy *g = user;
    snprintf(g->virtual_label, sizeof(g->virtual_label), "Build record %06d", index + 1);

    return (s_w95_icon){.label = g->virtual_label};
}

/*========================================================================*/

static int64_t demo_virtual_offset(int index, void *user){
    (void)user;

    return 17LL * index + 8LL * (index / 2);
}

/*========================================================================*/

static void demo_widget_hierarchy(s_w95 *ctx, s_demo_widget_hierarchy *g){
    w95_checkbox(ctx, "Multiple project selections", &g->multiple);
    demo_widget_project_tree(ctx, g);
    w95_label(ctx, "F2 edits notes. Click a heading to sort siblings.");
    w95_column_view(ctx, "Browse by folder", g->tree, 102, &g->browser_node);
    w95_checklist(ctx, "Build tasks", g->checks, 4, &g->checklist_row, &g->selected_checks);
    w95_checkbox(ctx, "Variable record heights", &g->variable);
    w95_virtual_list(ctx, "500,000 build records", 500000, 17, &g->virtual_row, NULL, demo_virtual_record, g->variable ? demo_virtual_offset : NULL, g);
}
