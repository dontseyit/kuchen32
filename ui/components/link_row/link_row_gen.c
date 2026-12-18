/**
 * @file link_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "link_row_gen.h"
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

lv_obj_t * link_row_create(lv_obj_t * parent, const char * title, bool separator)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "link_row_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 72);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_clickable(lv_obj_0, true);
        lv_obj_set_style_bg_color(lv_obj_0, COLOR_IOS_CARD_PRESSED, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, 255, LV_STATE_PRESSED);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_top(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_bottom(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_left(lv_obj_0, IOS_INSET, 0);
        lv_obj_set_style_pad_right(lv_obj_0, IOS_INSET, 0);
        lv_obj_set_style_border_side(lv_obj_0, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_set_style_border_color(lv_obj_0, COLOR_IOS_SEPARATOR, 0);
        lv_obj_set_style_border_width(lv_obj_0, separator ? 1 : 0, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_align(lv_label_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_width(lv_label_0, 296);
        lv_obj_set_height(lv_label_0, 44);
        lv_label_set_text(lv_label_0, title);
        lv_label_set_long_mode(lv_label_0, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_style_text_font(lv_label_0, font_ios_body, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_IOS_LABEL, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_align(lv_label_1, LV_ALIGN_RIGHT_MID);
        lv_label_set_text(lv_label_1, "");
        lv_obj_set_style_text_font(lv_label_1, font_ios_icons, 0);
        lv_obj_set_style_text_color(lv_label_1, COLOR_IOS_CHEVRON, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

