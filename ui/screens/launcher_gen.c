/**
 * @file launcher_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "launcher_gen.h"
#include "../ui.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void launcher_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void launcher_lv_label_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * launcher_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "launcher_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_screen, 0);
        lv_obj_t * status_bar_0 = status_bar_create(lv_obj_0);
        lv_obj_set_x(status_bar_0, 0);
        lv_obj_set_y(status_bar_0, 8);

        lv_obj_t * timer_tile = lv_obj_create(lv_obj_0);
        lv_obj_set_name(timer_tile, "timer_tile");
        lv_obj_set_width(timer_tile, 360);
        lv_obj_set_height(timer_tile, 160);
        lv_obj_set_flex_flow(timer_tile, LV_FLEX_FLOW_ROW);
        lv_obj_set_scrollable(timer_tile, false);
        lv_obj_set_style_flex_cross_place(timer_tile, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(timer_tile, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(timer_tile, COLOR_SLATE, 0);
        lv_obj_set_style_bg_color(timer_tile, COLOR_SLATE_PRESSED, LV_STATE_PRESSED);
        lv_obj_set_style_text_color(timer_tile, COLOR_SAND, 0);
        lv_obj_set_style_radius(timer_tile, 80, 0);
        lv_obj_set_x(timer_tile, 25);
        lv_obj_set_y(timer_tile, 80);
        lv_obj_add_style(timer_tile, &style_tile, 0);
        lv_obj_add_event_cb(timer_tile, ui_open_timer, LV_EVENT_CLICKED, NULL);
        dial_icon_create(timer_tile);

        lv_obj_t * lv_obj_1 = lv_obj_create(timer_tile);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_style_pad_row(lv_obj_1, 6, 0);
        lv_obj_add_style(lv_obj_1, &style_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "Timer");
        lv_obj_set_style_text_font(lv_label_0, font_title, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_timer_times, launcher_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_subject_add_observer_obj(subject_timers_running, launcher_lv_label_1_hidden_binding_cb, lv_label_1, NULL);
        lv_obj_set_style_text_font(lv_label_1, font_value, 0);

        lv_obj_t * units_tile = lv_obj_create(lv_obj_0);
        lv_obj_set_name(units_tile, "units_tile");
        lv_obj_set_x(units_tile, 25);
        lv_obj_set_y(units_tile, 256);
        lv_obj_set_width(units_tile, 174);
        lv_obj_set_height(units_tile, 160);
        lv_obj_set_flex_flow(units_tile, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(units_tile, false);
        lv_obj_set_style_flex_main_place(units_tile, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(units_tile, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(units_tile, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(units_tile, COLOR_SAGE, 0);
        lv_obj_set_style_bg_color(units_tile, COLOR_SAGE_PRESSED, LV_STATE_PRESSED);
        lv_obj_set_style_text_color(units_tile, COLOR_BLACK, 0);
        lv_obj_set_style_radius(units_tile, 40, 0);
        lv_obj_set_style_pad_left(units_tile, 0, 0);
        lv_obj_set_style_pad_row(units_tile, 10, 0);
        lv_obj_add_style(units_tile, &style_tile, 0);
        lv_obj_add_event_cb(units_tile, ui_open_units, LV_EVENT_CLICKED, NULL);
        cup_icon_create(units_tile);

        lv_obj_t * lv_label_2 = lv_label_create(units_tile);
        lv_label_set_text(lv_label_2, "Units");
        lv_obj_set_style_text_font(lv_label_2, font_value, 0);

        lv_obj_t * recipes_tile = lv_obj_create(lv_obj_0);
        lv_obj_set_name(recipes_tile, "recipes_tile");
        lv_obj_set_x(recipes_tile, 211);
        lv_obj_set_y(recipes_tile, 256);
        lv_obj_set_width(recipes_tile, 174);
        lv_obj_set_height(recipes_tile, 160);
        lv_obj_set_flex_flow(recipes_tile, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(recipes_tile, false);
        lv_obj_set_style_flex_main_place(recipes_tile, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(recipes_tile, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(recipes_tile, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(recipes_tile, COLOR_WINE, 0);
        lv_obj_set_style_bg_color(recipes_tile, COLOR_WINE_PRESSED, LV_STATE_PRESSED);
        lv_obj_set_style_text_color(recipes_tile, COLOR_SAND, 0);
        lv_obj_set_style_radius(recipes_tile, 40, 0);
        lv_obj_set_style_pad_left(recipes_tile, 0, 0);
        lv_obj_set_style_pad_row(recipes_tile, 10, 0);
        lv_obj_add_style(recipes_tile, &style_tile, 0);
        lv_obj_add_event_cb(recipes_tile, ui_open_recipes, LV_EVENT_CLICKED, NULL);
        recipe_icon_create(recipes_tile);

        lv_obj_t * lv_label_3 = lv_label_create(recipes_tile);
        lv_label_set_text(lv_label_3, "Recipes");
        lv_obj_set_style_text_font(lv_label_3, font_value, 0);

        lv_obj_t * settings_button = lv_obj_create(lv_obj_0);
        lv_obj_set_name(settings_button, "settings_button");
        lv_obj_set_align(settings_button, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(settings_button, -10);
        lv_obj_set_width(settings_button, 64);
        lv_obj_set_height(settings_button, 64);
        lv_obj_set_scrollable(settings_button, false);
        lv_obj_set_style_radius(settings_button, 32, 0);
        lv_obj_set_style_bg_color(settings_button, COLOR_PLUM, 0);
        lv_obj_set_style_bg_color(settings_button, COLOR_SLATE, LV_STATE_PRESSED);
        lv_obj_set_style_bg_opa(settings_button, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(settings_button, 0, 0);
        lv_obj_set_style_text_color(settings_button, COLOR_SAND, 0);
        lv_obj_add_event_cb(settings_button, ui_open_settings, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_4 = lv_label_create(settings_button);
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_4, "");
        lv_obj_set_style_text_font(lv_label_4, font_value, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void launcher_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_timer_times));
}

static void launcher_lv_label_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timers_running) == 0);
}

