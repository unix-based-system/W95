//<----- compare the public frame API across revisions with the same workloads.
#define W95_IMPLEMENTATION
#include "../w95.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum{
    BENCH_ROWS = 1000000,
    BENCH_COLUMNS = 32,
    BENCH_GRAPH_SIDE = 64,
    BENCH_LINES = 100000,
    BENCH_BATCHES = 7,
    BENCH_FRAMES = 100,
    BENCH_WARMUP = 16,
    BENCH_SAMPLES = BENCH_BATCHES * BENCH_FRAMES
};

typedef enum{
    BENCH_TABLE,
    BENCH_SHEET,
    BENCH_GRID,
    BENCH_RESIZE,
    BENCH_NODES,
    BENCH_MDI,
    BENCH_TREE,
    BENCH_HIERARCHY,
    BENCH_CODE,
    BENCH_IDLE,
    BENCH_CONTROLS
} e_bench_case;

typedef struct{
    size_t calls;
    size_t bytes;
    size_t peak;
} s_bench_heap;

typedef union{
    size_t bytes;
    long double alignment;
    void *pointer;
} u_bench_allocation;

typedef struct{
    s_w95 *ctx;
    s_w95_column columns[BENCH_COLUMNS];
    s_w95_table_state table;
    s_w95_sheet *sheet;
    s_w95_sheet_view view;
    s_w95_nodes *nodes;
    s_w95_tree_node *tree;
    s_w95_hierarchy *hierarchy;
    s_w95_tree_view selection;
    s_w95_code *code;
    size_t cells;
} s_bench_ui;

/*========================================================================*/

static void bench_require(bool ok){
    if(!ok){
        fputs("UI benchmark failed\n", stderr);
        exit(EXIT_FAILURE);
    }
}

/*========================================================================*/

static void *bench_allocate(void *user, size_t bytes){
    s_bench_heap *heap = user;
    bench_require(bytes <= SIZE_MAX - sizeof(u_bench_allocation) && bytes <= SIZE_MAX - heap->bytes);
    u_bench_allocation *p = malloc(sizeof(*p) + bytes);
    bench_require(p != NULL);
    p->bytes = bytes;
    ++heap->calls;
    heap->bytes += bytes;

    if(heap->bytes > heap->peak){
        heap->peak = heap->bytes;
    }

    return p + 1;
}

/*========================================================================*/

static void bench_release(void *user, void *ptr){
    if(ptr){
        s_bench_heap *heap = user;
        u_bench_allocation *p = (u_bench_allocation *)ptr - 1;
        bench_require(heap->bytes >= p->bytes);
        heap->bytes -= p->bytes;
        free(p);
    }
}

/*========================================================================*/

static void bench_setup(s_bench_ui *ui, e_bench_case kind, s_w95_allocator allocator){
    ui->ctx = w95_create(&allocator);
    bench_require(ui->ctx != NULL);

    if(kind == BENCH_TABLE){
        ui->table = (s_w95_table_state){-1, -1, -1, false};

        for(int i = 0; i < BENCH_COLUMNS; ++i){
            ui->columns[i] = (s_w95_column){"Value", W95_COL_FIXED, 80, 0};
        }
    }else if(kind == BENCH_SHEET){
        ui->sheet = w95_sheet_create_ex(BENCH_ROWS, BENCH_COLUMNS, &allocator);
        bench_require(ui->sheet != NULL);

        for(int row = 0; row < 64; ++row){
            s_w95_sheet_value values[BENCH_COLUMNS];

            for(int col = 0; col < BENCH_COLUMNS; ++col){
                values[col] = (s_w95_sheet_value){.type = W95_SHEET_INTEGER, .integer = row * BENCH_COLUMNS + col};
            }

            bench_require(w95_sheet_set_range(ui->sheet, (s_w95_sheet_range){row, 0, row, BENCH_COLUMNS - 1}, values, BENCH_COLUMNS));
        }
    }else if(kind == BENCH_TREE || kind == BENCH_HIERARCHY){
        ui->tree = malloc(BENCH_LINES * sizeof(*ui->tree));
        bench_require(ui->tree != NULL);

        for(int i = 0; i < BENCH_LINES; ++i){
            int depth = i % 10 != 0;
            ui->tree[i] = (s_w95_tree_node){depth ? "Sensor" : "Module", depth, !depth};
        }

        if(kind == BENCH_HIERARCHY){
            ui->hierarchy = w95_hierarchy_create(ui->tree, BENCH_LINES, &allocator);
            bench_require(ui->hierarchy != NULL);
            ui->columns[0] = (s_w95_column){"Device", W95_COL_FIXED, 300, 0};
        }
    }else if(kind == BENCH_CODE){
        static const char line[] = "    double sample = sin(t * 0.1) + offset;\n";
        const size_t bytes = sizeof(line) - 1u;
        char *text = malloc(BENCH_LINES * bytes);
        bench_require(text != NULL);

        for(int i = 0; i < BENCH_LINES; ++i){
            memcpy(text + i * bytes, line, bytes);
        }

        text[BENCH_LINES * bytes - 1u] = 0;
        ui->code = w95_code_create(text, &allocator);
        free(text);
        bench_require(ui->code && w95_code_lines(ui->code) == BENCH_LINES);
    }else if(kind == BENCH_NODES){
        ui->nodes = w95_nodes_create(&allocator);
        bench_require(ui->nodes != NULL);

        for(int row = 0; row < BENCH_GRAPH_SIDE; ++row){
            for(int col = 0; col < BENCH_GRAPH_SIDE; ++col){
                s_w95_id id = 1u + (unsigned)(row * BENCH_GRAPH_SIDE + col);
                s_w95_node node = {.id = id, .title = "Device", .body = "48 kHz", .x = 20 + col * 200, .y = 20 + row * 120};
                bench_require(w95_nodes_set_node(ui->nodes, node));
                bench_require(w95_nodes_set_port(ui->nodes, (s_w95_port){.id = id * 2, .node = id, .label = "In"}));
                bench_require(w95_nodes_set_port(ui->nodes, (s_w95_port){.id = id * 2 + 1, .node = id, .label = "Out", .output = true}));

                if(col){
                    s_w95_link link = {.id = id, .from = id * 2 - 1, .to = id * 2, .kind = W95_LINK_BEZIER, .arrow = true};
                    bench_require(w95_nodes_set_link(ui->nodes, link));
                }
            }
        }
    }
}

