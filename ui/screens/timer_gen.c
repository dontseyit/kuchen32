/**
 * @file timer_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "timer_gen.h"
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

static void timer_add_10_min_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_add_5_min_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_add_1_min_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_add_30_sec_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_lv_label_9_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_lv_label_10_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_reset_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_start_pause_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_lv_label_12_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_lv_label_13_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_lv_label_14_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void timer_lv_label_15_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * timer_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "timer_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_screen, 0);
        lv_obj_t * status_bar_0 = status_bar_create(lv_obj_0);
        lv_obj_set_x(status_bar_0, 0);
        lv_obj_set_y(status_bar_0, 8);
        lv_obj_set_clickable(status_bar_0, true);
        lv_obj_add_event_cb(status_bar_0, ui_go_home, LV_EVENT_CLICKED, NULL);

        lv_obj_t * add_10_min = lv_obj_create(lv_obj_0);
        lv_obj_set_name(add_10_min, "add_10_min");
        lv_obj_set_x(add_10_min, 0);
        lv_obj_set_width(add_10_min, 205);
        lv_obj_set_height(add_10_min, 162);
        lv_obj_set_flex_flow(add_10_min, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(add_10_min, false);
        lv_subject_add_observer_obj(subject_timer_running, timer_add_10_min_hidden_binding_cb, add_10_min, NULL);
        lv_obj_set_style_radius(add_10_min, CORNER, 0);
        lv_obj_set_style_bg_color(add_10_min, COLOR_SLATE, 0);
        lv_obj_set_style_bg_opa(add_10_min, 0, 0);
        lv_obj_set_style_bg_opa(add_10_min, (255 * 100 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_border_width(add_10_min, 0, 0);
        lv_obj_set_style_pad_left(add_10_min, 30, 0);
        lv_obj_set_style_pad_right(add_10_min, 30, 0);
        lv_obj_set_style_pad_top(add_10_min, 10, 0);
        lv_obj_set_style_pad_bottom(add_10_min, 10, 0);
        lv_obj_set_style_pad_row(add_10_min, 0, 0);
        lv_obj_set_style_flex_main_place(add_10_min, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_cross_place(add_10_min, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_track_place(add_10_min, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_y(add_10_min, 70);
        lv_obj_add_event_cb(add_10_min, ui_timer_add, LV_EVENT_CLICKED, "600");
        lv_obj_t * lv_label_0 = lv_label_create(add_10_min);
        lv_label_set_text(lv_label_0, "+10");
        lv_obj_set_style_text_font(lv_label_0, font_title, 0);

        lv_obj_t * lv_label_1 = lv_label_create(add_10_min);
        lv_label_set_text(lv_label_1, "min");
        lv_obj_set_style_text_font(lv_label_1, font_small, 0);

        lv_obj_t * add_5_min = lv_obj_create(lv_obj_0);
        lv_obj_set_name(add_5_min, "add_5_min");
        lv_obj_set_x(add_5_min, 205);
        lv_obj_set_y(add_5_min, 70);
        lv_obj_set_width(add_5_min, 205);
        lv_obj_set_height(add_5_min, 162);
        lv_obj_set_flex_flow(add_5_min, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(add_5_min, false);
        lv_subject_add_observer_obj(subject_timer_running, timer_add_5_min_hidden_binding_cb, add_5_min, NULL);
        lv_obj_set_style_radius(add_5_min, CORNER, 0);
        lv_obj_set_style_bg_color(add_5_min, COLOR_SLATE, 0);
        lv_obj_set_style_bg_opa(add_5_min, 0, 0);
        lv_obj_set_style_bg_opa(add_5_min, (255 * 100 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_border_width(add_5_min, 0, 0);
        lv_obj_set_style_pad_left(add_5_min, 30, 0);
        lv_obj_set_style_pad_right(add_5_min, 30, 0);
        lv_obj_set_style_pad_top(add_5_min, 10, 0);
        lv_obj_set_style_pad_bottom(add_5_min, 10, 0);
        lv_obj_set_style_pad_row(add_5_min, 0, 0);
        lv_obj_set_style_flex_main_place(add_5_min, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_cross_place(add_5_min, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_flex_track_place(add_5_min, LV_FLEX_ALIGN_END, 0);
        lv_obj_add_event_cb(add_5_min, ui_timer_add, LV_EVENT_CLICKED, "300");
        lv_obj_t * lv_label_2 = lv_label_create(add_5_min);
        lv_label_set_text(lv_label_2, "+5");
        lv_obj_set_style_text_font(lv_label_2, font_title, 0);

        lv_obj_t * lv_label_3 = lv_label_create(add_5_min);
        lv_label_set_text(lv_label_3, "min");
        lv_obj_set_style_text_font(lv_label_3, font_small, 0);

        lv_obj_t * add_1_min = lv_obj_create(lv_obj_0);
        lv_obj_set_name(add_1_min, "add_1_min");
        lv_obj_set_x(add_1_min, 0);
        lv_obj_set_y(add_1_min, 230);
        lv_obj_set_width(add_1_min, 205);
        lv_obj_set_height(add_1_min, 162);
        lv_obj_set_flex_flow(add_1_min, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(add_1_min, false);
        lv_subject_add_observer_obj(subject_timer_running, timer_add_1_min_hidden_binding_cb, add_1_min, NULL);
        lv_obj_set_style_radius(add_1_min, CORNER, 0);
        lv_obj_set_style_bg_color(add_1_min, COLOR_SLATE, 0);
        lv_obj_set_style_bg_opa(add_1_min, 0, 0);
        lv_obj_set_style_bg_opa(add_1_min, (255 * 100 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_border_width(add_1_min, 0, 0);
        lv_obj_set_style_pad_left(add_1_min, 30, 0);
        lv_obj_set_style_pad_right(add_1_min, 30, 0);
        lv_obj_set_style_pad_top(add_1_min, 10, 0);
        lv_obj_set_style_pad_bottom(add_1_min, 10, 0);
        lv_obj_set_style_pad_row(add_1_min, 0, 0);
        lv_obj_set_style_flex_main_place(add_1_min, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_flex_cross_place(add_1_min, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_track_place(add_1_min, LV_FLEX_ALIGN_START, 0);
        lv_obj_add_event_cb(add_1_min, ui_timer_add, LV_EVENT_CLICKED, "60");
        lv_obj_t * lv_label_4 = lv_label_create(add_1_min);
        lv_label_set_text(lv_label_4, "+1");
        lv_obj_set_style_text_font(lv_label_4, font_title, 0);

        lv_obj_t * lv_label_5 = lv_label_create(add_1_min);
        lv_label_set_text(lv_label_5, "min");
        lv_obj_set_style_text_font(lv_label_5, font_small, 0);

        lv_obj_t * add_30_sec = lv_obj_create(lv_obj_0);
        lv_obj_set_name(add_30_sec, "add_30_sec");
        lv_obj_set_x(add_30_sec, 205);
        lv_obj_set_y(add_30_sec, 230);
        lv_obj_set_width(add_30_sec, 205);
        lv_obj_set_height(add_30_sec, 162);
        lv_obj_set_flex_flow(add_30_sec, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(add_30_sec, false);
        lv_subject_add_observer_obj(subject_timer_running, timer_add_30_sec_hidden_binding_cb, add_30_sec, NULL);
        lv_obj_set_style_radius(add_30_sec, CORNER, 0);
        lv_obj_set_style_bg_color(add_30_sec, COLOR_SLATE, 0);
        lv_obj_set_style_bg_opa(add_30_sec, 0, 0);
        lv_obj_set_style_bg_opa(add_30_sec, (255 * 100 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_border_width(add_30_sec, 0, 0);
        lv_obj_set_style_pad_left(add_30_sec, 30, 0);
        lv_obj_set_style_pad_right(add_30_sec, 30, 0);
        lv_obj_set_style_pad_top(add_30_sec, 10, 0);
        lv_obj_set_style_pad_bottom(add_30_sec, 10, 0);
        lv_obj_set_style_pad_row(add_30_sec, 0, 0);
        lv_obj_set_style_flex_main_place(add_30_sec, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_flex_cross_place(add_30_sec, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_flex_track_place(add_30_sec, LV_FLEX_ALIGN_END, 0);
        lv_obj_add_event_cb(add_30_sec, ui_timer_add, LV_EVENT_CLICKED, "30");
        lv_obj_t * lv_label_6 = lv_label_create(add_30_sec);
        lv_label_set_text(lv_label_6, "+30");
        lv_obj_set_style_text_font(lv_label_6, font_title, 0);

        lv_obj_t * lv_label_7 = lv_label_create(add_30_sec);
        lv_label_set_text(lv_label_7, "sec");
        lv_obj_set_style_text_font(lv_label_7, font_small, 0);

        lv_obj_t * disc = lv_obj_create(lv_obj_0);
        lv_obj_set_name(disc, "disc");
        lv_obj_set_x(disc, 90);
        lv_obj_set_y(disc, 118);
        lv_obj_set_width(disc, 230);
        lv_obj_set_height(disc, 230);
        lv_obj_set_scrollable(disc, false);
        lv_obj_set_clickable(disc, false);
        lv_obj_set_style_radius(disc, 9999, 0);
        lv_obj_set_style_bg_color(disc, COLOR_PLUM, 0);
        lv_obj_set_style_bg_opa(disc, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(disc, 0, 0);
        lv_obj_set_style_bg_grad_color(disc, COLOR_STEEL, 0);
        lv_obj_set_style_bg_grad_dir(disc, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_main_stop(disc, 255, 0);
        lv_obj_set_style_bg_grad_stop(disc, 255, 0);

        lv_obj_t * digits = lv_obj_create(lv_obj_0);
        lv_obj_set_name(digits, "digits");
        lv_obj_set_x(digits, 17);
        lv_obj_set_y(digits, 180);
        lv_obj_set_width(digits, 376);
        lv_obj_set_height(digits, 104);
        lv_obj_set_scrollable(digits, false);
        lv_obj_set_clickable(digits, false);
        lv_obj_set_style_bg_opa(digits, 0, 0);
        lv_obj_set_style_border_width(digits, 0, 0);
        lv_obj_set_style_pad_all(digits, 0, 0);
        lv_obj_set_style_text_color(digits, COLOR_SAND, 0);
        lv_obj_t * lv_label_8 = lv_label_create(digits);
        lv_obj_set_align(lv_label_8, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_8, "05:30");
        lv_obj_set_style_text_font(lv_label_8, font_title, 0);

        lv_obj_t * other_timer = lv_obj_create(lv_obj_0);
        lv_obj_set_name(other_timer, "other_timer");
        lv_obj_set_x(other_timer, 133);
        lv_obj_set_y(other_timer, 64);
        lv_obj_set_width(other_timer, 144);
        lv_obj_set_height(other_timer, 44);
        lv_obj_set_flex_flow(other_timer, LV_FLEX_FLOW_ROW);
        lv_obj_set_scrollable(other_timer, false);
        lv_obj_set_style_bg_color(other_timer, COLOR_SLATE, 0);
        lv_obj_set_style_bg_color(other_timer, COLOR_SLATE, LV_STATE_PRESSED);
        lv_obj_set_style_bg_opa(other_timer, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(other_timer, 0, 0);
        lv_obj_set_style_pad_all(other_timer, 0, 0);
        lv_obj_set_style_pad_column(other_timer, 10, 0);
        lv_obj_set_style_flex_main_place(other_timer, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(other_timer, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(other_timer, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_arc_rounded(other_timer, true, 0);
        lv_obj_set_style_radius(other_timer, 20, 0);
        lv_obj_add_event_cb(other_timer, ui_timer_switch, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_obj_1 = lv_obj_create(other_timer);
        lv_obj_set_width(lv_obj_1, 30);
        lv_obj_set_height(lv_obj_1, 30);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_style_radius(lv_obj_1, 9999, 0);
        lv_obj_set_style_bg_color(lv_obj_1, COLOR_SAND, 0);
        lv_obj_set_style_bg_opa(lv_obj_1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_1);
        lv_obj_set_align(lv_label_9, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(subject_timer_other_number, timer_lv_label_9_text_binding_cb, lv_label_9, NULL);
        lv_obj_set_style_text_font(lv_label_9, font_small, 0);
        lv_obj_set_style_text_color(lv_label_9, COLOR_PLUM, 0);

        lv_obj_t * lv_label_10 = lv_label_create(other_timer);
        lv_subject_add_observer_obj(subject_timer_other_time, timer_lv_label_10_text_binding_cb, lv_label_10, NULL);
        lv_obj_set_width(lv_label_10, 86);

        lv_obj_t * reset = lv_obj_create(lv_obj_0);
        lv_obj_set_name(reset, "reset");
        lv_obj_set_x(reset, 35);
        lv_obj_set_y(reset, 395);
        lv_obj_set_height(reset, 80);
        lv_obj_set_scrollable(reset, false);
        lv_subject_add_observer_obj(subject_timer_empty, timer_reset_hidden_binding_cb, reset, NULL);
        lv_obj_set_style_radius(reset, 36, 0);
        lv_obj_set_style_bg_color(reset, COLOR_WINE, 0);
        lv_obj_set_style_bg_color(reset, COLOR_PLUM, LV_STATE_PRESSED);
        lv_obj_set_style_bg_opa(reset, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(reset, 0, 0);
        lv_obj_set_style_text_color(reset, COLOR_SAND, 0);
        lv_obj_set_width(reset, 110);
        lv_obj_add_event_cb(reset, ui_timer_reset, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_11 = lv_label_create(reset);
        lv_obj_set_align(lv_label_11, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_11, "");

        lv_obj_t * start_pause = lv_obj_create(lv_obj_0);
        lv_obj_set_name(start_pause, "start_pause");
        lv_obj_set_x(start_pause, 150);
        lv_obj_set_y(start_pause, 395);
        lv_obj_set_width(start_pause, 230);
        lv_obj_set_height(start_pause, 80);
        lv_obj_set_flex_flow(start_pause, LV_FLEX_FLOW_ROW);
        lv_obj_set_scrollable(start_pause, false);
        lv_subject_add_observer_obj(subject_timer_empty, timer_start_pause_hidden_binding_cb, start_pause, NULL);
        lv_obj_set_style_bg_color(start_pause, COLOR_SAGE, 0);
        lv_obj_set_style_bg_color(start_pause, COLOR_SAGE_PRESSED, LV_STATE_PRESSED);
        lv_obj_set_style_bg_opa(start_pause, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(start_pause, 0, 0);
        lv_obj_set_style_pad_all(start_pause, 0, 0);
        lv_obj_set_style_pad_column(start_pause, 14, 0);
        lv_obj_set_style_flex_main_place(start_pause, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(start_pause, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(start_pause, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_text_color(start_pause, COLOR_BLACK, 0);
        lv_obj_set_style_radius(start_pause, 36, 0);
        lv_obj_add_event_cb(start_pause, ui_timer_toggle, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_12 = lv_label_create(start_pause);
        lv_label_set_text(lv_label_12, "");
        lv_subject_add_observer_obj(subject_timer_running, timer_lv_label_12_hidden_binding_cb, lv_label_12, NULL);

        lv_obj_t * lv_label_13 = lv_label_create(start_pause);
        lv_label_set_text(lv_label_13, "");
        lv_subject_add_observer_obj(subject_timer_running, timer_lv_label_13_hidden_binding_cb, lv_label_13, NULL);

        lv_obj_t * lv_label_14 = lv_label_create(start_pause);
        lv_label_set_text(lv_label_14, "Start");
        lv_subject_add_observer_obj(subject_timer_running, timer_lv_label_14_hidden_binding_cb, lv_label_14, NULL);
        lv_obj_set_style_text_font(lv_label_14, font_value, 0);

        lv_obj_t * lv_label_15 = lv_label_create(start_pause);
        lv_label_set_text(lv_label_15, "Pause");
        lv_subject_add_observer_obj(subject_timer_running, timer_lv_label_15_hidden_binding_cb, lv_label_15, NULL);
        lv_obj_set_style_text_font(lv_label_15, font_value, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void timer_add_10_min_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_running) == 1);
}

static void timer_add_5_min_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_running) == 1);
}

static void timer_add_1_min_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_running) == 1);
}

static void timer_add_30_sec_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_running) == 1);
}

static void timer_lv_label_9_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_timer_other_number));
}

static void timer_lv_label_10_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_timer_other_time));
}

static void timer_reset_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_empty) == 1);
}

static void timer_start_pause_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_empty) == 1);
}

static void timer_lv_label_12_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_running) == 1);
}

static void timer_lv_label_13_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_running) == 0);
}

static void timer_lv_label_14_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_running) == 1);
}

static void timer_lv_label_15_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_timer_running) == 0);
}

