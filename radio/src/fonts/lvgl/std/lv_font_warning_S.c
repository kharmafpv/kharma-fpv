/*******************************************************************************
 * Size: 11 px
 * Bpp: 4
 * Opts: --no-prefilter --bpp 4 --format lvgl --force-fast-kern-format --no-compress --size 11 --font ../Antonio/Antonio-Bold.ttf --symbols ALERT -o std/lv_font_warning_S.c
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#ifndef LV_FONT_WARNING_S
#define LV_FONT_WARNING_S 1
#endif

#if LV_FONT_WARNING_S

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0041 "A" */
    0x9, 0xf7, 0x0, 0xbf, 0xa0, 0xe, 0xbc, 0x0,
    0xf7, 0xf0, 0x2f, 0x3f, 0x15, 0xf0, 0xf4, 0x7f,
    0xff, 0x69, 0xb2, 0xb9, 0xc9, 0x9, 0xc0,

    /* U+0045 "E" */
    0x4f, 0xfe, 0x4f, 0x52, 0x4f, 0x20, 0x4f, 0x20,
    0x4f, 0xfc, 0x4f, 0x52, 0x4f, 0x20, 0x4f, 0x53,
    0x4f, 0xff,

    /* U+004C "L" */
    0x4f, 0x20, 0x4f, 0x20, 0x4f, 0x20, 0x4f, 0x20,
    0x4f, 0x20, 0x4f, 0x20, 0x4f, 0x20, 0x4f, 0x53,
    0x4f, 0xff,

    /* U+0052 "R" */
    0x4f, 0xff, 0x54, 0xf3, 0xcb, 0x4f, 0x2a, 0xc4,
    0xf2, 0xbb, 0x4f, 0xff, 0x54, 0xf4, 0xcb, 0x4f,
    0x2a, 0xc4, 0xf2, 0xad, 0x4f, 0x29, 0xd0,

    /* U+0054 "T" */
    0xef, 0xfb, 0x3d, 0xb2, 0xc, 0xa0, 0xc, 0xa0,
    0xc, 0xa0, 0xc, 0xa0, 0xc, 0xa0, 0xc, 0xa0,
    0xc, 0xa0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 80, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 23, .adv_w = 69, .box_w = 4, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 41, .adv_w = 65, .box_w = 4, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 59, .adv_w = 85, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 82, .adv_w = 61, .box_w = 4, .box_h = 9, .ofs_x = 0, .ofs_y = 0}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_0[] = {
    0x0, 0x4, 0xb, 0x11, 0x13
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 65, .range_length = 20, .glyph_id_start = 1,
        .unicode_list = unicode_list_0, .glyph_id_ofs_list = NULL, .list_length = 5, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
};

/*-----------------
 *    KERNING
 *----------------*/


/*Map glyph_ids to kern left classes*/
static const uint8_t kern_left_class_mapping[] =
{
    0, 1, 0, 2, 0, 3
};

/*Map glyph_ids to kern right classes*/
static const uint8_t kern_right_class_mapping[] =
{
    0, 1, 0, 0, 0, 2
};

/*Kern values between classes*/
static const int8_t kern_class_values[] =
{
    0, -4, 0, -3, -4, 0
};


/*Collect the kern class' data in one place*/
static const lv_font_fmt_txt_kern_classes_t kern_classes =
{
    .class_pair_values   = kern_class_values,
    .left_class_mapping  = kern_left_class_mapping,
    .right_class_mapping = kern_right_class_mapping,
    .left_class_cnt      = 3,
    .right_class_cnt     = 2,
};

/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = &kern_classes,
    .kern_scale = 16,
    .cmap_num = 1,
    .bpp = 4,
    .kern_classes = 1,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t lv_font_warning_S = {
#else
lv_font_t lv_font_warning_S = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 9,          /*The maximum line height required by the font*/
    .base_line = 0,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = 0,
    .underline_thickness = 0,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if LV_FONT_WARNING_S*/

