/**
 * @file cup_icon_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "cup_icon_gen.h"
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

lv_obj_t * cup_icon_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "cup_icon_#");
        lv_obj_set_width(lv_obj_0, ICON_SIZE);
        lv_obj_set_height(lv_obj_0, ICON_SIZE);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_clickable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_bare, 0);
        lv_obj_t * lv_arc_0 = lv_arc_create(lv_obj_0);
        lv_obj_set_x(lv_arc_0, 56);
        lv_obj_set_y(lv_arc_0, 24);
        lv_obj_set_width(lv_arc_0, 56);
        lv_obj_set_height(lv_arc_0, 56);
        lv_arc_set_bg_start_angle(lv_arc_0, 0);
        lv_arc_set_bg_end_angle(lv_arc_0, 360);
        lv_obj_set_clickable(lv_arc_0, false);
        lv_obj_set_style_pad_all(lv_arc_0, 0, 0);
        lv_obj_set_style_bg_opa(lv_arc_0, 0, 0);
        lv_obj_set_style_arc_width(lv_arc_0, 12, 0);
        lv_obj_set_style_arc_color(lv_arc_0, COLOR_PLUM, 0);
        lv_obj_set_style_arc_opa(lv_arc_0, 0, LV_PART_INDICATOR);
        lv_obj_set_style_bg_opa(lv_arc_0, 0, LV_PART_KNOB);
        lv_obj_set_style_pad_all(lv_arc_0, 0, LV_PART_KNOB);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_1, 4);
        lv_obj_set_y(lv_obj_1, 8);
        lv_obj_set_width(lv_obj_1, 80);
        lv_obj_set_height(lv_obj_1, 100);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_style_radius(lv_obj_1, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_1, COLOR_PLUM, 0);
        lv_obj_set_style_bg_opa(lv_obj_1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_2, 14);
        lv_obj_set_y(lv_obj_2, 56);
        lv_obj_set_width(lv_obj_2, 60);
        lv_obj_set_height(lv_obj_2, 42);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_style_radius(lv_obj_2, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_2, COLOR_SAND, 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_3, 50);
        lv_obj_set_y(lv_obj_3, 22);
        lv_obj_set_width(lv_obj_3, 24);
        lv_obj_set_height(lv_obj_3, 6);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_style_radius(lv_obj_3, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_3, COLOR_SAND, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_4, 50);
        lv_obj_set_y(lv_obj_4, 38);
        lv_obj_set_width(lv_obj_4, 24);
        lv_obj_set_height(lv_obj_4, 6);
        lv_obj_set_clickable(lv_obj_4, false);
        lv_obj_set_style_radius(lv_obj_4, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_4, COLOR_SAND, 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