/*========================================================================*/

static void bench_cell(s_w95 *ctx, int row, int column, void *user){
    s_bench_ui *ui = user;
    char value[24];
    snprintf(value, sizeof(value), "%d", row * BENCH_COLUMNS + column);
    w95_label(ctx, value);
    ++ui->cells;
}

/*========================================================================*/

static void bench_grid(s_w95 *ctx){
    bench_require(w95_layout_grid(ctx, 4));

    for(int panel = 0; panel < 16; ++panel){
        bench_require(w95_panel_begin(ctx, "Scope", 1));
        bench_require(w95_layout_grid(ctx, 8));

        for(int i = 0; i < 64; ++i){
            w95_label(ctx, "1.25");
        }

        w95_end_container(ctx);
    }
}

/*========================================================================*/

static void bench_mdi(s_w95 *ctx){
    for(int i = 0; i < 16; ++i){
        char title[32];
        snprintf(title, sizeof(title), "Measurements %d", i);
        s_w95_rect area = {10 + (i % 4) * 280, 10 + (i / 4) * 150, 360, 230};
        bench_require(w95_begin_window(ctx, title, area, NULL, W95_WINDOW_DEFAULT));
        w95_label(ctx, "Acquisition");
        w95_progress(ctx, (float)i / 16);
        w95_button(ctx, "Run");
        w95_end_window(ctx);
    }
}

/*========================================================================*/

static void bench_frame(s_bench_ui *ui, e_bench_case kind, int frame){
    s_w95 *ctx = ui->ctx;
    int width = kind == BENCH_RESIZE && frame % 2 ? 1120 : 1280;
    s_w95_input input = {.mx = 620, .my = 370, .time = (double)frame / 60};

    if(kind == BENCH_TABLE || kind == BENCH_SHEET || kind == BENCH_TREE || kind == BENCH_HIERARCHY || kind == BENCH_CODE){
        input.wheel_y = frame % 2 ? 1 : -1;
    }

    w95_begin_frame(ctx, width, 720, &input);

    switch(kind){
        case BENCH_TABLE: {
            unsigned flags = W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER | W95_TABLE_ROW_HEADER | W95_TABLE_HLINES | W95_TABLE_VLINES | W95_TABLE_STRIPED;
            ui->cells = 0;
            w95_table(ctx, "Source", ui->columns, BENCH_COLUMNS, BENCH_ROWS, 20, flags, &ui->table, bench_cell, ui);
            bench_require(ui->cells > 0 && ui->cells < 1000);
            break;
        }
        case BENCH_SHEET: {
            const s_w95_sheet_config config = {.row_height = 20, .column_width = 80, .frozen_rows = 1, .frozen_columns = 1, .flags = W95_SHEET_STRIPED};
            w95_sheet_view(ctx, "Ledger", ui->sheet, &ui->view, &config);
            break;
        }
        case BENCH_GRID:
        case BENCH_RESIZE:
            bench_grid(ctx);
            break;
        case BENCH_NODES:
            w95_node_editor(ctx, "Patch", ui->nodes);
            break;
        case BENCH_MDI:
            bench_mdi(ctx);
            break;
        case BENCH_TREE:
            w95_tree(ctx, "Devices", ui->tree, BENCH_LINES, &ui->selection.node);
            break;
        case BENCH_HIERARCHY:
            w95_tree_table(ctx, "Devices", ui->hierarchy, ui->columns, 1, 20, &ui->selection);
            break;
        case BENCH_CODE:
            w95_code_editor(ctx, "Source", ui->code, NULL);
            break;
        case BENCH_IDLE:
        case BENCH_CONTROLS:
            bench_require(w95_layout_grid(ctx, 5));

            for(int i = 0; i < 16; ++i){
                bool enabled = i % 2;
                float value = ((i * 7 + (kind == BENCH_IDLE ? 0 : frame)) % 100) / 100.0f;
                w95_label(ctx, "Acquisition");
                w95_checkbox(ctx, "Enabled", &enabled);
                w95_slider(ctx, "Gain", &value, 0, 1);
                w95_progress(ctx, value);
                w95_button(ctx, "Start");
            }

            break;
        default:
            bench_require(false);
    }

    w95_end_frame(ctx);
    bench_require(!w95_error(ctx) && w95_draw_data(ctx).command_count);
}

