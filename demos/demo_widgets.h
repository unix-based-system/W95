//<----- non-plot examples used by the desktop demo.

/*========================================================================*/

static int demo_widget_clamp(int value, int minimum, int maximum){
    return value < minimum ? minimum : value > maximum ? maximum : value;
}

/*========================================================================*/

static bool demo_field_begin(s_w95 *ctx, const char *caption){
    if(!demo_row_begin(ctx, caption)){
        return false;
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.x = {.preferred = 112, .maximum = 112}});
    w95_label(ctx, caption);

    return true;
}

/*========================================================================*/

static void demo_widget_flag(s_w95 *ctx, const char *label, unsigned *flags, unsigned bit){
    bool checked = (*flags & bit) != 0u;

    if(w95_checkbox(ctx, label, &checked)){
        *flags ^= bit;
    }
}

static const struct{
    const char *menu_label;
    e_w95_light color;
} demo_light_colors[] = {
    {"&Red", W95_LIGHT_RED}, {"&Orange", W95_LIGHT_ORANGE}, {"&Yellow", W95_LIGHT_YELLOW},
    {"&Green", W95_LIGHT_GREEN}, {"&Blue", W95_LIGHT_BLUE}, {"&Indigo", W95_LIGHT_INDIGO}, {"&Violet", W95_LIGHT_VIOLET}
};

enum{
    DEMO_LIGHT_COUNT = sizeof(demo_light_colors) / sizeof(demo_light_colors[0])
};

/*========================================================================*/

static void demo_light_selector(s_w95 *ctx, e_w95_light *color, bool list){
    const char *names[DEMO_LIGHT_COUNT];
    int selected = -1;

    for(int i = 0; i < DEMO_LIGHT_COUNT; ++i){
        names[i] = demo_light_colors[i].menu_label + 1;

        if(demo_light_colors[i].color == *color){
            selected = i;
        }
    }

    if(list){
        w95_listbox(ctx, "##lens colors", names, DEMO_LIGHT_COUNT, &selected);
    }else{
        w95_combo(ctx, "##lens colors", names, DEMO_LIGHT_COUNT, &selected);
    }

    if(selected >= 0){
        *color = demo_light_colors[selected].color;
    }
}

#include "widgets/demo_widget_controls.h"
#include "widgets/demo_widget_data.h"
#include "widgets/demo_widget_tree.h"
#include "widgets/demo_widget_editors.h"
#include "widgets/demo_widget_meters.h"
#include "widgets/demo_widget_views.h"
#include "widgets/demo_widget_files.h"

#define WIDGETS_TITLE "Widget Gallery"
#define SAMPLE_WINDOW_TITLE "Sample Window"

#include "widgets/demo_widget_focus.h"
#include "widgets/demo_widget_properties.h"
#include "widgets/demo_widget_commands.h"
#include "widgets/demo_widget_logs.h"
#include "widgets/demo_widget_sheet.h"

#include "widgets/demo_widget_hierarchy.h"
#include "widgets/demo_widget_code.h"
#include "widgets/demo_widget_arrangement.h"
#include "widgets/demo_widget_extended.h"
#include "widgets/demo_widget_layouts.h"
#if !defined(W95_NO_TRUETYPE) || (!defined(W95_NO_IMAGES) && (defined(__EMSCRIPTEN__) || !defined(W95_NO_IMAGE_FILES)))
#include "demo_image_picker.h"
#endif
#include "widgets/demo_widget_images.h"
#ifndef W95_NO_TRUETYPE
#include "widgets/demo_widget_fonts.h"
#endif

