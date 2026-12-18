/**
 * @file ui_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "ui.h"

#if defined(LV_USE_XML) && LV_USE_XML
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t ui_target = UI_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_symbols;
extern lv_font_t font_symbols_data;
lv_font_t * font_icons;
extern lv_font_t font_icons_data;
lv_font_t * font_ios_icons;
extern lv_font_t font_ios_icons_data;
lv_font_t * font_small;
extern lv_font_t font_small_data;
lv_font_t * font_bar;
extern lv_font_t font_bar_data;
lv_font_t * font_value;
extern lv_font_t font_value_data;
lv_font_t * font_title;
extern lv_font_t font_title_data;
lv_font_t * font_ios_body;
extern lv_font_t font_ios_body_data;
lv_font_t * font_ios_detail;
extern lv_font_t font_ios_detail_data;
lv_font_t * font_ios_small;
extern lv_font_t font_ios_small_data;
lv_font_t * font_ios_title;
extern lv_font_t font_ios_title_data;

/*----------------
 * Images
 *----------------*/



/*----------------
 * Global styles
 *----------------*/

lv_style_t style_screen;
lv_style_t style_bare;
lv_style_t style_tile;
lv_style_t style_ios_card;
lv_style_t style_ios_header;
lv_style_t style_ios_footer;

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * subject_clock;
lv_subject_t * subject_battery;
lv_subject_t * subject_charging;
lv_subject_t * subject_wifi_connected;
lv_subject_t * subject_wifi_network;
lv_subject_t * subject_wifi_address;
lv_subject_t * subject_battery_details;
lv_subject_t * subject_battery_voltage;
lv_subject_t * subject_firmware;
lv_subject_t * subject_uptime;
lv_subject_t * subject_timers_running;
lv_subject_t * subject_timer_running;
lv_subject_t * subject_timer_empty;
lv_subject_t * subject_timer_other_number;
lv_subject_t * subject_timer_other_time;
lv_subject_t * subject_units_title;
lv_subject_t * subject_timer_times;
lv_subject_t * subject_volume;
lv_subject_t * subject_brightness;
lv_subject_t * subject_dimmed;
lv_subject_t * subject_clock_min;
lv_subject_t * subject_off_min;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void ui_init_gen(const char * asset_path)
{
    /* When running from the editor the theme set from the XML should overwrite this */
#if !defined(LV_EDITOR_PREVIEW)
#if LV_USE_THEME_SIMPLE
    lv_display_t * disp = lv_display_get_default();
    lv_theme_t * th = lv_theme_simple_init(disp);
    lv_display_set_theme(disp, th);
#else
    LV_LOG_WARN("Simple theme is selected in project.xml but LV_USE_THEME_SIMPLE is disabled");
#endif
#endif /*LV_EDITOR_PREVIEW*/


    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        if (!font_symbols) {
            /* font_symbols */
            /* get font 'font_symbols' from a C array */
            font_symbols = &font_symbols_data;

        }
        if (!font_icons) {
            /* font_icons */
            /* get font 'font_icons' from a C array */
            font_icons = &font_icons_data;

        }
        if (!font_ios_icons) {
            /* font_ios_icons */
            /* get font 'font_ios_icons' from a C array */
            font_ios_icons = &font_ios_icons_data;

        }
        if (!font_small) {
            /* font_small */
            /* get font 'font_small' from a C array */
            font_small = &font_small_data;

        }
        if (!font_bar) {
            /* font_bar */
            /* get font 'font_bar' from a C array */
            font_bar = &font_bar_data;

        }
        if (!font_value) {
            /* font_value */
            /* get font 'font_value' from a C array */
            font_value = &font_value_data;

        }
        if (!font_title) {
            /* font_title */
            /* get font 'font_title' from a C array */
            font_title = &font_title_data;

        }
        if (!font_ios_body) {
            /* font_ios_body */
            /* get font 'font_ios_body' from a C array */
            font_ios_body = &font_ios_body_data;

        }
        if (!font_ios_detail) {
            /* font_ios_detail */
            /* get font 'font_ios_detail' from a C array */
            font_ios_detail = &font_ios_detail_data;

        }
        if (!font_ios_small) {
            /* font_ios_small */
            /* get font 'font_ios_small' from a C array */
            font_ios_small = &font_ios_small_data;

        }
        if (!font_ios_title) {
            /* font_ios_title */
            /* get font 'font_ios_title' from a C array */
            font_ios_title = &font_ios_title_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/



    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_screen);
        lv_style_init(&style_bare);
        lv_style_init(&style_tile);
        lv_style_init(&style_ios_card);
        lv_style_init(&style_ios_header);
        lv_style_init(&style_ios_footer);

        lv_style_set_bg_color(&style_screen, COLOR_BLACK);
        lv_style_set_bg_opa(&style_screen, (255 * 100 / 100));
        lv_style_set_text_color(&style_screen, COLOR_SAND);
        lv_style_set_text_font(&style_screen, font_bar);
        lv_style_set_pad_all(&style_screen, 0);
        lv_style_set_bg_opa(&style_bare, 0);
        lv_style_set_border_width(&style_bare, 0);
        lv_style_set_pad_all(&style_bare, 0);
        lv_style_set_radius(&style_bare, 0);
        lv_style_set_radius(&style_tile, CORNER);
        lv_style_set_bg_opa(&style_tile, (255 * 100 / 100));
        lv_style_set_border_width(&style_tile, 0);
        lv_style_set_pad_all(&style_tile, 0);
        lv_style_set_pad_left(&style_tile, 26);
        lv_style_set_pad_column(&style_tile, 28);
        lv_style_set_width(&style_ios_card, IOS_CARD_WIDTH);
        lv_style_set_height(&style_ios_card, LV_SIZE_CONTENT);
        lv_style_set_radius(&style_ios_card, 20);
        lv_style_set_clip_corner(&style_ios_card, true);
        lv_style_set_bg_color(&style_ios_card, COLOR_IOS_CARD);
        lv_style_set_bg_opa(&style_ios_card, (255 * 100 / 100));
        lv_style_set_border_width(&style_ios_card, 0);
        lv_style_set_pad_all(&style_ios_card, 0);
        lv_style_set_pad_row(&style_ios_card, 0);
        lv_style_set_width(&style_ios_header, lv_pct(100));
        lv_style_set_pad_left(&style_ios_header, 36);
        lv_style_set_pad_top(&style_ios_header, 26);
        lv_style_set_pad_bottom(&style_ios_header, 8);
        lv_style_set_text_font(&style_ios_header, font_ios_small);
        lv_style_set_text_color(&style_ios_header, COLOR_IOS_SECONDARY);
        lv_style_set_width(&style_ios_footer, lv_pct(100));
        lv_style_set_pad_left(&style_ios_footer, 36);
        lv_style_set_pad_right(&style_ios_footer, 36);
        lv_style_set_pad_top(&style_ios_footer, 8);
        lv_style_set_text_font(&style_ios_footer, font_ios_small);
        lv_style_set_text_color(&style_ios_footer, COLOR_IOS_SECONDARY);

        style_inited = true;
    }

    /*----------------
     * Subjects
     *----------------*/
    static char subject_clock_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_clock_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_clock = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_clock, subject_clock_buf, subject_clock_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_clock, "--:--");
    static char subject_battery_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_battery_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_battery = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_battery, subject_battery_buf, subject_battery_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_battery, "");
    subject_charging = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_charging, 0);
    lv_subject_set_max_value_int(subject_charging, 1);
    lv_subject_set_int(subject_charging, 0);
    subject_wifi_connected = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_wifi_connected, 0);
    lv_subject_set_max_value_int(subject_wifi_connected, 1);
    lv_subject_set_int(subject_wifi_connected, 0);
    static char subject_wifi_network_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_wifi_network_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_wifi_network = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_wifi_network, subject_wifi_network_buf, subject_wifi_network_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_wifi_network, "");
    static char subject_wifi_address_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_wifi_address_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_wifi_address = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_wifi_address, subject_wifi_address_buf, subject_wifi_address_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_wifi_address, "");
    static char subject_battery_details_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_battery_details_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_battery_details = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_battery_details, subject_battery_details_buf, subject_battery_details_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_battery_details, "");
    static char subject_battery_voltage_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_battery_voltage_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_battery_voltage = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_battery_voltage, subject_battery_voltage_buf, subject_battery_voltage_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_battery_voltage, "");
    static char subject_firmware_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_firmware_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_firmware = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_firmware, subject_firmware_buf, subject_firmware_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_firmware, "");
    static char subject_uptime_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_uptime_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_uptime = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_uptime, subject_uptime_buf, subject_uptime_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_uptime, "");
    subject_timers_running = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timers_running, 0);
    lv_subject_set_max_value_int(subject_timers_running, 2);
    lv_subject_set_int(subject_timers_running, 0);
    subject_timer_running = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timer_running, 0);
    lv_subject_set_max_value_int(subject_timer_running, 1);
    lv_subject_set_int(subject_timer_running, 0);
    subject_timer_empty = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_timer_empty, 0);
    lv_subject_set_max_value_int(subject_timer_empty, 1);
    lv_subject_set_int(subject_timer_empty, 0);
    static char subject_timer_other_number_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_timer_other_number_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_timer_other_number = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_timer_other_number, subject_timer_other_number_buf, subject_timer_other_number_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_timer_other_number, "2");
    static char subject_timer_other_time_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_timer_other_time_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_timer_other_time = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_timer_other_time, subject_timer_other_time_buf, subject_timer_other_time_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_timer_other_time, "00:00");
    static char subject_units_title_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_units_title_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_units_title = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_units_title, subject_units_title_buf, subject_units_title_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_units_title, "Units");
    static char subject_timer_times_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_timer_times_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_timer_times = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_timer_times, subject_timer_times_buf, subject_timer_times_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_timer_times, "");
    subject_volume = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_volume, 0);
    lv_subject_set_max_value_int(subject_volume, 100);
    lv_subject_set_int(subject_volume, 75);
    subject_brightness = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_brightness, 10);
    lv_subject_set_max_value_int(subject_brightness, 100);
    lv_subject_set_int(subject_brightness, 80);
    subject_dimmed = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_dimmed, 5);
    lv_subject_set_max_value_int(subject_dimmed, 100);
    lv_subject_set_int(subject_dimmed, 25);
    subject_clock_min = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_clock_min, 1);
    lv_subject_set_max_value_int(subject_clock_min, 60);
    lv_subject_set_int(subject_clock_min, 2);
    subject_off_min = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_off_min, 1);
    lv_subject_set_max_value_int(subject_off_min, 240);
    lv_subject_set_int(subject_off_min, 10);

    /*----------------
     * Translations
     *----------------*/

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_symbols, "font_symbols");
    check_font(&font_icons, "font_icons");
    check_font(&font_ios_icons, "font_ios_icons");
    check_font(&font_small, "font_small");
    check_font(&font_bar, "font_bar");
    check_font(&font_value, "font_value");
    check_font(&font_title, "font_title");
    check_font(&font_ios_body, "font_ios_body");
    check_font(&font_ios_detail, "font_ios_detail");
    check_font(&font_ios_small, "font_ios_small");
    check_font(&font_ios_title, "font_ios_title");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_symbols", font_symbols);
    lv_xml_register_font(NULL, "font_icons", font_icons);
    lv_xml_register_font(NULL, "font_ios_icons", font_ios_icons);
    lv_xml_register_font(NULL, "font_small", font_small);
    lv_xml_register_font(NULL, "font_bar", font_bar);
    lv_xml_register_font(NULL, "font_value", font_value);
    lv_xml_register_font(NULL, "font_title", font_title);
    lv_xml_register_font(NULL, "font_ios_body", font_ios_body);
    lv_xml_register_font(NULL, "font_ios_detail", font_ios_detail);
    lv_xml_register_font(NULL, "font_ios_small", font_ios_small);
    lv_xml_register_font(NULL, "font_ios_title", font_ios_title);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subject_clock", subject_clock);
    lv_xml_register_subject(NULL, "subject_battery", subject_battery);
    lv_xml_register_subject(NULL, "subject_charging", subject_charging);
    lv_xml_register_subject(NULL, "subject_wifi_connected", subject_wifi_connected);
    lv_xml_register_subject(NULL, "subject_wifi_network", subject_wifi_network);
    lv_xml_register_subject(NULL, "subject_wifi_address", subject_wifi_address);
    lv_xml_register_subject(NULL, "subject_battery_details", subject_battery_details);
    lv_xml_register_subject(NULL, "subject_battery_voltage", subject_battery_voltage);
    lv_xml_register_subject(NULL, "subject_firmware", subject_firmware);
    lv_xml_register_subject(NULL, "subject_uptime", subject_uptime);
    lv_xml_register_subject(NULL, "subject_timers_running", subject_timers_running);
    lv_xml_register_subject(NULL, "subject_timer_running", subject_timer_running);
    lv_xml_register_subject(NULL, "subject_timer_empty", subject_timer_empty);
    lv_xml_register_subject(NULL, "subject_timer_other_number", subject_timer_other_number);
    lv_xml_register_subject(NULL, "subject_timer_other_time", subject_timer_other_time);
    lv_xml_register_subject(NULL, "subject_units_title", subject_units_title);
    lv_xml_register_subject(NULL, "subject_timer_times", subject_timer_times);
    lv_xml_register_subject(NULL, "subject_volume", subject_volume);
    lv_xml_register_subject(NULL, "subject_brightness", subject_brightness);
    lv_xml_register_subject(NULL, "subject_dimmed", subject_dimmed);
    lv_xml_register_subject(NULL, "subject_clock_min", subject_clock_min);
    lv_xml_register_subject(NULL, "subject_off_min", subject_off_min);

    /* Register callbacks */
    lv_xml_register_event_cb(NULL, "ui_open_timer", ui_open_timer);
    lv_xml_register_event_cb(NULL, "ui_open_units", ui_open_units);
    lv_xml_register_event_cb(NULL, "ui_open_recipes", ui_open_recipes);
    lv_xml_register_event_cb(NULL, "ui_open_settings", ui_open_settings);
    lv_xml_register_event_cb(NULL, "ui_go_home", ui_go_home);
    lv_xml_register_event_cb(NULL, "ui_test_sound", ui_test_sound);
    lv_xml_register_event_cb(NULL, "ui_timer_add", ui_timer_add);
    lv_xml_register_event_cb(NULL, "ui_timer_switch", ui_timer_switch);
    lv_xml_register_event_cb(NULL, "ui_timer_reset", ui_timer_reset);
    lv_xml_register_event_cb(NULL, "ui_timer_toggle", ui_timer_toggle);
    lv_xml_register_event_cb(NULL, "ui_units_back", ui_units_back);

    /* Register easing callbacks */

    /* Register images */
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
#endif
}

void ui_set_target(uint32_t target)
{
    ui_target = target;
}

uint32_t ui_get_target(void)
{
    return ui_target;
}

bool ui_check_target(uint32_t target)
{
    return (ui_target & target) ? true : false;
}

/* Callbacks */
#if defined(LV_EDITOR_PREVIEW)
void __attribute__((weak)) ui_open_timer(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_open_timer was called\n");
}
void __attribute__((weak)) ui_open_units(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_open_units was called\n");
}
void __attribute__((weak)) ui_open_recipes(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_open_recipes was called\n");
}
void __attribute__((weak)) ui_open_settings(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_open_settings was called\n");
}
void __attribute__((weak)) ui_go_home(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_go_home was called\n");
}
void __attribute__((weak)) ui_test_sound(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_test_sound was called\n");
}
void __attribute__((weak)) ui_timer_add(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_timer_add was called\n");
}
void __attribute__((weak)) ui_timer_switch(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_timer_switch was called\n");
}
void __attribute__((weak)) ui_timer_reset(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_timer_reset was called\n");
}
void __attribute__((weak)) ui_timer_toggle(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_timer_toggle was called\n");
}
void __attribute__((weak)) ui_units_back(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("ui_units_back was called\n");
}
#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}