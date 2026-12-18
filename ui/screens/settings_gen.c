/**
 * @file settings_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_gen.h"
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

static void settings_info_row_0_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_info_row_1_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_info_row_2_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_info_row_3_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_info_row_4_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_info_row_5_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * settings_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "settings_#");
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
        lv_obj_set_x(back, 24);
        lv_obj_set_width(back, LV_SIZE_CONTENT);
        lv_obj_set_height(back, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(back, LV_FLEX_FLOW_ROW);
        lv_obj_set_scrollable(back, false);
        lv_obj_set_ext_click_area(back, 16);
        lv_obj_set_style_bg_opa(back, 0, 0);
        lv_obj_set_style_border_width(back, 0, 0);
        lv_obj_set_style_pad_all(back, 0, 0);
        lv_obj_set_style_pad_column(back, 6, 0);
        lv_obj_set_style_opa(back, (255 * 50 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_text_color(back, COLOR_IOS_TINT, 0);
        lv_obj_set_style_text_font(back, font_ios_body, 0);
        lv_obj_add_event_cb(back, ui_go_home, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(back);
        lv_label_set_text(lv_label_0, "");

        lv_obj_t * lv_label_1 = lv_label_create(back);
        lv_label_set_text(lv_label_1, "Back");

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_2, "Settings");
        lv_obj_set_style_text_font(lv_label_2, font_ios_title, 0);
        lv_obj_set_style_text_color(lv_label_2, COLOR_IOS_LABEL, 0);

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
        lv_obj_t * lv_label_3 = lv_label_create(list);
        lv_label_set_text(lv_label_3, "WIFI");
        lv_obj_add_style(lv_label_3, &style_ios_header, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(list);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_COLUMN);
        lv_obj_add_style(lv_obj_2, &style_ios_card, 0);
        lv_obj_t * info_row_0 = info_row_create(lv_obj_2, "Network", lv_subject_get_string(subject_wifi_network), true, false);
        lv_subject_add_observer_obj(subject_wifi_network, settings_info_row_0_value_binding_cb, info_row_0, NULL);

        lv_obj_t * info_row_1 = info_row_create(lv_obj_2, "Address", lv_subject_get_string(subject_wifi_address), false, false);
        lv_subject_add_observer_obj(subject_wifi_address, settings_info_row_1_value_binding_cb, info_row_1, NULL);

        lv_obj_t * lv_label_4 = lv_label_create(list);
        lv_label_set_text(lv_label_4, "DEVICE");
        lv_obj_add_style(lv_label_4, &style_ios_header, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(list);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_add_style(lv_obj_3, &style_ios_card, 0);
        lv_obj_t * info_row_2 = info_row_create(lv_obj_3, "Battery", lv_subject_get_string(subject_battery_details), true, false);
        lv_subject_add_observer_obj(subject_battery_details, settings_info_row_2_value_binding_cb, info_row_2, NULL);

        lv_obj_t * info_row_3 = info_row_create(lv_obj_3, "Voltage", lv_subject_get_string(subject_battery_voltage), true, false);
        lv_subject_add_observer_obj(subject_battery_voltage, settings_info_row_3_value_binding_cb, info_row_3, NULL);

        lv_obj_t * info_row_4 = info_row_create(lv_obj_3, "Firmware", lv_subject_get_string(subject_firmware), true, false);
        lv_subject_add_observer_obj(subject_firmware, settings_info_row_4_value_binding_cb, info_row_4, NULL);

        lv_obj_t * info_row_5 = info_row_create(lv_obj_3, "Running for", lv_subject_get_string(subject_uptime), false, false);
        lv_subject_add_observer_obj(subject_uptime, settings_info_row_5_value_binding_cb, info_row_5, NULL);

        lv_obj_t * lv_label_5 = lv_label_create(list);
        lv_label_set_text(lv_label_5, "SOUND");
        lv_obj_add_style(lv_label_5, &style_ios_header, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(list);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_set_clickable(lv_obj_4, false);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_COLUMN);
        lv_obj_add_style(lv_obj_4, &style_ios_card, 0);
        stepper_create(lv_obj_4, "Volume", subject_volume, 5, "%d %%", true);

        lv_obj_t * test_sound = lv_obj_create(lv_obj_4);
        lv_obj_set_name(test_sound, "test_sound");
        lv_obj_set_width(test_sound, lv_pct(100));
        lv_obj_set_height(test_sound, 64);
        lv_obj_set_scrollable(test_sound, false);
        lv_obj_set_style_bg_color(test_sound, COLOR_IOS_CARD_PRESSED, 0);
        lv_obj_set_style_bg_opa(test_sound, 0, 0);
        lv_obj_set_style_bg_opa(test_sound, (255 * 100 / 100), LV_STATE_PRESSED);
        lv_obj_set_style_border_width(test_sound, 0, 0);
        lv_obj_set_style_radius(test_sound, 0, 0);
        lv_obj_set_style_pad_left(test_sound, IOS_INSET, 0);
        lv_obj_add_event_cb(test_sound, ui_test_sound, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_6 = lv_label_create(test_sound);
        lv_obj_set_align(lv_label_6, LV_ALIGN_LEFT_MID);
        lv_label_set_text(lv_label_6, "Test sound");
        lv_obj_set_style_text_font(lv_label_6, font_ios_body, 0);
        lv_obj_set_style_text_color(lv_label_6, COLOR_IOS_TINT, 0);

        lv_obj_t * lv_label_7 = lv_label_create(list);
        lv_label_set_text(lv_label_7, "SCREEN");
        lv_obj_add_style(lv_label_7, &style_ios_header, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(list);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_set_clickable(lv_obj_5, false);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_COLUMN);
        lv_obj_add_style(lv_obj_5, &style_ios_card, 0);
        stepper_create(lv_obj_5, "Brightness", subject_brightness, 10, "%d %%", true);

        stepper_create(lv_obj_5, "Dimmed", subject_dimmed, 5, "%d %%", true);

        stepper_create(lv_obj_5, "Idle clock", subject_clock_min, 1, "after %d min", true);

        stepper_create(lv_obj_5, "Switch off", subject_off_min, 5, "after %d min", false);

        lv_obj_t * lv_label_8 = lv_label_create(list);
        lv_label_set_text(lv_label_8, "Switching off only happens on battery. Changes here also change the web portal's settings.");
        lv_obj_add_style(lv_label_8, &style_ios_footer, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void settings_info_row_0_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    info_row_set_value(obj, lv_subject_get_string(subject_wifi_network));
}

static void settings_info_row_1_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    info_row_set_value(obj, lv_subject_get_string(subject_wifi_address));
}

static void settings_info_row_2_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    info_row_set_value(obj, lv_subject_get_string(subject_battery_details));
}

static void settings_info_row_3_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    info_row_set_value(obj, lv_subject_get_string(subject_battery_voltage));
}

static void settings_info_row_4_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    info_row_set_value(obj, lv_subject_get_string(subject_firmware));
}

static void settings_info_row_5_value_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    info_row_set_value(obj, lv_subject_get_string(subject_uptime));
}

