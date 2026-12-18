/**
 * @file info_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "info_row_gen.h"
#include "../../ui.h"

/*********************
 *      DEFINES
 *********************/

/* A string subject needs a value buffer and a previous-value
 * buffer per instance. Mirrors LV_XML_INSTANCE_STRING_LEN in the runtime. */
#ifndef INFO_ROW_STRING_LEN
    #define INFO_ROW_STRING_LEN 256
#endif

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * value;
    char value_buf[INFO_ROW_STRING_LEN];
    char value_prev_buf[INFO_ROW_STRING_LEN];
} info_row_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t info_row_get_instance_event;
static void info_row_get_instance_cb(lv_event_t * e);
static info_row_t * info_row_get_instance(lv_obj_t * obj);
static void info_row_destroy_instance(info_row_t * inst);
static void info_row_delete_cb(lv_event_t * e);
static void info_row_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * info_row_create(lv_obj_t * parent, const char * title, const char * value, bool separator, bool link)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(info_row_get_instance_event == 0) info_row_get_instance_event = lv_event_register_id();
    info_row_t * inst = lv_malloc(sizeof(info_row_t));
    lv_memzero(inst, sizeof(info_row_t));
    inst->value = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->value, inst->value_buf, inst->value_prev_buf, INFO_ROW_STRING_LEN);
    lv_subject_set_string(inst->value, value);

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "info_row_#");
        lv_obj_add_event_cb(lv_obj_0, info_row_get_instance_cb, info_row_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 72);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_clickable(lv_obj_0, link);
        lv_obj_set_style_bg_color(lv_obj_0, COLOR_IOS_CARD_PRESSED, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, link ? 255 : 0, LV_STATE_PRESSED);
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
        lv_label_set_text(lv_label_0, title);
        lv_obj_set_style_text_font(lv_label_0, font_ios_body, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_IOS_LABEL, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_align(lv_label_1, LV_ALIGN_RIGHT_MID);
        lv_subject_add_observer_obj(inst->value, info_row_lv_label_1_text_binding_cb, lv_label_1, inst);
        lv_obj_set_width(lv_label_1, lv_pct(62));
        lv_label_set_long_mode(lv_label_1, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_set_style_text_font(lv_label_1, font_ios_detail, 0);
        lv_obj_set_style_text_color(lv_label_1, COLOR_IOS_SECONDARY, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_align(lv_label_2, LV_ALIGN_RIGHT_MID);
        lv_label_set_text(lv_label_2, "");
        lv_obj_set_hidden(lv_label_2, !link);
        lv_obj_set_style_text_font(lv_label_2, font_ios_icons, 0);
        lv_obj_set_style_text_color(lv_label_2, COLOR_IOS_CHEVRON, 0);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, info_row_delete_cb, LV_EVENT_DELETE, inst);
    else info_row_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void info_row_set_value(lv_obj_t * obj, const char * value)
{
    info_row_t * inst = info_row_get_instance(obj);
    if(inst) lv_subject_set_string(inst->value, value);
}

const char * info_row_get_value(lv_obj_t * obj)
{
    info_row_t * inst = info_row_get_instance(obj);
    return inst ? lv_subject_get_string(inst->value) : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void info_row_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static info_row_t * info_row_get_instance(lv_obj_t * obj)
{
    info_row_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, info_row_get_instance_event, &inst);
    }
    return inst;
}

static void info_row_destroy_instance(info_row_t * inst)
{
    lv_subject_delete(inst->value);
    lv_free(inst);
}

static void info_row_delete_cb(lv_event_t * e)
{
    info_row_destroy_instance(lv_event_get_user_data(e));
}

static void info_row_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    info_row_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->value));
}

