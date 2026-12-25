#define DEMO_NOTES_TITLE "Contact Notes"
#define DEMO_RESET_TITLE "Reset Contact"

typedef struct{
    char field[3][48];
    char notes[256];
    unsigned visits;
    bool phone;
    bool reverse;
    bool notes_open;
    bool focus_notes;
    bool reset_open;
} s_demo_focus;

/*========================================================================*/

static void demo_focus_reset(s_demo_focus *state){
    snprintf(state->field[0], sizeof(state->field[0]), "Alex Green");
    snprintf(state->field[1], sizeof(state->field[1]), "Northwind Design");
    snprintf(state->field[2], sizeof(state->field[2]), "555-0127");
    snprintf(state->notes, sizeof(state->notes), "Call after 10 am.");
}

/*========================================================================*/

static const char *demo_focus_window(const s_w95 *ctx){
    s_w95_id window = w95_focused_window(ctx);

    if(window == w95_window_id(WIDGETS_TITLE)){
        return WIDGETS_TITLE;
    }
    if(window == w95_window_id(DEMO_NOTES_TITLE)){
        return DEMO_NOTES_TITLE;
    }
    if(window == w95_window_id(DEMO_RESET_TITLE)){
        return DEMO_RESET_TITLE;
    }

    return window ? "Another window" : "None";
}

/*========================================================================*/

static bool demo_focus_button(s_w95 *ctx, const char *label, bool focusable){
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 120, .policy = W95_SIZE_EXPANDING}});
    w95_set_next_focusable(ctx, focusable);

    return w95_button(ctx, label);
}

/*========================================================================*/

static void demo_widget_focus(s_w95 *ctx, s_demo_focus *state){
    static const char *const labels[] = {"Name (Alt+N)", "Company", "Phone"};
    static const char *const order[] = {"Tab 1", "Tab 2", "Tab 3"};
    s_w95_id fields[3] = {0};
    int count = state->phone ? 3 : 2;
    w95_label(ctx, "Tab moves forward. Shift+Tab goes back. Ctrl+F6 switches windows.");

    if(w95_group_begin(ctx, "Contact")){
        for(int i = 0; i < 3; ++i){
            if(!demo_field_begin(ctx, labels[i])){
                continue;
            }

            int position = state->reverse ? count - 1 - i : i;
            w95_set_disabled(ctx, i >= count);

            if(i == 0){
                w95_set_next_mnemonic(ctx, W95_KEY_N);
            }

            //<----- the row scopes distinguish the three edits even when tab order changes.
            w95_set_next_tab_order(ctx, position - count);
            w95_edit(ctx, "##value", state->field[i], sizeof(state->field[i]), false);
            fields[i] = w95_last_widget_id(ctx);
            w95_set_disabled(ctx, false);

            w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 76, .policy = W95_SIZE_FIXED}});
            w95_status(ctx, i < count ? order[position] : "Skipped");
            w95_end_container(ctx);
        }

        if(demo_row_begin(ctx, "field options")){
            w95_checkbox(ctx, "Enable phone", &state->phone);
            w95_checkbox(ctx, "Reverse field order", &state->reverse);
            w95_end_container(ctx);
        }

        if(demo_row_begin(ctx, "focus commands")){
            if(demo_focus_button(ctx, "Focus first field", true)){
                w95_request_focus(ctx, fields[state->reverse ? count - 1 : 0]);
            }

            //<----- these mouse commands leave the focus history of the form intact.
            if(demo_focus_button(ctx, "Clear focus", false)){
                w95_clear_focus(ctx);
            }

            if(demo_focus_button(ctx, "Restore focus", false)){
                w95_restore_focus(ctx);
            }

            w95_end_container(ctx);
        }

        w95_group_end(ctx);
    }

    if(w95_group_begin(ctx, "Window focus")){
        w95_label(ctx, "Open the notes and switch windows to see which control keeps focus.");

        if(demo_row_begin(ctx, "contact commands")){
            if(demo_focus_button(ctx, "Open notes...", true)){
                state->notes_open = true;
                state->focus_notes = true;
                w95_window_raise(ctx, DEMO_NOTES_TITLE);
            }

            if(demo_focus_button(ctx, "Reset contact...", true)){
                state->reset_open = true;
            }

            w95_end_container(ctx);
        }

        w95_label(ctx, "Reset opens a modal dialog. Press Enter to reset or Esc to cancel.");
        w95_group_end(ctx);
    }

    if(w95_group_begin(ctx, "Input routing")){
        if(demo_field_begin(ctx, "Active window")){
            w95_status(ctx, demo_focus_window(ctx));
            w95_end_container(ctx);
        }

        if(demo_field_begin(ctx, "Focused field")){
            const char *field = "None";
            char visits[48];

            for(int i = 0; i < count; ++i){
                if(w95_widget_is_focused(ctx, fields[i])){
                    field = labels[i];
                }

                if(w95_focus_gained(ctx, fields[i])){
                    ++state->visits;
                }
            }

            snprintf(visits, sizeof(visits), "Field visits    %u", state->visits);
            w95_status(ctx, field);
            w95_status(ctx, visits);
            w95_end_container(ctx);
        }

        if(demo_field_begin(ctx, "Input state")){
            w95_status_light(ctx, "Keyboard in use", W95_LIGHT_GREEN, w95_wants_keyboard(ctx));
            w95_status_light(ctx, "Mouse in use", W95_LIGHT_GREEN, w95_wants_mouse(ctx));
            w95_status_light(ctx, "Mouse captured", W95_LIGHT_BLUE, w95_mouse_capture(ctx) != 0);
            w95_end_container(ctx);
        }

        w95_group_end(ctx);
    }
}

/*========================================================================*/

static void demo_focus_windows(s_w95 *ctx, s_demo_focus *state, s_w95_rect workspace){
    s_w95_rect initial = demo_window_initial(workspace, (s_w95_rect){workspace.x + workspace.w - 300, workspace.y + 104, 286, 187});

    if(w95_begin_window(ctx, DEMO_NOTES_TITLE, initial, &state->notes_open, W95_WINDOW_DEFAULT)){
        w95_label(ctx, "Use Ctrl+F6 to switch windows.");

        if(state->focus_notes){
            w95_focus_next(ctx);
            state->focus_notes = false;
        }

        w95_edit(ctx, "##notes", state->notes, sizeof(state->notes), true);

        if(w95_button(ctx, "Close")){
            state->notes_open = false;
        }

        w95_end_window(ctx);
    }

    if(w95_confirm_box(ctx, DEMO_RESET_TITLE, "Restore the sample contact and notes?", &state->reset_open) == W95_DIALOG_YES){
        demo_focus_reset(state);
    }
}
