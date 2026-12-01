typedef struct{
    bool frame;
    bool behavior;
    bool schedule;
    bool seconds;
    int width;
    int time;
    int duration;
} s_demo_widget_properties;

enum{
    PROP_FRAME,
    PROP_TITLE,
    PROP_BORDER,
    PROP_MINIMIZE,
    PROP_MAXIMIZE,
    PROP_CLOSE,
    PROP_BEHAVIOR,
    PROP_MOVE,
    PROP_RESIZE,
    PROP_SCROLL_X,
    PROP_SCROLL_Y,
    PROP_MODAL,
    PROP_SCHEDULE,
    PROP_SECONDS,
    PROP_TIME,
    PROP_DURATION,
    PROP_COUNT
};

static const struct{
    const char *label;
    unsigned flag;
} demo_properties_rows[PROP_COUNT] = {
    [PROP_FRAME] = {"Window frame", 0}, [PROP_TITLE] = {"Title bar", W95_WINDOW_TITLE},
    [PROP_BORDER] = {"Border", W95_WINDOW_BORDER}, [PROP_MINIMIZE] = {"Minimize button", W95_WINDOW_MINIMIZE},
    [PROP_MAXIMIZE] = {"Maximize button", W95_WINDOW_MAXIMIZE}, [PROP_CLOSE] = {"Close button", W95_WINDOW_CLOSE},
    [PROP_BEHAVIOR] = {"Window behavior", 0}, [PROP_MOVE] = {"Movable", W95_WINDOW_MOVE},
    [PROP_RESIZE] = {"Resizable", W95_WINDOW_RESIZE}, [PROP_SCROLL_X] = {"Horizontal scrolling", W95_WINDOW_SCROLL_X},
    [PROP_SCROLL_Y] = {"Vertical scrolling", W95_WINDOW_SCROLL_Y}, [PROP_MODAL] = {"Modal", W95_WINDOW_MODAL},
    [PROP_SCHEDULE] = {"Schedule", 0}, [PROP_SECONDS] = {"Show seconds", 0},
    [PROP_TIME] = {"Start time", 0}, [PROP_DURATION] = {"Duration", 0}
};

enum{
    DEMO_START_TIME = 9 * 3600,
    DEMO_DURATION = 90 * 60
};

typedef struct{
    s_demo_widget_properties *settings;
    unsigned *flags;
} s_demo_property_target;

/*========================================================================*/

static void demo_widget_properties_init(s_demo_widget_properties *state){
    *state = (s_demo_widget_properties){.frame = true, .schedule = true, .seconds = true, .width = 148, .time = DEMO_START_TIME, .duration = DEMO_DURATION};
}

/*========================================================================*/

static bool demo_property_value(s_w95 *ctx, int index, bool reset, void *user){
    s_demo_property_target *target = user;
    s_demo_widget_properties *s = target->settings;
    unsigned flag = demo_properties_rows[index].flag;

    if(flag){
        bool enabled = ((reset ? W95_WINDOW_DEFAULT : *target->flags) & flag) != 0;
        bool changed = w95_checkbox(ctx, "Enabled", &enabled);

        if(changed || reset){
            *target->flags = enabled ? *target->flags | flag : *target->flags & ~flag;
        }

        return changed || reset;
    }

    switch(index){
        case PROP_SECONDS:
            if(reset){
                s->seconds = true;
            }

            return w95_checkbox(ctx, "Show seconds", &s->seconds) || reset;
        case PROP_TIME:
            if(reset){
                s->time = DEMO_START_TIME;
            }

            return w95_time_field(ctx, "##clock", &s->time, s->seconds) || reset;
        case PROP_DURATION:
            if(reset){
                s->duration = DEMO_DURATION;
            }

            return w95_duration_field(ctx, "##duration", &s->duration, 0, 7 * 86400, s->seconds) || reset;
        default:
            return false;
    }
}

/*========================================================================*/

static void demo_widget_properties(s_w95 *ctx, s_demo_widget_properties *s, unsigned *window_flags, bool *sample_open){
    s_w95_property rows[PROP_COUNT];

    for(int i = 0; i < PROP_COUNT; ++i){
        rows[i] = (s_w95_property){.label = demo_properties_rows[i].label, .modified = ((*window_flags ^ W95_WINDOW_DEFAULT) & demo_properties_rows[i].flag) != 0};
    }

    rows[PROP_FRAME].expanded = &s->frame;
    rows[PROP_BEHAVIOR].expanded = &s->behavior;
    rows[PROP_SCHEDULE].expanded = &s->schedule;
    rows[PROP_SECONDS].modified = !s->seconds;
    rows[PROP_TIME].modified = s->time != DEMO_START_TIME;
    rows[PROP_DURATION].modified = s->duration != DEMO_DURATION;

    if(w95_button(ctx, "Open sample window")){
        *sample_open = true;
        w95_window_raise(ctx, SAMPLE_WINDOW_TITLE);
    }

    s_demo_property_target target = {s, window_flags};
    w95_property_inspector(ctx, "sample properties", rows, PROP_COUNT, 330, &s->width, demo_property_value, &target);
}
