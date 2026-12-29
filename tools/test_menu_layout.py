#!/usr/bin/env python3
"""Host-side check of v3.4 Tab7 grouped menu filtering and page packing."""

import atexit
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANIFEST = ROOT / "tools" / "features_manifest.json"
LAYOUT_HEADER = ROOT / "src" / "core" / "a7r3_menu_layout.h"

PROBE = r"""
#include <stdio.h>
#include "a7r3_menu_layout.h"

static const char *const top_names[A7R3_TI_COUNT] = {
    "GRP_DISP", "GRP_SHOOT", "SUB_FB", "SUB_DEXP", "SUB_WB", "SUB_VID",
    "SUB_PBE", "SUB_LUT", "SUB_SFX", "MENU_TOUCH", "SUB_EV", "WIFI5G",
    "REAR_LCD60", "SUB_DCAL", "SUB_RAD", "GRP_CFG", "PTP_RAW"
};
static const char *const disp_names[A7R3_DI_COUNT] = {
    "DUAL_HUD", "FRAME_MASK", "FRAME_MASK_STYLE", "PERF_FIX", "LV_WAVE"
};
static const char *const shoot_names[A7R3_SI_COUNT] = {
    "ASPECT43", "BULB14", "LONG_EXP", "STAPLE_TRACK", "LIRO"
};
static const char *const pbe_names[A7R3_PI_COUNT] = { "PB_FOCUS", "PB_WAVE" };
static const char *const vid_names[A7R3_VI_COUNT] = {
    "VID_EN", "VID_OS", "VID_GOP", "VID_TIER", "VID_CODEC",
    "VID_NR", "VID_DCV", "VID_REC_FRAME", "VID_CHROMA"
};

int main(void)
{
    struct a7r3_menu_layout l;
    unsigned k, j;
    a7r3_menu_layout_build(&l);
    printf("pages %u\n", l.page_count);
    for (k = 0u; k < l.page_count; k++) {
        printf("page %u %u", k, l.page_rows[k]);
        for (j = 0u; j < l.page_rows[k]; j++)
            printf(" %s", top_names[l.page_items[k][j]]);
        printf("\n");
    }
    printf("disp %u", l.disp_count);
    for (j = 0u; j < l.disp_count; j++)
        printf(" %s", disp_names[l.disp_items[j]]);
    printf("\n");
    printf("shoot %u", l.shoot_count);
    for (j = 0u; j < l.shoot_count; j++)
        printf(" %s", shoot_names[l.shoot_items[j]]);
    printf("\n");
    printf("pbe %u", l.pbe_count);
    for (j = 0u; j < l.pbe_count; j++)
        printf(" %s", pbe_names[l.pbe_items[j]]);
    printf("\n");
    printf("vid %u\n", l.vid_page_count);
    for (k = 0u; k < l.vid_page_count; k++) {
        unsigned orig = l.vid_page_order[k];
        printf("vidpage %u %u", orig, l.vid_page_rows[orig]);
        for (j = 0u; j < l.vid_page_rows[orig]; j++)
            printf(" %s", vid_names[l.vid_page_items[orig][j]]);
        printf("\n");
    }
    return 0;
}
"""


def closure(manifest, feature_ids):
    requires = {f["id"]: f.get("requires") or [] for f in manifest["features"]}
    result = set()
    stack = list(feature_ids)
    while stack:
        fid = stack.pop()
        if fid in result:
            continue
        if fid not in requires:
            raise ValueError(f"unknown feature id: {fid}")
        result.add(fid)
        stack.extend(requires[fid])
    return result


def expected_layout(enabled):
    top = []
    if enabled & {"dual_hud", "frame_mask", "perf_fix", "lv_wave"}:
        top.append("GRP_DISP")
    if enabled & {"aspect43", "bulb14", "long_exp", "staple_track", "liro"}:
        top.append("GRP_SHOOT")
    for fid, item in (
        ("focus_bracket", "SUB_FB"), ("double_exp", "SUB_DEXP"),
        ("wb_ext", "SUB_WB"), ("video_mod", "SUB_VID"),
        ("frame_mask", "SUB_VID"), ("pb_focus", "SUB_PBE"),
        ("pb_wave", "SUB_PBE"), ("lut", "SUB_LUT"),
    ):
        if fid in enabled and item not in top:
            top.append(item)
    top.append("SUB_SFX")
    for fid, item in (
        ("menu_touch", "MENU_TOUCH"), ("ev_dial", "SUB_EV"),
        ("wifi5g", "WIFI5G"), ("rear_lcd60", "REAR_LCD60"),
        ("display_cal", "SUB_DCAL"), ("radial_menu", "SUB_RAD"),
    ):
        if fid in enabled:
            top.append(item)
    top.append("GRP_CFG")
    if "ptp_raw" in enabled:
        top.append("PTP_RAW")

    pages = [top[i:i + 6] for i in range(0, len(top), 6)]

    disp = []
    if "dual_hud" in enabled:
        disp.append("DUAL_HUD")
    if "frame_mask" in enabled:
        disp += ["FRAME_MASK", "FRAME_MASK_STYLE"]
    if "perf_fix" in enabled:
        disp.append("PERF_FIX")
    if "lv_wave" in enabled:
        disp.append("LV_WAVE")

    shoot = []
    for fid, item in (
        ("aspect43", "ASPECT43"), ("bulb14", "BULB14"),
        ("long_exp", "LONG_EXP"), ("staple_track", "STAPLE_TRACK"),
        ("liro", "LIRO"),
    ):
        if fid in enabled:
            shoot.append(item)

    pbe = []
    if "pb_focus" in enabled:
        pbe.append("PB_FOCUS")
    if "pb_wave" in enabled:
        pbe.append("PB_WAVE")

    vid_pages = []
    if "video_mod" in enabled:
        vid_pages.append((0, ["VID_EN", "VID_OS", "VID_GOP", "VID_TIER", "VID_CODEC"]))
    vp2 = []
    if "video_mod" in enabled:
        vp2 += ["VID_NR", "VID_DCV"]
    if "frame_mask" in enabled:
        vp2.append("VID_REC_FRAME")
    if "video_mod" in enabled:
        vp2.append("VID_CHROMA")
    if vp2:
        vid_pages.append((1, vp2))

    return top, pages, disp, shoot, pbe, vid_pages


