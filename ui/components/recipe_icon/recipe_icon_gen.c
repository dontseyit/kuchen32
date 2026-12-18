/**
 * @file recipe_icon_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "recipe_icon_gen.h"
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

lv_obj_t * recipe_icon_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "recipe_icon_#");
        lv_obj_set_width(lv_obj_0, ICON_SMALL);
        lv_obj_set_height(lv_obj_0, ICON_SMALL);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_clickable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_bare, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_1, 11);
        lv_obj_set_y(lv_obj_1, 2);
        lv_obj_set_width(lv_obj_1, 50);
        lv_obj_set_height(lv_obj_1, 67);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_style_radius(lv_obj_1, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_1, COLOR_SAND, 0);
        lv_obj_set_style_bg_opa(lv_obj_1, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_2, 19);
        lv_obj_set_y(lv_obj_2, 15);
        lv_obj_set_width(lv_obj_2, 34);
        lv_obj_set_height(lv_obj_2, 6);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_style_radius(lv_obj_2, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_2, COLOR_PLUM, 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_3, 19);
        lv_obj_set_y(lv_obj_3, 30);
        lv_obj_set_width(lv_obj_3, 27);
        lv_obj_set_height(lv_obj_3, 6);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_style_radius(lv_obj_3, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_3, COLOR_PLUM, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_4, 19);
        lv_obj_set_y(lv_obj_4, 45);
        lv_obj_set_width(lv_obj_4, 32);
        lv_obj_set_height(lv_obj_4, 6);
        lv_obj_set_clickable(lv_obj_4, false);
        lv_obj_set_style_radius(lv_obj_4, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_4, COLOR_PLUM, 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_5, 51);
        lv_obj_set_y(lv_obj_5, 50);
        lv_obj_set_width(lv_obj_5, 20);
        lv_obj_set_height(lv_obj_5, 20);
        lv_obj_set_clickable(lv_obj_5, false);
        lv_obj_set_style_radius(lv_obj_5, 9999, 0);
        lv_obj_set_style_bg_color(lv_obj_5, COLOR_RED, 0);
        lv_obj_set_style_bg_opa(lv_obj_5, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

