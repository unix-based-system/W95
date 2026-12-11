enum{
    DEMO_QUEUE_LENGTH = 8
};

typedef struct{
    const char *queue[DEMO_QUEUE_LENGTH];
    int example;
    int selected_task;
    int selected_log;
    int count;
    unsigned levels;
    bool follow;
    uint64_t revision;
    char query[80];
    char message[120];
} s_demo_widget_logs;

/*========================================================================*/

static void demo_widget_logs_init(s_demo_widget_logs *state){
    *state = (s_demo_widget_logs){
        .queue = {"Design notes", "Cover sheet", "Project budget", "Assembly drawing", "Parts list", "Purchase order", "Packing slip", "Job summary"},
        .selected_task = 0, .selected_log = -1, .count = 10000, .levels = W95_LOG_ALL, .follow = true
    };
}

/*========================================================================*/

static s_w95_log_entry demo_widget_log_entry(int index, void *user){
    static const char *const messages[] = {"Spooling document", "Document printed", "Paper tray running low", "Printer unavailable"};
    static const e_w95_log_level levels[] = {W95_LOG_DEBUG, W95_LOG_INFO, W95_LOG_WARNING, W95_LOG_ERROR};
    s_demo_widget_logs *state = user;
    int type = index % 4;
    snprintf(state->message, sizeof(state->message), "%06d   %s", index + 1, messages[type]);

    return (s_w95_log_entry){levels[type], state->message};
}

/*========================================================================*/

static void demo_widget_logs(s_w95 *ctx, s_demo_widget_logs *state){
    static const char *const examples[] = {"Print queue", "Event log"};
    if(demo_field_begin(ctx, "Widget")){
        w95_combo(ctx, "##log-example", examples, 2, &state->example);
        w95_end_container(ctx);
    }

    char status[120];

    if(!state->example){
        w95_label(ctx, "Drag a job onto another row, or move it with Ctrl+Up or Ctrl+Down.");
        s_w95_list_move move;

        if(w95_reorder_list(ctx, "print jobs", state->queue, DEMO_QUEUE_LENGTH, &state->selected_task, &move)){
            const char *job = state->queue[move.from];

            if(move.from < move.to){
                memmove(&state->queue[move.from], &state->queue[move.from + 1], (size_t)(move.to - move.from) * sizeof(job));
            }else{
                memmove(&state->queue[move.to + 1], &state->queue[move.to], (size_t)(move.from - move.to) * sizeof(job));
            }

            state->queue[move.to] = job;
        }

        snprintf(status, sizeof(status), "Job %d of %d   |   %s", state->selected_task + 1, DEMO_QUEUE_LENGTH, state->queue[state->selected_task]);
    }else{
        if(demo_field_begin(ctx, "Search messages")){
            w95_edit(ctx, "##log-search", state->query, sizeof(state->query), false);
            w95_end_container(ctx);
        }

        if(demo_row_begin(ctx, "log levels")){
            demo_widget_flag(ctx, "Debug", &state->levels, W95_LOG_DEBUG);

            demo_widget_flag(ctx, "Info", &state->levels, W95_LOG_INFO);

            demo_widget_flag(ctx, "Warning", &state->levels, W95_LOG_WARNING);

            demo_widget_flag(ctx, "Error", &state->levels, W95_LOG_ERROR);
            w95_end_container(ctx);
        }

        w95_checkbox(ctx, "Follow new entries", &state->follow);

        if(demo_row_begin(ctx, "log actions")){
            if(w95_button(ctx, "Append 100")){
                state->count += state->count < INT_MAX - 100 ? 100 : INT_MAX - state->count;
            }

            if(w95_button(ctx, "Clear log")){
                state->count = 0;
                ++state->revision;
            }

            w95_end_container(ctx);
        }

        s_w95_log_filter filter = {.levels = state->levels, .search = state->query, .follow = state->follow, .revision = state->revision};
        w95_log_view(ctx, "printer events", state->count, filter, &state->selected_log, demo_widget_log_entry, state);

        if(state->selected_log >= 0){
            snprintf(status, sizeof(status), "Entry %d of %d   |   Ctrl+C copies the message.", state->selected_log + 1, state->count);
        }else{
            snprintf(status, sizeof(status), "%d entries", state->count);
        }
    }

    w95_status(ctx, status);
}
