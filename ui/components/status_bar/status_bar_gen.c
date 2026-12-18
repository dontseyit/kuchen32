/**
 * @file status_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "status_bar_gen.h"
#include "../../ui.h"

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

static void status_bar_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_lv_label_1_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_lv_label_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_bar_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * status_bar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "status_bar_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, BAR_HEIGHT);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_style_pad_left(lv_obj_0, BAR_INSET, 0);
        lv_obj_set_style_pad_right(lv_obj_0, BAR_INSET, 0);

        lv_obj_add_style(lv_obj_0, &style_bare, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_LEFT_MID);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_style_pad_left(lv_obj_1, 20, 0);
        lv_obj_set_style_pad_column(lv_obj_1, 12, 0);
        lv_obj_add_style(lv_obj_1, &style_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_clock, status_bar_lv_label_0_text_binding_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "");
        lv_subject_add_observer_obj(subject_wifi_connected, status_bar_lv_label_1_style_text_color_binding_cb, lv_label_1, NULL);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_RIGHT_MID);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_style_pad_column(lv_obj_2, 8, 0);
        lv_obj_add_style(lv_obj_2, &style_bare, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_2, "");
        lv_subject_add_observer_obj(subject_charging, status_bar_lv_label_2_hidden_binding_cb, lv_label_2, NULL);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_2);
        lv_subject_add_observer_obj(subject_battery, status_bar_lv_label_3_text_binding_cb, lv_label_3, NULL);
        lv_obj_set_style_pad_right(lv_label_3, 20, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void status_bar_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_clock));
}

static void status_bar_lv_label_1_style_text_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_text_color(obj, lv_subject_get_int(subject_wifi_connected) == 1 ? COLOR_SAND : COLOR_RED, 0);
}

static void status_bar_lv_label_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_charging) == 0);
}

static void status_bar_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_battery));
}

