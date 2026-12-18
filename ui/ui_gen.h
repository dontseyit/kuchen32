/**
 * @file ui_gen.h
 */

#ifndef LVGL_PRO_UI_GEN_H
#define LVGL_PRO_UI_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif



/* Prototypes for target functions, needed by responsive const definitions */

void ui_set_target(uint32_t target);
uint32_t ui_get_target(void);
bool ui_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define UI_TARGET_UNDEFINED    (0 << 1)
#define UI_TARGET_AMOLED_2_06  (1 << 1)
#define UI_TARGET_ALL          0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef UI_COMPILE_TARGET
#define UI_COMPILE_TARGET UI_TARGET_ALL
#endif

#define UI_CHECK_COMPILE_TARGET(target) (UI_COMPILE_TARGET & (target) ? 1 : 0)

/**
 * Background
 */
#define COLOR_BLACK (lv_color_hex(0x000000))
/**
 * Text and light shapes
 */
#define COLOR_SAND (lv_color_hex(0xD1BFB0))
/**
 * Start, the Units tile, secondary text
 */
#define COLOR_SAGE (lv_color_hex(0x7A9C96))
/**
 * Time left on the timer's disc
 */
#define COLOR_STEEL (lv_color_hex(0x486B7F))
/**
 * The Timer tile
 */
#define COLOR_SLATE (lv_color_hex(0x444760))
/**
 * Inactive parts, dark shapes
 */
#define COLOR_PLUM (lv_color_hex(0x392B35))
/**
 * Reset, the Recipes tile
 */
#define COLOR_WINE (lv_color_hex(0x713F52))
/**
 * Accent only, never under text
 */
#define COLOR_RED (lv_color_hex(0xBB474F))
/**
 * The Timer tile while pressed
 */
#define COLOR_SLATE_PRESSED (lv_color_hex(0x626370))
/**
 * The Units tile while pressed
 */
#define COLOR_SAGE_PRESSED (lv_color_hex(0x7D8E8B))
/**
 * The Recipes tile while pressed
 */
#define COLOR_WINE_PRESSED (lv_color_hex(0x8C5C6E))
/**
 * Corner radius of tiles and buttons
 */
#define CORNER (10)
/**
 * Space between the screen edge and the tiles
 */
#define EDGE (8)
/**
 * Height of the top bar
 */
#define BAR_HEIGHT (56)
/**
 * Inset of the top bar's texts, clear of the round corners
 */
#define BAR_INSET (36)
/**
 * 410 minus two edges
 */
#define TILE_WIDTH (394)
/**
 * Two tiles and their gap fill the space under the bar
 */
#define TILE_HEIGHT (213)
/**
 * The icon on the Timer tile
 */
#define ICON_SIZE (116)
/**
 * Icons on the two small launcher tiles, Units and Recipes
 */
#define ICON_SMALL (72)
/**
 * Height of a screen's title, which leads back
 */
#define TITLE_HEIGHT (62)
/**
 * Grouped cell background (secondarySystemGroupedBackground)
 */
#define COLOR_IOS_CARD (lv_color_hex(0x1C1C1E))
/**
 * A cell while pressed
 */
#define COLOR_IOS_CARD_PRESSED (lv_color_hex(0x2C2C2E))
/**
 * Line between cells (opaqueSeparator)
 */
#define COLOR_IOS_SEPARATOR (lv_color_hex(0x38383A))
/**
 * Primary text (label)
 */
#define COLOR_IOS_LABEL (lv_color_hex(0xFFFFFF))
/**
 * Values, headers, footers (secondaryLabel)
 */
#define COLOR_IOS_SECONDARY (lv_color_hex(0x98989F))
/**
 * Actions and the back button (systemBlue)
 */
#define COLOR_IOS_TINT (lv_color_hex(0x0A84FF))
/**
 * The chevron of a row that leads on (tertiaryLabel)
 */
#define COLOR_IOS_CHEVRON (lv_color_hex(0x5A5A5E))
/**
 * The stepper's background (tertiarySystemFill)
 */
#define COLOR_IOS_FILL (lv_color_hex(0x3A3A3C))
/**
 * A stepper half while pressed, and its divider
 */
#define COLOR_IOS_FILL_PRESSED (lv_color_hex(0x545458))
/**
 * 410 minus 16 on each side
 */
#define IOS_CARD_WIDTH (378)
/**
 * Text inset inside a cell
 */
#define IOS_INSET (20)


#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t ui_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

/*----------------
 * Global styles
 *----------------*/

extern lv_style_t style_screen;
extern lv_style_t style_bare;
extern lv_style_t style_tile;
extern lv_style_t style_ios_card;
extern lv_style_t style_ios_header;
extern lv_style_t style_ios_footer;

/*----------------
 * Fonts
 *----------------*/

/* Targets: any */
extern lv_font_t * font_symbols;
extern lv_font_t * font_icons;
extern lv_font_t * font_ios_icons;
extern lv_font_t * font_small;
extern lv_font_t * font_bar;
extern lv_font_t * font_value;
extern lv_font_t * font_title;
extern lv_font_t * font_ios_body;
extern lv_font_t * font_ios_detail;
extern lv_font_t * font_ios_small;
extern lv_font_t * font_ios_title;


/*----------------
 * Images
 *----------------*/



/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t * subject_clock;
extern lv_subject_t * subject_battery;
extern lv_subject_t * subject_charging;
extern lv_subject_t * subject_wifi_connected;
extern lv_subject_t * subject_wifi_network;
extern lv_subject_t * subject_wifi_address;
extern lv_subject_t * subject_battery_details;
extern lv_subject_t * subject_battery_voltage;
extern lv_subject_t * subject_firmware;
extern lv_subject_t * subject_uptime;
extern lv_subject_t * subject_timers_running;
extern lv_subject_t * subject_timer_running;
extern lv_subject_t * subject_timer_empty;
extern lv_subject_t * subject_timer_other_number;
extern lv_subject_t * subject_timer_other_time;
extern lv_subject_t * subject_units_title;
extern lv_subject_t * subject_timer_times;
extern lv_subject_t * subject_volume;
extern lv_subject_t * subject_brightness;
extern lv_subject_t * subject_dimmed;
extern lv_subject_t * subject_clock_min;
extern lv_subject_t * subject_off_min;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

void ui_open_timer(lv_event_t * e);
void ui_open_units(lv_event_t * e);
void ui_open_recipes(lv_event_t * e);
void ui_open_settings(lv_event_t * e);
void ui_go_home(lv_event_t * e);
void ui_test_sound(lv_event_t * e);
void ui_timer_add(lv_event_t * e);
void ui_timer_switch(lv_event_t * e);
void ui_timer_reset(lv_event_t * e);
void ui_timer_toggle(lv_event_t * e);
void ui_units_back(lv_event_t * e);

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void ui_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/cup_icon/cup_icon_gen.h"
#include "components/dial_icon/dial_icon_gen.h"
#include "components/info_row/info_row_gen.h"
#include "components/ingredient_row/ingredient_row_gen.h"
#include "components/link_row/link_row_gen.h"
#include "components/recipe_icon/recipe_icon_gen.h"
#include "components/status_bar/status_bar_gen.h"
#include "components/stepper/stepper_gen.h"
#include "screens/launcher_gen.h"
#include "screens/settings_gen.h"
#include "screens/timer_gen.h"
#include "screens/units_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_UI_GEN_H*/