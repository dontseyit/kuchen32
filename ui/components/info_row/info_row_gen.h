/**
 * @file info_row_gen.h
 */

#ifndef LVGL_PRO_INFO_ROW_GEN_H
#define LVGL_PRO_INFO_ROW_GEN_H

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

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * info_row_create(lv_obj_t * parent, const char * title, const char * value, bool separator, bool link);
/**
 * Set the `value` property of a info_row, and notify everything bound to it.
 * @param obj       pointer to a info_row, or to any widget inside one
 * @param value  the new value. It is copied, so it need not stay alive
 */
void info_row_set_value(lv_obj_t * obj, const char * value);

/**
 * Get the current `value` property of a info_row.
 * @param obj       pointer to a info_row, or to any widget inside one
 * @return          the current value, or NULL if `obj` is not in a info_row
 */
const char * info_row_get_value(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_INFO_ROW_GEN_H*/