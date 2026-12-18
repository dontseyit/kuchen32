/**
 * @file ingredient_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "ingredient_row_gen.h"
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

lv_obj_t * ingredient_row_create(lv_obj_t * parent, const char * ingredient, const char * amount, bool separator)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "ingredient_row_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_min_height(lv_obj_0, 72, 0);
        lv_obj_set_style_pad_top(lv_obj_0, 12, 0);
        lv_obj_set_style_pad_bottom(lv_obj_0, 12, 0);
        lv_obj_set_style_pad_left(lv_obj_0, IOS_INSET, 0);
        lv_obj_set_style_pad_right(lv_obj_0, IOS_INSET, 0);
        lv_obj_set_style_pad_column(lv_obj_0, 14, 0);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_border_side(lv_obj_0, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_set_style_border_color(lv_obj_0, COLOR_IOS_SEPARATOR, 0);
        lv_obj_set_style_border_width(lv_obj_0, separator ? 1 : 0, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_flex_grow(lv_label_0, 1);
        lv_label_set_text(lv_label_0, ingredient);
        lv_obj_set_style_text_font(lv_label_0, font_ios_body, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_IOS_LABEL, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, amount);
        lv_obj_set_style_max_width(lv_label_1, 176, 0);
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_set_style_text_font(lv_label_1, font_ios_detail, 0);
        lv_obj_set_style_text_color(lv_label_1, COLOR_IOS_SECONDARY, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