/*========================================================================*/

static int bench_compare(const void *left, const void *right){
    double a = *(const double *)left;
    double b = *(const double *)right;

    return (a > b) - (a < b);
}

/*========================================================================*/

static void bench_run(e_bench_case kind, const char *label, int theme){
    s_bench_ui ui = {0};
    s_bench_heap heap = {0};
    double times[BENCH_BATCHES];
    double samples[BENCH_SAMPLES];
    double total = 0;
    int frame = 0;
    bench_setup(&ui, kind, (s_w95_allocator){&heap, bench_allocate, bench_release});
    bench_require(w95_theme_apply(ui.ctx, theme));

    for(; frame < BENCH_WARMUP; ++frame){
        bench_frame(&ui, kind, frame);
    }

    size_t setup_calls = heap.calls;

    for(int batch = 0; batch < BENCH_BATCHES; ++batch){
        clock_t start = clock();
        clock_t previous = start;

        for(int i = 0; i < BENCH_FRAMES; ++i){
            bench_frame(&ui, kind, frame++);
            clock_t end = clock();
            bench_require(previous != (clock_t)-1 && end != (clock_t)-1 && end >= previous);
            samples[batch * BENCH_FRAMES + i] = 1000000.0 * (end - previous) / CLOCKS_PER_SEC;
            previous = end;
        }

        times[batch] = 1000000.0 * (previous - start) / CLOCKS_PER_SEC / BENCH_FRAMES;
        total += times[batch];
    }

    qsort(times, BENCH_BATCHES, sizeof(times[0]), bench_compare);
    qsort(samples, BENCH_SAMPLES, sizeof(samples[0]), bench_compare);
    s_w95_draw_data draw = w95_draw_data(ui.ctx);
    printf("%s,%.2f,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%.2f,%.2f,%.2f,%.2f\n", label, times[BENCH_BATCHES / 2],
        (unsigned long long)heap.bytes, (unsigned long long)heap.peak, (unsigned long long)setup_calls, (unsigned long long)(heap.calls - setup_calls),
        (unsigned long long)draw.command_count, (unsigned long long)draw.vertex_count, (unsigned long long)draw.index_count, (unsigned long long)ui.cells,
        total / BENCH_BATCHES, (samples[BENCH_SAMPLES / 2 - 1] + samples[BENCH_SAMPLES / 2]) * 0.5, samples[BENCH_SAMPLES * 95 / 100 - 1], samples[BENCH_SAMPLES * 99 / 100 - 1]);
    w95_code_destroy(ui.code);
    w95_hierarchy_destroy(ui.hierarchy);
    free(ui.tree);
    w95_sheet_destroy(ui.sheet);
    w95_nodes_destroy(ui.nodes);
    w95_destroy(ui.ctx);
    bench_require(!heap.bytes);
}

/*========================================================================*/

int main(void){
    static const char *const labels[] = {"table", "sheet", "grid", "resizing grid", "nodes", "mdi", "tree", "tree table", "code", "idle controls"};
    puts("case,cpu_us_per_frame,live_bytes,peak_bytes,setup_allocs,timed_allocs,commands,vertices,indices,table_cells,mean_us,p50_us,p95_us,p99_us");

    for(int kind = 0; kind < BENCH_CONTROLS; ++kind){
        bench_run((e_bench_case)kind, labels[kind], W95_THEME_CLASSIC);
    }

    for(int theme = 0; theme < W95_THEME_CUSTOM; ++theme){
        bench_run(BENCH_CONTROLS, w95_theme_name(NULL, theme), theme);
    }

    return 0;
}