enum{
    WIDGET_DISPLAY,
    WIDGET_BUTTONS,
    WIDGET_LAYOUT,
    WIDGET_INPUTS,
    WIDGET_LISTS,
    WIDGET_TABLES,
    WIDGET_MENUS,
    WIDGET_WINDOWS,
    WIDGET_FOCUS,
    WIDGET_NAVIGATION,
    WIDGET_EDITORS,
    WIDGET_METERS,
    WIDGET_VIEWS,
    WIDGET_FILES,
    WIDGET_PROPERTIES,
    WIDGET_COMMANDS,
    WIDGET_LOGS,
    WIDGET_SHEET,
    WIDGET_HIERARCHY,
    WIDGET_CODE,
    WIDGET_DOCK,
    WIDGET_SEARCH,
    WIDGET_CALENDAR,
    WIDGET_ORGANIZERS,
    WIDGET_DIALOGS,
    WIDGET_LAYOUTS,
#ifndef W95_NO_IMAGES
    WIDGET_IMAGES,
#endif
#ifndef W95_NO_TRUETYPE
    WIDGET_FONTS,
#endif
    WIDGET_FAMILY_COUNT
};

typedef struct{
    s_demo_widget_controls controls;
    s_demo_widget_data data;
    s_demo_focus focus;
    s_demo_widget_tree tree;
    s_demo_widget_editors editors;
    s_demo_widget_meters meters;
    s_demo_widget_views views;
    s_demo_widget_files files;
    s_demo_widget_properties properties;
    s_demo_widget_commands commands;
    s_demo_widget_logs logs;
    s_demo_sheet sheet;
    s_demo_widget_hierarchy hierarchy;
    s_demo_widget_code code;
    s_demo_widget_arrangement arrangement;
    s_demo_extended extended;
    s_demo_layouts layouts;
#ifndef W95_NO_IMAGES
    s_demo_images images;
#endif
#ifndef W95_NO_TRUETYPE
    s_demo_fonts fonts;
#endif
    bool open;
    bool sample_open;
    bool message_open;
    bool confirm_open;
    bool command_enabled;
    bool light_on;
    e_w95_light light_color;
    e_w95_dialog_result light_choice;
    unsigned window_flags;
    int page;
    char message[128];
} s_demo_widgets;

/*========================================================================*/

static void demo_widgets_init(s_demo_widgets *g){
    *g = (s_demo_widgets){.command_enabled = true, .light_on = true, .window_flags = W95_WINDOW_DEFAULT, .message = "Your changes have been saved."};
    g->layouts = (s_demo_layouts){.name = "Signal preview", .split = 275, .columns = {{"Channel", W95_COL_WEIGHT, 2, 0}, {"Gain", W95_COL_WEIGHT, 1, 0}}, .table = {.selected_row = -1}};
    demo_widget_controls_init(&g->controls);
    demo_widget_data_init(&g->data);
    demo_focus_reset(&g->focus);
    demo_widget_tree_init(&g->tree);
    demo_widget_editors_init(&g->editors);
    demo_widget_meters_init(&g->meters);
    demo_widget_views_init(&g->views);
    demo_widget_files_init(&g->files);
    demo_widget_properties_init(&g->properties);
    demo_widget_commands_init(&g->commands);
    demo_widget_logs_init(&g->logs);
    demo_widget_hierarchy_init(&g->hierarchy);
    demo_widget_code_init(&g->code);
    demo_extended_init(&g->extended);
}

/*========================================================================*/

