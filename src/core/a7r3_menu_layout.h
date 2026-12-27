#ifndef A7R3_MENU_LAYOUT_H
#define A7R3_MENU_LAYOUT_H

#include "a7r3_features.h"

/* Logical Tab7 items for the upstream v3.4 grouped menu tree. */
enum a7r3_top_item {
    A7R3_TI_GRP_DISP = 0,
    A7R3_TI_GRP_SHOOT,
    A7R3_TI_SUB_FB,
    A7R3_TI_SUB_DEXP,
    A7R3_TI_SUB_WB,
    A7R3_TI_SUB_VID,
    A7R3_TI_SUB_PBE,
    A7R3_TI_SUB_LUT,
    A7R3_TI_SUB_SFX,
    A7R3_TI_MENU_TOUCH,
    A7R3_TI_SUB_EV,
    A7R3_TI_WIFI5G,
    A7R3_TI_REAR_LCD60,
    A7R3_TI_SUB_DCAL,
    A7R3_TI_SUB_RAD,
    A7R3_TI_GRP_CFG,
    A7R3_TI_PTP_RAW,
    A7R3_TI_COUNT
};

enum a7r3_disp_item {
    A7R3_DI_DUAL_HUD = 0,
    A7R3_DI_FRAME_MASK,
    A7R3_DI_FRAME_MASK_STYLE,
    A7R3_DI_PERF_FIX,
    A7R3_DI_LV_WAVE,
    A7R3_DI_COUNT
};

enum a7r3_shoot_item {
    A7R3_SI_ASPECT43 = 0,
    A7R3_SI_BULB14,
    A7R3_SI_LONG_EXP,
    A7R3_SI_STAPLE_TRACK,
    A7R3_SI_LIRO,
    A7R3_SI_COUNT
};

enum a7r3_pbe_item {
    A7R3_PI_PB_FOCUS = 0,
    A7R3_PI_PB_WAVE,
    A7R3_PI_COUNT
};

enum a7r3_vid_item {
    A7R3_VI_VID_EN = 0,
    A7R3_VI_VID_OS,
    A7R3_VI_VID_GOP,
    A7R3_VI_VID_TIER,
    A7R3_VI_VID_CODEC,
    A7R3_VI_VID_NR,
    A7R3_VI_VID_DCV,
    A7R3_VI_VID_REC_FRAME,
    A7R3_VI_VID_CHROMA,
    A7R3_VI_COUNT
};

#define A7R3_MENU_PAGE_SLOTS 3u
#define A7R3_MENU_MAX_ROWS   6u
#define A7R3_MENU_VID_SLOTS  2u

struct a7r3_menu_layout {
    unsigned page_count;
    unsigned page_rows[A7R3_MENU_PAGE_SLOTS];
    unsigned page_items[A7R3_MENU_PAGE_SLOTS][A7R3_MENU_MAX_ROWS];

    unsigned disp_count;
    unsigned disp_items[A7R3_DI_COUNT];

    unsigned shoot_count;
    unsigned shoot_items[A7R3_SI_COUNT];

    unsigned pbe_count;
    unsigned pbe_items[A7R3_PI_COUNT];

    unsigned vid_page_count;
    unsigned vid_page_order[A7R3_MENU_VID_SLOTS];
    unsigned vid_page_rows[A7R3_MENU_VID_SLOTS];
    unsigned vid_page_items[A7R3_MENU_VID_SLOTS][5];
};

static void a7r3_menu_pack_pages(struct a7r3_menu_layout *l,
                                 const unsigned *rows, unsigned count)
{
    unsigned i, page, row;

    for (i = 0u; i < count; i++) {
        page = i / A7R3_MENU_MAX_ROWS;
        row = i % A7R3_MENU_MAX_ROWS;
        l->page_items[page][row] = rows[i];
        l->page_rows[page] = row + 1u;
        if (page + 1u > l->page_count)
            l->page_count = page + 1u;
    }
}