def render_expected(top, pages, disp, shoot, pbe, vid_pages):
    lines = [f"pages {len(pages)}"]
    for index, items in enumerate(pages):
        lines.append(f"page {index} {len(items)} " + " ".join(items))
    lines.append(f"disp {len(disp)}" + (" " + " ".join(disp) if disp else ""))
    lines.append(f"shoot {len(shoot)}" + (" " + " ".join(shoot) if shoot else ""))
    lines.append(f"pbe {len(pbe)}" + (" " + " ".join(pbe) if pbe else ""))
    lines.append(f"vid {len(vid_pages)}")
    for orig, items in vid_pages:
        lines.append(f"vidpage {orig} {len(items)} " + " ".join(items))
    return "\n".join(lines) + "\n"


def main():
    manifest = json.loads(MANIFEST.read_text())
    if not LAYOUT_HEADER.exists():
        print(f"missing {LAYOUT_HEADER}", file=sys.stderr)
        return 1
    cc = os.environ.get("CC", "clang")
    tmp = Path(tempfile.mkdtemp(prefix="a7r3-menu-layout-"))
    atexit.register(shutil.rmtree, tmp, ignore_errors=True)
    probe = tmp / "probe.c"
    probe.write_text(PROBE)
    features = manifest["features"]
    macros = {f["id"]: f["macro"] for f in features}

    scenarios = []
    for prof, member_ids in manifest["profiles"].items():
        scenarios.append((f"profile:{prof}", closure(manifest, member_ids)))
    scenarios.append(("empty", set()))
    for f in features:
        scenarios.append((f"only:{f['id']}", closure(manifest, [f["id"]])))
    scenarios += [
        ("frame_mask+video_mod", closure(manifest, ["frame_mask", "video_mod"])),
        ("video_mod+focus_bracket", closure(manifest, ["video_mod", "focus_bracket"])),
        ("pb_focus without pb_wave", closure(manifest, ["pb_focus"])),
        ("all non-menu features", closure(manifest, ["audio_pos", "disp_state", "gesture", "ai_bridge"])),
    ]
    seen = set()
    failures = 0
    for index, (name, enabled) in enumerate(scenarios):
        key = tuple(sorted(enabled))
        if key in seen:
            continue
        seen.add(key)
        exe = tmp / f"probe_{index}"
        flags = [f"-D{macros[fid]}={1 if fid in enabled else 0}" for fid in macros]
        cmd = [cc, "-std=c11", "-Wall", "-Wextra", "-Werror", f"-I{ROOT / 'src' / 'core'}",
               *flags, str(probe), "-o", str(exe)]
        build = subprocess.run(cmd, capture_output=True, text=True)
        if build.returncode != 0:
            print(f"[FAIL] {name}: compile failed\n{build.stderr}")
            failures += 1
            continue
        run = subprocess.run([str(exe)], capture_output=True, text=True)
        got = run.stdout
        top, pages, disp, shoot, pbe, vid_pages = expected_layout(enabled)
        want = render_expected(top, pages, disp, shoot, pbe, vid_pages)
        packing_ok = (
            all(len(p) == 6 for p in pages[:-1])
            and len(pages) == (len(top) + 5) // 6
            and sum(len(p) for p in pages) == len(top)
        )
        cfg_ok = "GRP_CFG" in top and pages[-1][-1 if "PTP_RAW" not in top else -2] == "GRP_CFG"
        if run.returncode != 0 or got != want or not packing_ok or not cfg_ok:
            print(f"[FAIL] {name}\n  enabled: {sorted(enabled)}\n--- got ---\n{got}--- want ---\n{want}")
            failures += 1
        else:
            print(f"[PASS] {name}: {len(pages)} pages, {len(top)} rows")
    print(f"\n{len(seen) - failures}/{len(seen)} menu layout scenarios passed")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