static void demo_widget_menus(s_w95 *ctx, s_demo_widgets *g){
    enum{
        SHOW_MESSAGE = 1,
        TOGGLE_LIGHT,
        FIRST_LIGHT_COLOR
    };

    s_w95_menu colors[DEMO_LIGHT_COUNT];

    for(int i = 0; i < DEMO_LIGHT_COUNT; ++i){
        colors[i] = (s_w95_menu){.label = demo_light_colors[i].menu_label, .command = FIRST_LIGHT_COLOR + i,
                                 .flags = g->light_color == demo_light_colors[i].color ? W95_MENU_CHECKED : 0u};
    }

    const s_w95_menu items[] = {
        {.label = "Show &message...", .command = SHOW_MESSAGE, .flags = g->command_enabled ? 0u : W95_MENU_DISABLED},
        {.flags = W95_MENU_SEPARATOR},
        {.label = "Light &on", .command = TOGGLE_LIGHT, .flags = g->light_on ? W95_MENU_CHECKED : 0u},
        {.label = "Light &color", .children = colors, .count = DEMO_LIGHT_COUNT}
    };
    const s_w95_menu menu = {.label = "&Sample", .children = items, .count = 4};
    const s_w95_style *style = w95_style(ctx);
    w95_label(ctx, "Message box text");
    w95_edit(ctx, "##message text", g->message, sizeof(g->message), false);
    w95_checkbox(ctx, "Enable the Show message command", &g->command_enabled);
    w95_separator(ctx);
    w95_label(ctx, "Menu bar");
    int command = w95_menu_bar(ctx, &menu, 1);
    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = style->control_h + 8, .policy = W95_SIZE_FIXED}});
    w95_label_ex(ctx, "Right-click here for light commands", W95_CENTER, style->text, style->field, false);
    s_w95_rect target = w95_last_rect(ctx);
    int context_command = w95_context_menu(ctx, "##light commands", target, items, 4);

    if(context_command){
        command = context_command;
    }

    switch(command){
        case SHOW_MESSAGE:
            g->message_open = true;
            break;
        case TOGGLE_LIGHT:
            g->light_on = !g->light_on;
            break;
        default:
            if(command >= FIRST_LIGHT_COLOR && command < FIRST_LIGHT_COLOR + DEMO_LIGHT_COUNT){
                g->light_color = demo_light_colors[command - FIRST_LIGHT_COLOR].color;
            }

            break;
    }

    w95_status_light(ctx, "Sample light", g->light_color, g->light_on);
    s_w95_id popup = w95_id(ctx, "light settings popup");
    if(w95_button(ctx, "Light settings...")){
        w95_popup_open(ctx, popup);
    }

    s_w95_rect anchor = w95_last_rect(ctx);
    s_w95_rect panel;
    int list_height = 4 + DEMO_LIGHT_COUNT * style->row_h;
    int popup_height = 2 * style->padding + 2 * style->control_h + W95_FONT_LINE + 1 + list_height + 3 * style->spacing;

    if(w95_popup_begin(ctx, popup, anchor, anchor.w, popup_height, &panel)){
        w95_fill(ctx, panel, style->face);
        w95_bevel(ctx, panel, false);

        if(w95_popup_client_begin(ctx, "light settings", style->padding)){
            w95_checkbox(ctx, "Light on", &g->light_on);
            w95_label(ctx, "Lens color");
            w95_layout_next_hint(ctx, (s_w95_layout_hint){.y.policy = W95_SIZE_EXPANDING});
            demo_light_selector(ctx, &g->light_color, true);

            if(w95_button(ctx, "Done")){
                w95_popup_close(ctx);
            }

            w95_end_container(ctx);
        }

        w95_popup_end(ctx);
    }

    w95_separator(ctx);

    if(w95_button(ctx, "Confirm light state...")){
        g->confirm_open = true;
    }

    switch(g->light_choice){
        case W95_DIALOG_YES:
            w95_status(ctx, "Yes selected. The light was switched on.");
            break;
        case W95_DIALOG_NO:
            w95_status(ctx, "No selected. The light was switched off.");
            break;
        case W95_DIALOG_CANCEL:
            w95_status(ctx, "Cancelled. The light kept its previous state.");
            break;
        case W95_DIALOG_NONE:
            break;
    }
}

/*========================================================================*/