static void a7r3_menu_layout_build(struct a7r3_menu_layout *l)
{
    unsigned rows[A7R3_TI_COUNT];
    unsigned count = 0u;
    unsigned rows_vid;
    unsigned k;

    l->page_count = 0u;
    l->disp_count = 0u;
    l->shoot_count = 0u;
    l->pbe_count = 0u;
    l->vid_page_count = 0u;
    for (k = 0u; k < A7R3_MENU_PAGE_SLOTS; k++)
        l->page_rows[k] = 0u;
    for (k = 0u; k < A7R3_MENU_VID_SLOTS; k++) {
        l->vid_page_rows[k] = 0u;
        l->vid_page_order[k] = 0u;
    }

    /* Top-level rows follow the upstream v3.4 page order. Empty groups and
       submenus are omitted; the remaining rows fill each page to six rows. */
#if A7R3_FEAT_DUAL_HUD || A7R3_FEAT_FRAME_MASK || A7R3_FEAT_PERF_FIX || A7R3_FEAT_LV_WAVE
    rows[count++] = A7R3_TI_GRP_DISP;
#endif
#if A7R3_FEAT_ASPECT43 || A7R3_FEAT_BULB14 || A7R3_FEAT_LONG_EXP || \
    A7R3_FEAT_STAPLE_TRACK || A7R3_FEAT_LIRO
    rows[count++] = A7R3_TI_GRP_SHOOT;
#endif
#if A7R3_FEAT_FOCUS_BRACKET
    rows[count++] = A7R3_TI_SUB_FB;
#endif
#if A7R3_FEAT_DOUBLE_EXP
    rows[count++] = A7R3_TI_SUB_DEXP;
#endif
#if A7R3_FEAT_WB_EXT
    rows[count++] = A7R3_TI_SUB_WB;
#endif
#if A7R3_FEAT_VIDEO_MOD || A7R3_FEAT_FRAME_MASK
    rows[count++] = A7R3_TI_SUB_VID;
#endif
#if A7R3_FEAT_PB_FOCUS || A7R3_FEAT_PB_WAVE
    rows[count++] = A7R3_TI_SUB_PBE;
#endif
#if A7R3_FEAT_LUT
    rows[count++] = A7R3_TI_SUB_LUT;
#endif
    /* Shutter SFX is always compiled and has no feature switch. */
    rows[count++] = A7R3_TI_SUB_SFX;
#if A7R3_FEAT_MENU_TOUCH
    rows[count++] = A7R3_TI_MENU_TOUCH;
#endif
#if A7R3_FEAT_EV_DIAL
    rows[count++] = A7R3_TI_SUB_EV;
#endif
#if A7R3_FEAT_WIFI5G
    rows[count++] = A7R3_TI_WIFI5G;
#endif
#if A7R3_FEAT_REAR_LCD60
    rows[count++] = A7R3_TI_REAR_LCD60;
#endif
#if A7R3_FEAT_DISPLAY_CAL
    rows[count++] = A7R3_TI_SUB_DCAL;
#endif
#if A7R3_FEAT_RADIAL_MENU
    rows[count++] = A7R3_TI_SUB_RAD;
#endif
    /* Config group always ends the menu and keeps CFG_AUTO/CFG_SAVE/RESET_ALL. */
    rows[count++] = A7R3_TI_GRP_CFG;
#if A7R3_FEAT_PTP_RAW
    rows[count++] = A7R3_TI_PTP_RAW;
#endif

    a7r3_menu_pack_pages(l, rows, count);

#if A7R3_FEAT_DUAL_HUD
    l->disp_items[l->disp_count++] = A7R3_DI_DUAL_HUD;
#endif
#if A7R3_FEAT_FRAME_MASK
    l->disp_items[l->disp_count++] = A7R3_DI_FRAME_MASK;
    l->disp_items[l->disp_count++] = A7R3_DI_FRAME_MASK_STYLE;
#endif
#if A7R3_FEAT_PERF_FIX
    l->disp_items[l->disp_count++] = A7R3_DI_PERF_FIX;
#endif
#if A7R3_FEAT_LV_WAVE
    l->disp_items[l->disp_count++] = A7R3_DI_LV_WAVE;
#endif

#if A7R3_FEAT_ASPECT43
    l->shoot_items[l->shoot_count++] = A7R3_SI_ASPECT43;
#endif
#if A7R3_FEAT_BULB14
    l->shoot_items[l->shoot_count++] = A7R3_SI_BULB14;
#endif
#if A7R3_FEAT_LONG_EXP
    l->shoot_items[l->shoot_count++] = A7R3_SI_LONG_EXP;
#endif
#if A7R3_FEAT_STAPLE_TRACK
    l->shoot_items[l->shoot_count++] = A7R3_SI_STAPLE_TRACK;
#endif
#if A7R3_FEAT_LIRO
    l->shoot_items[l->shoot_count++] = A7R3_SI_LIRO;
#endif

#if A7R3_FEAT_PB_FOCUS
    l->pbe_items[l->pbe_count++] = A7R3_PI_PB_FOCUS;
#endif
#if A7R3_FEAT_PB_WAVE
    l->pbe_items[l->pbe_count++] = A7R3_PI_PB_WAVE;
#endif

    rows_vid = 0u;
#if A7R3_FEAT_VIDEO_MOD
    l->vid_page_items[0][rows_vid++] = A7R3_VI_VID_EN;
    l->vid_page_items[0][rows_vid++] = A7R3_VI_VID_OS;
    l->vid_page_items[0][rows_vid++] = A7R3_VI_VID_GOP;
    l->vid_page_items[0][rows_vid++] = A7R3_VI_VID_TIER;
    l->vid_page_items[0][rows_vid++] = A7R3_VI_VID_CODEC;
#endif
    if (rows_vid != 0u) {
        l->vid_page_order[l->vid_page_count] = 0u;
        l->vid_page_rows[0] = rows_vid;
        l->vid_page_count++;
    }

    rows_vid = 0u;
#if A7R3_FEAT_VIDEO_MOD
    l->vid_page_items[1][rows_vid++] = A7R3_VI_VID_NR;
    l->vid_page_items[1][rows_vid++] = A7R3_VI_VID_DCV;
#endif
#if A7R3_FEAT_FRAME_MASK
    l->vid_page_items[1][rows_vid++] = A7R3_VI_VID_REC_FRAME;
#endif
#if A7R3_FEAT_VIDEO_MOD
    l->vid_page_items[1][rows_vid++] = A7R3_VI_VID_CHROMA;
#endif
    if (rows_vid != 0u) {
        l->vid_page_order[l->vid_page_count] = 1u;
        l->vid_page_rows[1] = rows_vid;
        l->vid_page_count++;
    }
}

#endif
