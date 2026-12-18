/**
 * @file stepper_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "stepper_gen.h"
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

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * stepper_create(lv_obj_t * parent, const char * title, lv_subject_t * value, int32_t step, const char * format, bool separator)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "stepper_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 96);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_top(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_bottom(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_left(lv_obj_0, IOS_INSET, 0);
        lv_obj_set_style_pad_right(lv_obj_0, IOS_INSET, 0);
        lv_obj_set_style_border_side(lv_obj_0, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_set_style_border_color(lv_obj_0, COLOR_IOS_SEPARATOR, 0);
        lv_obj_set_style_border_width(lv_obj_0, separator ? 1 : 0, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_LEFT_MID);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_style_bg_opa(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_row(lv_obj_1, 2, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, title);
        lv_obj_set_style_text_font(lv_label_0, font_ios_body, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_IOS_LABEL, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_bind_text(lv_label_1, value, format);
        lv_obj_set_style_text_font(lv_label_1, font_ios_detail, 0);
        lv_obj_set_style_text_color(lv_label_1, COLOR_IOS_SECONDARY, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_RIGHT_MID);
        lv_obj_set_width(lv_obj_2, 152);
        lv_obj_set_height(lv_obj_2, 56);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_style_radius(lv_obj_2, 28, 0);
        lv_obj_set_style_clip_corner(lv_obj_2, true, 0);
        lv_obj_set_style_bg_color(lv_obj_2, COLOR_IOS_FILL, 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_2, 0, 0);
        lv_obj_set_style_pad_column(lv_obj_2, 0, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_text_color(lv_obj_2, COLOR_IOS_LABEL, 0);
        lv_obj_t * minus = lv_obj_create(lv_obj_2);
        lv_obj_set_name(minus, "minus");
        lv_obj_set_width(minus, 75);
        lv_obj_set_height(minus, lv_pct(100));
        lv_obj_set_scrollable(minus, false);
        lv_obj_set_style_bg_color(minus, COLOR_IOS_FILL_PRESSED, 0);
        lv_obj_set_style_bg_opa(minus, 0, 0);
        lv_obj_set_style_bg_opa(minus, (255 * 100 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_border_width(minus, 0, 0);
        lv_obj_set_style_radius(minus, 0, 0);
        lv_subject_increment_dsc_t * subject_increment_event_0 = lv_obj_add_subject_increment_event(minus, value, LV_EVENT_CLICKED, 0 - step);
        lv_obj_t * lv_label_2 = lv_label_create(minus);
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_2, "");
        lv_obj_set_style_text_font(lv_label_2, font_ios_icons, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, 2);
        lv_obj_set_height(lv_obj_3, 28);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_style_bg_color(lv_obj_3, COLOR_IOS_FILL_PRESSED, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_obj_set_style_radius(lv_obj_3, 0, 0);

        lv_obj_t * plus = lv_obj_create(lv_obj_2);
        lv_obj_set_name(plus, "plus");
        lv_obj_set_width(plus, 75);
        lv_obj_set_height(plus, lv_pct(100));
        lv_obj_set_scrollable(plus, false);
        lv_obj_set_style_bg_color(plus, COLOR_IOS_FILL_PRESSED, 0);
        lv_obj_set_style_bg_opa(plus, 0, 0);
        lv_obj_set_style_bg_opa(plus, (255 * 100 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_border_width(plus, 0, 0);
        lv_obj_set_style_radius(plus, 0, 0);
        lv_subject_increment_dsc_t * subject_increment_event_1 = lv_obj_add_subject_increment_event(plus, value, LV_EVENT_CLICKED, step);
        lv_obj_t * lv_label_3 = lv_label_create(plus);
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_3, "");
        lv_obj_set_style_text_font(lv_label_3, font_ios_icons, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