static void demo_widget_window_settings(s_w95 *ctx, s_demo_widgets *g){
    static const struct{
        const char *label;
        unsigned flag;
    } options[] = {
        {"Title bar", W95_WINDOW_TITLE}, {"Border", W95_WINDOW_BORDER},
        {"Movable", W95_WINDOW_MOVE}, {"Resizable", W95_WINDOW_RESIZE},
        {"Minimize button", W95_WINDOW_MINIMIZE}, {"Maximize button", W95_WINDOW_MAXIMIZE},
        {"Close button", W95_WINDOW_CLOSE}, {"Modal", W95_WINDOW_MODAL},
        {"Horizontal scrollbar", W95_WINDOW_SCROLL_X}, {"Vertical scrollbar", W95_WINDOW_SCROLL_Y}
    };

    w95_label(ctx, "Sample window properties");

    if(w95_panel_begin(ctx, "window flags", 0)){
        w95_layout_grid(ctx, w95_client_rect(ctx).w >= 270 ? 2 : 1);

        for(size_t i = 0; i < sizeof(options) / sizeof(options[0]); ++i){
            demo_widget_flag(ctx, options[i].label, &g->window_flags, options[i].flag);
        }

        w95_end_container(ctx);
    }

    w95_separator(ctx);

    if(w95_button(ctx, "Open sample window")){
        g->sample_open = true;
        w95_window_raise(ctx, SAMPLE_WINDOW_TITLE);
    }
}

/*========================================================================*/

