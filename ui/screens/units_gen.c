/**
 * @file units_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "units_gen.h"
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

static void units_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * units_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "units_#");
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_t * status_bar_0 = status_bar_create(lv_obj_0);
        lv_obj_set_x(status_bar_0, 0);
        lv_obj_set_y(status_bar_0, 8);
        lv_obj_set_clickable(status_bar_0, true);
        lv_obj_set_style_text_color(status_bar_0, COLOR_SAND, 0);
        lv_obj_set_style_text_font(status_bar_0, font_bar, 0);
        lv_obj_add_event_cb(status_bar_0, ui_go_home, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_y(lv_obj_1, BAR_HEIGHT + 8);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, TITLE_HEIGHT);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_style_bg_opa(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_t * back = lv_obj_create(lv_obj_1);
        lv_obj_set_name(back, "back");
        lv_obj_set_align(back, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(back, 12);
        lv_obj_set_width(back, 72);
        lv_obj_set_height(back, 56);
        lv_obj_set_scrollable(back, false);
        lv_obj_set_style_bg_opa(back, 0, 0);
        lv_obj_set_style_border_width(back, 0, 0);
        lv_obj_set_style_pad_all(back, 0, 0);
        lv_obj_set_style_opa(back, (255 * 50 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_text_color(back, COLOR_IOS_TINT, 0);
        lv_obj_set_style_text_font(back, font_ios_body, 0);
        lv_obj_add_event_cb(back, ui_units_back, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(back);
        lv_obj_set_align(lv_label_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_0, 12);
        lv_label_set_text(lv_label_0, "");

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_width(lv_label_1, 272);
        lv_subject_add_observer_obj(subject_units_title, units_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(lv_label_1, font_ios_title, 0);
        lv_obj_set_style_text_color(lv_label_1, COLOR_IOS_LABEL, 0);

        lv_obj_t * list = lv_obj_create(lv_obj_0);
        lv_obj_set_name(list, "list");
        lv_obj_set_y(list, BAR_HEIGHT + 8 + TITLE_HEIGHT);
        lv_obj_set_width(list, lv_pct(100));
        lv_obj_set_height(list, 502 - BAR_HEIGHT - 8 - TITLE_HEIGHT);
        lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scroll_dir(list, LV_DIR_VER);
        lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_style_bg_opa(list, 0, 0);
        lv_obj_set_style_border_width(list, 0, 0);
        lv_obj_set_style_pad_all(list, 0, 0);
        lv_obj_set_style_pad_bottom(list, 60, 0);
        lv_obj_set_style_pad_row(list, 0, 0);
        lv_obj_set_style_flex_cross_place(list, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(list, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(list);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_margin_top(lv_obj_2, 16, 0);
        lv_obj_add_style(lv_obj_2, &style_ios_card, 0);
        info_row_create(lv_obj_2, "Cups & Spoons", "", false, true);

        lv_obj_t * lv_label_2 = lv_label_create(list);
        lv_label_set_text(lv_label_2, "INGREDIENTS");
        lv_obj_add_style(lv_label_2, &style_ios_header, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(list);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_add_style(lv_obj_3, &style_ios_card, 0);
        info_row_create(lv_obj_3, "Flour & Starch", "", true, true);

        info_row_create(lv_obj_3, "Sugar & Sweet", "", true, true);

        info_row_create(lv_obj_3, "Baking & Salt", "", false, true);

        lv_obj_t * lv_label_3 = lv_label_create(list);
        lv_label_set_text(lv_label_3, "HONEY");
        lv_obj_add_style(lv_label_3, &style_ios_header, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(list);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_set_clickable(lv_obj_4, false);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_COLUMN);
        lv_obj_add_style(lv_obj_4, &style_ios_card, 0);
        info_row_create(lv_obj_4, "1 cup", "360 g", true, false);

        info_row_create(lv_obj_4, "1 tbsp", "22 g", false, false);

        lv_obj_t * lv_label_4 = lv_label_create(list);
        lv_label_set_text(lv_label_4, "Level cups and spoons. 1 cup = 250 ml, 1 tbsp = 15 ml, 1 tsp = 5 ml.");
        lv_obj_add_style(lv_label_4, &style_ios_footer, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void units_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_units_title));
}