static void demo_widgets(s_w95 *ctx, s_demo_widgets *g, s_w95_rect workspace, s_w95_image image){
    static const char *const families[WIDGET_FAMILY_COUNT] = {"Display", "Buttons and choices", "Layout", "Inputs and ranges", "Lists", "Tables", "Menus and dialogs", "Windows", "Focus management", "Trees and splitters", "Combos, commands and dates", "Range and level meters", "Scroll panels and icons", "Open and save files", "Properties and time", "Toolbars and paths", "Reordering and logs", "Spreadsheet", "Hierarchies and virtual lists", "Source editor", "Docked workspace", "Search and completion", "Calendar", "Toolbox and commands", "Standard dialogs", "Hierarchical layouts",
#ifndef W95_NO_IMAGES
        "PNG and JPEG",
#endif
#ifndef W95_NO_TRUETYPE
        "Fonts and Icons",
#endif
    };
    int preferred_width = g->page == WIDGET_DOCK ? 860 : 570;
    int width = workspace.w < preferred_width ? workspace.w : preferred_width;
    int height = workspace.h < 536 ? workspace.h : 536;
    s_w95_rect initial = {workspace.x + (workspace.w - width) / 2, workspace.y + (workspace.h - height) / 2, width, height};

    if(w95_begin_window(ctx, WIDGETS_TITLE, initial, &g->open, W95_WINDOW_DEFAULT)){
        if(demo_field_begin(ctx, "Widget family")){
            w95_combo(ctx, "##widget family", families, (int)(sizeof(families) / sizeof(families[0])), &g->page);
            w95_end_container(ctx);
        }

        w95_separator(ctx);

        if(w95_push_id(ctx, families[g->page])){
            switch(g->page){
                case WIDGET_DISPLAY:
                    demo_widget_display(ctx, &g->controls, image);
                    break;
                case WIDGET_BUTTONS:
                    demo_widget_buttons(ctx, &g->controls, image);
                    break;
                case WIDGET_LAYOUT:
                    demo_widget_layout(ctx, &g->controls);
                    break;
                case WIDGET_INPUTS:
                    demo_widget_inputs(ctx, &g->data);
                    break;
                case WIDGET_LISTS:
                    demo_widget_lists(ctx, &g->data);
                    break;
                case WIDGET_TABLES:
                    demo_widget_table(ctx, &g->data);
                    break;
                case WIDGET_MENUS:
                    demo_widget_menus(ctx, g);
                    break;
                case WIDGET_WINDOWS:
                    demo_widget_window_settings(ctx, g);
                    break;
                case WIDGET_FOCUS:
                    demo_widget_focus(ctx, &g->focus);
                    break;
                case WIDGET_NAVIGATION:
                    demo_widget_tree(ctx, &g->tree);
                    break;
                case WIDGET_EDITORS:
                    demo_widget_editors(ctx, &g->editors);
                    break;
                case WIDGET_METERS:
                    demo_widget_meters(ctx, &g->meters);
                    break;
                case WIDGET_VIEWS:
                    demo_widget_views(ctx, &g->views, image);
                    break;
                case WIDGET_FILES:
                    demo_widget_files(ctx, &g->files);
                    break;
                case WIDGET_PROPERTIES:
                    demo_widget_properties(ctx, &g->properties, &g->window_flags, &g->sample_open);
                    break;
                case WIDGET_COMMANDS:
                    demo_widget_command_bars(ctx, &g->commands, image);
                    break;
                case WIDGET_SHEET:
                    demo_widget_sheet(ctx, &g->sheet, image);
                    break;
                case WIDGET_HIERARCHY:
                    demo_widget_hierarchy(ctx, &g->hierarchy);
                    break;
                case WIDGET_CODE:
                    demo_widget_code(ctx, &g->code);
                    break;
                case WIDGET_LAYOUTS:
                    demo_widget_layouts(ctx, &g->layouts);
                    break;
#ifndef W95_NO_IMAGES
                case WIDGET_IMAGES:
                    demo_widget_images(ctx, &g->images);
                    break;
#endif
#ifndef W95_NO_TRUETYPE
                case WIDGET_FONTS:
                    demo_widget_fonts(ctx, &g->fonts);
                    break;
#endif
                case WIDGET_DOCK:
                    demo_widget_arrangement(ctx, &g->arrangement, &g->hierarchy, &g->code);
                    break;
                case WIDGET_SEARCH:
                    demo_extended_search(ctx, &g->extended, image);
                    break;
                case WIDGET_CALENDAR:
                    demo_extended_calendar(ctx, &g->extended);
                    break;
                case WIDGET_ORGANIZERS:
                    demo_extended_organizers(ctx, &g->extended, image);
                    break;
                case WIDGET_DIALOGS:
                    demo_extended_dialogs(ctx, &g->extended);
                    break;
                case WIDGET_LOGS:
                    demo_widget_logs(ctx, &g->logs);
                    break;
            }

            w95_pop_id(ctx);
        }

        w95_end_window(ctx);
    }

    if(g->open && g->page == WIDGET_FOCUS){
        demo_focus_windows(ctx, &g->focus, workspace);
    }else{
        g->focus.notes_open = false;
        g->focus.reset_open = false;
    }

    if(!g->open){
        g->sample_open = false;
        g->message_open = false;
        g->confirm_open = false;
        return;
    }

    if(g->page == WIDGET_DOCK){
        demo_widget_arrangement_floats(ctx, &g->arrangement, &g->hierarchy, &g->code);
    }

    demo_widget_code_dialog(ctx, &g->code);
    demo_extended_dialog_windows(ctx, &g->extended, &g->files);
    s_w95_rect sample = demo_window_initial(workspace, (s_w95_rect){initial.x + width / 2, initial.y + height / 3, 250, 140});

    if(w95_begin_window(ctx, SAMPLE_WINDOW_TITLE, sample, &g->sample_open, g->window_flags)){
        s_w95_rect client = w95_window_client(ctx);
        char size[64];
        snprintf(size, sizeof(size), "Client size: %d x %d pixels", client.w, client.h);
        w95_label(ctx, size);

        if(w95_button(ctx, "Dismiss")){
            g->sample_open = false;
        }

        w95_layout_spacer(ctx, (s_w95_layout_hint){.y = {.minimum = 70, .policy = W95_SIZE_EXPANDING}});
        w95_label(ctx, "End of content");
        w95_end_window(ctx);
    }

    w95_message_box(ctx, "Sample Message", g->message, &g->message_open);
    e_w95_dialog_result choice = w95_confirm_box(ctx, "Sample Confirmation", "Turn on the sample light?", &g->confirm_open);

    if(choice != W95_DIALOG_NONE){
        g->light_choice = choice;

        if(choice != W95_DIALOG_CANCEL){
            g->light_on = choice == W95_DIALOG_YES;
        }
    }
}
