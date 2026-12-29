# macOS 原生一键注入 App（A7R3 一键注入.app）

> **这是一款仅面向 Apple Silicon（arm64）Mac 的图形化一键注入工具，纯 RAM 注入、非固化版（不写相机 Flash / NAND）。**

适用相机：**Sony ILCE-7RM3（α7R III），固件 v3.10**。最低系统：**macOS 12**。

`macos/` 提供一个原生图形界面 App（AppKit 宿主 + SwiftUI 视图；源码、图标、`Info.plist` 与 `build_app.sh`），把仓库已有的纯 RAM 部署流程包成桌面 App，当前只构建 / 签名并实测了 **Apple Silicon（arm64）**。
它是 **USB 纯 RAM 一键注入**，**不是 SD 卡固化入口**，不写相机 Flash / NAND；重启相机或断电后注入内容即清空，原厂菜单恢复。

**当前版本 v2.5.0（配套上游 `v3.4`，提交 `64902c8`）**：界面按「拾影」风格重做（暖纸色浅色 / 暖黑深色，朱砂强调色），并支持**功能自选注入** —— 启动时读取上游 `tools/features_manifest.json`（v3.4 共 27 项功能：新增「白平衡增强套件 `wb_ext`」「USB 3.0 PTP RAW 直出 `ptp_raw`」），内置完整 27 / 摄影 19 / 视频 14 / 精简 7 四套预设，也可以逐项勾选；勾选时自动补齐依赖，取消时联动移除不再需要的模块。未勾选的模块不参与编译、不注入，只留下上游的零开销空桩；构建 Tab7 菜单树时按功能宏裁剪，**未勾选的功能、其二级子菜单以及因无可见项而变空的分组都不会出现在机内「拓展菜单」里**（不再是灰色保留）；「设定保存与重置」组（自动保存设置到卡 / 立即保存全部设置 / 恢复全部默认设置）始终保留。v3.4 上游菜单改为分组菜单（显示增强、拍摄增强、对焦包围、双重曝光、白平衡增强、视频增强、回放增强、LUT、音效、菜单触摸、曝光补偿、5GHz Wi-Fi、60fps 取景、屏幕校色、圆盘菜单、设定保存与重置、USB RAW 直出）；本版本保留上游分组与顺序，把有可见项的分组 / 子菜单 / 功能按固定顺序排成每页最多 6 行、除末页外全部撑满。关于页面明确声明 **「配套上游版本：v3.4（提交 64902c8）」** 与上游仓库 `Kevin2651486613/a7r3-ram-extension-menu`。App 继续内置完整的 Python 3.14.7 运行时（解释器、标准库、OpenSSL、`deps/python` 三个依赖），客户电脑不再需要安装 Python；同时随构建附带 **《客户首次打开与放行指南》**，用于指导小白客户通过 Gatekeeper 首次放行。

> [!CAUTION]
> 本项目会通过 USB Service Mode 与运行中的相机进程交互。开始前请完整阅读 [DISCLAIMER.md](../DISCLAIMER.md) 与 [CONTRIBUTING.md](../CONTRIBUTING.md)；风险自担，只在 ILCE-7RM3 固件 v3.10 的测试场景使用。

## 验证记录

### v1.0.0 真机验证（2026-12-26，由 Hxxx 完成）

| 项目 | 结果 |
| --- | --- |
| 相机 / 固件 | ILCE-7RM3，v3.10 |
| 主机 | Apple Silicon（arm64），macOS 15.8.4 |
| 流程 | 一条龙：Mass Storage（054c:0bff）→ 一次管理员授权 → Service Mode（054c:0336）→ 普通用户部署 |
| 部署结果 | 控制台 19 项 `[OK]`，最终显示「✓ 部署完成」；相机 `MENU` 出现第 7 大类「拓展菜单」 |
| 构建 | 干净上游源码 full profile（25/25 功能）；App 本地 ad-hoc 签名并通过 `codesign --verify --deep --strict` |
| 界面自检 | 无相机状态、刷新、白色 / 黑色 / 跟随系统三种外观及持久化、打开日志 |

### v2.5.0 本地纸面 / 离线验证（2026-12-27，尚未真机验证）

| 项目 | 结果 |
| --- | --- |
| 配套上游 | `upstream/v3.4`（tag `v3.4`，提交 `64902c8`）；`features_manifest.json` 共 27 项功能：完整 27 / 摄影 19 / 视频 14 / 精简 7，新增 `wb_ext` 与 `ptp_raw`（两者均 `requires_kmod`） |
| 构建 | `macos/build_app.sh` 成功：四套内置变体 `full/photo/video/lite.so` 全部预编译成功，Swift 编译通过，`codesign --verify --deep --strict` 通过；App 约 **77 MB**（`python-runtime` 约 54 MB，`variants` 约 2.8 MB，`repo` 约 8.8 MB） |
| DMG 安装镜像 | `macos/build_dmg.sh` 成功生成 **`A7R3 一键注入 v2.5.0.dmg`**（约 26 MB，UDZO 压缩）：只读挂载验证包含 App、「应用程序」→ `/Applications` 符号链接、`.background/background.tiff`（720×460 + @2x）与 `.DS_Store`；挂载卷内的 App 通过 `codesign --verify --deep --strict` 并跑出 `--self-test` **113/113**；Finder 图标视图截图见 `screenshots/dmg-v2.5.0.png` |
| 菜单裁剪与翻页测试 | 重写 `tools/test_menu_layout.py` 适配 v3.4 分组菜单：覆盖 4 套预设、全 27 个功能单选项（含依赖闭包）、空选择、`frame_mask+video_mod`、`video_mod+focus_bracket`、`pb_focus` 不依赖 `pb_wave`、仅后台非菜单功能等场景，共 **35/35 通过**。逐场景核对顶级页 / 显示增强 / 拍摄增强 / 回放增强 / 视频增强各子页的可见项，断言除末页外每页满 6 行、`GRP_CFG` 恒在；完整预设 3 页 17 行、摄影 3 页 15 行、视频 2 页 12 行、精简 2 页 8 行 |
| 内置自检 | `A7R3Injector --self-test` **113/113 通过**：27 项功能、27/19/14/7 预设、`wb_ext`/`ptp_raw` 内核模块判定、四套变体真实实现 / 空桩符号大小、自定义组合现场编译、内置 Python 运行时，以及版本与上游声明（`2.5.0` / `Kevin2651486613/a7r3-ram-extension-menu` / `v3.4` / `64902c8`） |
| 上游源码缺口处理 | 公开的 v3.4 源码 `src/modules/a7r3_ptp_raw.c` 引用 `experiments/phase1c_ptp_raw/a7r3_dma_abi.h`，而 `experiments/` 被上游 `.gitignore` 忽略、仓库没有该文件；本仓库依据 `prebuilt/a7r3_dma.ko` 的 ioctl 与 `tools/pc_ptp_raw.py` 的结构体布局，把 ABI 头文件和结构体定义落到 `src/modules/a7r3_dma_abi.h` 并改 include，交叉编译通过。**这是按逆向信息重建的头文件，只经过编译验证，PTP RAW 功能尚未真机测试** |
| 未覆盖 | 未连接相机做真实注入；未覆盖 Intel Mac、macOS 12–14、SIP 启用环境、其他机型或固件；v3.4 新增 `wb_ext` / `ptp_raw` 及分组菜单裁剪未上机验证 |


### 上游 `main` 核对说明（`a7r3_dma_abi.h`）

对本 PR 里唯一一处补上游 v3.4 源码缺口的改动做如下核对（2026-12-29，上游 `main` 为 `a990445`，v3.4 为 `64902c8`）：

- `main`（`a990445`）不含 `src/modules/a7r3_ptp_raw.c`，也不含 `a7r3_dma_abi.h`（`git ls-tree -r --name-only a990445 | grep -E 'a7r3_dma_abi|a7r3_ptp_raw'` 无输出）；这两项只来自 `feat/native-tab7-a1`（`64902c8`）的 v3.4。
- `64902c8` 的树里有 `src/modules/a7r3_ptp_raw.c`、`a7r3_ptp_raw.h`，但没有它引用的 `experiments/phase1c_ptp_raw/a7r3_dma_abi.h`。上游 `.gitignore:63` 忽略整个 `experiments/`，该头文件不在公开 v3.4 树中。原样编译报：`src/modules/a7r3_ptp_raw.c:7:10: fatal error: '../../experiments/phase1c_ptp_raw/a7r3_dma_abi.h' file not found`。
- 因此本 PR 对 v3.4 的 `a7r3_ptp_raw.c` 只改了第 7 行 include 路径，没有改任何功能代码。`a7r3_dma_abi.h` 是新增的、只服务于 v3.4 `ptp_raw` 的 ABI 头，不来自 `main`，也没有改动 `main` 的任何已有文件。
- 重建依据（均可在仓库内复核）：
  - `tools/pc_ptp_raw.py:122` 把回包 `<6I` 解成 `magic, dma_size, max_chunk, slots, stride, flags`；`:162-168` 的 payload 前 5 个 `u32` 是 `write_seq, armed, last_pa, last_bytes, count`，随后是 `min(count, 128)` 条、每条 16 字节的 `seq, pa, bsz, ts_ms` → `A7R3_DMA_SLOT_CAP 128` 和 `struct a7r3_dma_slots_info` 的 5×u32 + 128 槽位。
  - `tools/pc_ptp_raw.py:38`：`CRAW_FRAME_BYTES = 42560000  # 8000 x 5320`。
  - `src/modules/a7r3_ptp_raw.c:759` 在 `send_buf + 28` 写入 `A7R3_CRAW_SLOT_STRIDE`（`0x02a00000`）。
  - `prebuilt/a7r3_dma.ko` 的 `dma_dev_ioctl` 字面池（文件偏移 `0xe38` / `0xe40`）为 `0x88144102`（`A7R3_DMA_IOC_SLOTS`）/ `0xc0144101`（`A7R3_DMA_IOC_COPY`）；字符串里有 `/tmp_bt/a7r3_dma`。
- 验证边界：只做了 AArch64 交叉编译（`full` / `photo` 等）验证，**没有真机验证 PTP RAW**。如果上游之后把原始 `a7r3_dma_abi.h` 或正式 ABI 头公开 / 合并，应优先用官方版本替换本文件并恢复原 include。

### v2.4.0 本地纸面 / 离线验证（2026-12-27，尚未真机验证，历史记录）

| 项目 | 结果 |
| --- | --- |
| 构建 | `macos/build_app.sh` 重新构建成功：App 约 **75 MB**，其中 `Contents/Resources/python-runtime` 约 54 MB（Python 3.14.7 解释器 + 裁剪后的标准库 + OpenSSL 3.5.7 `libcrypto/libssl`），`codesign --verify --deep --strict` 通过 |
| 内置运行时自检 | `A7R3Injector --self-test` **107/107 通过**：新增 4 项断言（内置解释器存在且可执行、标准库已打包、`libpython` 已打包、用内置解释器以 `PYTHONHOME`=bundle 独立导入 `usb/Cryptodome/keystone/ssl` 并做 AES 自检），且该烟雾测试中 `sys.prefix` 必须等于 App 内 `python-runtime` |
| 自包含 / 可搬移验证 | 把整个 App 复制到 `/tmp` 后再跑自检仍为 **107/107**；用 `env -i`（不继承开发机任何 Python 环境变量）直接运行副本的 `python-runtime/bin/python3`，`sys.prefix` 指向副本内运行时，Python 3.14.7 + OpenSSL 3.5.7 导入 `usb/Cryptodome/keystone/ssl/hashlib` 成功、AES 加密自检通过；`a7r3_addon_console.py --help` 退出码 0；`otool -L` 扫描运行时内全部 Mach-O 未发现任何 `/Library/Frameworks/Python.framework` 绝对引用 |
| 放行指南 | 新增 `docs/客户首次打开与放行指南.md` 并随构建复制到输出目录（`首次打开与放行指南.md`）与 App 内 `Contents/Resources/首次打开与放行指南.md`；包含系统设置「仍要打开」（macOS 15+）、右键打开（macOS 12–14）、终端 `xattr -dr com.apple.quarantine` 兜底三种放行方法，以及管理员授权与常见问题说明 |
| 未覆盖 | 未连接相机做真实注入；未在完全没有安装过 Python 的干净 Mac 上实测（已用搬移 + `env -i` + `otool -L` 验证自包含）；未覆盖 Intel Mac、macOS 12–14、SIP 启用环境、其他机型或固件 |

### v2.3.0 本地纸面 / 离线验证（2026-12-27，尚未真机验证，历史记录）

| 项目 | 结果 |
| --- | --- |
| 构建 | `macos/build_app.sh` 重新构建成功：预编译 `Resources/variants/{full,photo,video,lite}.so`（均包含新的菜单裁剪逻辑），Swift 编译通过，ad-hoc 签名校验通过 |
| 菜单裁剪与翻页测试 | `python3 tools/test_menu_layout.py` 编译宿主端探针，覆盖四套预设、全部 25 个功能单选项及其依赖闭包、空选择、`frame_mask` / `video_mod` 各自独选与同时选中、仅相册波形等 33 个场景，逐页、逐子菜单核对可见项，并断言**每页最多 6 行、除末页外全部满 6 行**以及**所有场景扁平后的最后三项恒为 CFG_AUTO / CFG_SAVE / RESET_ALL**，33/33 通过（完整 5 页 6/6/6/6/1，摄影 4 页 6/6/6/3，视频 3 页 6/6/4，精简 2 页 6/4）；四套预设及 `frame_mask`、`liro`、`video_mod+focus_bracket` 三个自定义组合均交叉编译成功且 ELF 符号校验通过 |
| 内置自检 | `A7R3Injector --self-test` 103/103 通过：清单加载（25 项、4 预设）、预设依赖闭合、自定义模式（默认全不选、逐项勾选、全选 / 全不选、切回预设退出自定义）、勾选联动、`--no-lut` 判定、4 个内置变体、自定义组合现场编译与临时目录清理 |
| 符号级核实 | 用 `nm -S` 核对各变体的 `install` 符号大小：已选模块为真实实现（>16 B），未选模块为 8 B 空桩；自定义组合 lite+lut+wifi5g（9 项）现场编译产物同理，且体积小于 full 变体 |
| 界面走查 | 实际启动 v2.3.0 App 截图核对：主界面与关于窗口版本号显示 2.3.0，默认完整预设、切换精简预设、点「自定义」进入后默认全不选（0/25 且提示至少勾选一项）、逐项勾选单选一项、点「全选」25/25 仍保持自定义、点「全不选」清空、切回精简后隐藏全选 / 全不选按钮；另核对勾选 / 取消功能时的依赖联动与内存估算刷新、外观切换（跟随系统 / 黑色）与深色配色、界面说明文案为「拓展菜单里只显示已勾选的功能」 |
| 未覆盖 | **未连接相机做真实注入**（无真机测试）；未覆盖 Intel Mac、macOS 12–14、SIP 启用环境、其他机型或固件 |

**尚未覆盖**：Intel Mac；macOS 12–14；SIP 启用环境；其他机型或固件。v2.5.0 的新分组菜单裁剪与上游 v3.4 功能（含 `wb_ext` / `ptp_raw`）的真机注入与相机菜单表现需在真机上复测（目前由宿主端布局测试与交叉编译验证，尚未在相机上实测）。

测试机的 `csrutil status` 为 **disabled**，所以「真机成功」不是 SIP 启用环境下的实测结果。实现本身只使用用户态 IOKit 与 libusb（见下文「权限与 SIP」），不依赖关闭 SIP；欢迎在 SIP 启用环境验证后反馈。

## 使用

已经拿到构建好的 `A7R3 一键注入.app` 时：

1. 相机设置 `MENU → 设置（黄箱子）→ USB连接` 为 **大容量存储（Mass Storage）**，用可靠的数据线直连 Mac 并开机（不要在注入时休眠）。
2. 双击打开 **`A7R3 一键注入.app`**。App 会自动检测 USB 状态（每 4 秒刷新，也可点「刷新状态」）。
   - 未连接：「未检测到相机」，「一键注入」不可用。
   - 已连接：显示 `已连接 · Mass Storage（054c:0bff）` 或 `已连接 · Service Mode（054c:0336）`，此时可以注入。
3. 在「注入功能」里选择要注入的模块：
   - 点预设：**完整 27 / 摄影 19 / 视频 14 / 精简 7**。四套预设的 `.so` 已随 App 内置，不需要本机 LLVM。
   - 点 **「自定义」**：进入自定义模式并默认清空全选（0/27，此时「一键注入」不可用）；列表上方会出现 **「全选」** 与 **「全不选」** 两个按钮，随后可以逐条勾选所需功能。从任一预设上手动改动勾选也会自动进入自定义模式（保留当前改动）；点回任一预设即退出自定义并隐藏这两个按钮。
   - 或直接点功能行逐项勾选 / 取消：勾选时自动补全它的依赖（例如 LUT 需要菜单触摸与状态检测），取消时联动移除不再被需要的模块；顶部实时显示「已选 / 27 项」与预估内存。
   - 未勾选的模块不会编译进 `.so` 的实现，也不会注入相机；同时构建 Tab7 菜单树时会按功能宏裁掉未勾选的功能、未勾选的二级子项，以及因此没有任何可见项的分组，机内拓展菜单里不会出现它们（不再是灰色不可用）。剩下的可见顶层项按固定顺序（显示增强、拍摄增强、各子菜单、菜单触摸、曝光补偿、5GHz Wi-Fi、60fps 取景、圆盘菜单、设定保存与重置、USB RAW 直出）每页最多 6 行、除末页外全部撑满；没有可见项的子菜单也自动隐藏。「设定保存与重置」组始终保留，其中「自动保存设置到卡」「立即保存全部设置」「恢复全部默认设置」三项固定按此顺序排列。没有独立菜单项的功能（如音频位置、手势、AI 桥接、DISP 左侧栏状态检测）只影响后台逻辑，不会在菜单里多出条目。
   - 若组合不命中任何预设，点「一键注入」时会按你勾选的集合在临时目录现场编译 `.so`（需要本机可用的 LLVM 与 A7R3 v3.10 固件库；完成后自动清理临时目录，可执行文件仍只在内存中）。
   - 注入与编译产物不固化：`.so` 只写入相机 RAM，不写相机闪存 / NAND；App 的界面偏好（外观、勾选组合）只保存在本机 UserDefaults，便于下次打开恢复。
4. 点 **「一键注入（纯 RAM）」**。
   - 从 Mass Storage 开始时，会弹出**一次** macOS 管理员授权对话框，输入登录密码后 `switch_senser` 把相机切到 Service Mode。
   - 若相机已经在 Service Mode，直接部署，**不弹管理员授权**。
   - 之后状态变成「正在写入相机 RAM…」；请不要关闭相机、拔线、退出 App 或让电脑休眠。
5. 出现 `✓ 注入完成！按相机 MENU → 顶栏第 7 大类「拓展菜单」。` 后，即可在相机上按 `MENU` 使用。
6. 使用完毕：点 **「安全卸载」**，等待「已安全卸载并恢复原生钩子」提示；随后重启相机即可退出 Service Mode、回到正常模式。也可以直接关闭相机电源：RAM 内容清空，原厂菜单恢复。

### 界面控件

| 控件 | 作用 |
| --- | --- |
| 一键注入（纯 RAM） | 执行「切换 Service Mode（必要时）→ 按当前勾选选择或编译 `.so` → 纯 RAM 部署」。与 CLI 的 `deploy --so <变体>` 等价；需要内核模块的组合自动带上 LUT，精简预设 / 纯用户态组合追加 `--no-lut`。未检测到相机或正在注入时不可用。 |
| 刷新状态 | 立即重新执行只读 USB 检测。 |
| 安全卸载 | 仅在 Service Mode 可用：调用 `a7r3_addon_console.py quit` 还原全部原生钩子。当前没有运行中的实例时会提示无需卸载。 |
| 预设：完整 / 摄影 / 视频 / 精简 | 一次选中对应 profile 的全部功能；当前勾选集合与某个预设完全一致时，该预设高亮。 |
| 自定义 | 位于「精简」右侧。点击后进入自定义模式并清空已选（默认全不选），由用户逐条勾选；此时不会自动高亮任何内置预设。 |
| 全选 / 全不选 | 仅自定义模式下显示在功能列表上方。「全选」选中全部 27 项并保持自定义状态；「全不选」清空全部勾选。 |
| 功能行（复选框） | 逐项开关功能。勾选时自动补全 `requires` 依赖；取消时联动取消仅被它依赖的下游功能，不会误删其它仍被需要的依赖。勾选框只反映当前选择，不写任何配置文件。 |
| 注入内容卡片 | 显示当前方案名（预设名或「自定义组合」）与本机 USB 连接状态。 |
| 日志区 / 打开日志 | 注入时在底部实时显示控制台输出；「打开日志」用默认应用打开本次日志文件。 |
| 外观：跟随系统 / 白色 / 黑色 | 右上角菜单选择；默认「跟随系统」，选择保存到本机 `NSUserDefaults`（`com.hxxx.a7r3-injector`），重启 App 后保留。 |

日志在 **`~/Library/Logs/A7R3Injector/last-run.log`**；每次启动 App 会重写该文件。界面下方同时实时显示控制台输出。

**管理员授权只用于第一阶段**：由 `switch_senser` 抓取 0bff 相机的 USB 控制权并发送切换请求（中途失败会释放抓取、重枚举回 Mass Storage）；如果本机 sudo 凭据仍在缓存期，会先静默尝试 `sudo -n`，可用时连这一次弹框也省掉。

## 权限与 SIP

- **不要求关闭 SIP**。没有安装 kext、没有写 `/System`、没有 `csrutil` 操作、没有 launchd / 登录项 / 后台守护。`switch_senser` 只调用用户态 IOKit USBLib（`USBDeviceOpenSeize`、`USBDeviceReEnumerate`、`DeviceRequestTO` 等）与相机的 USB 协议交互，只需要这一次管理员权限。
- 第二阶段（写入相机 RAM）是**普通用户权限**：App 用内置 Python 运行时 + libusb 运行仓库自带的 `tools/a7r3_addon_console.py deploy`。
- App 不申请辅助功能、屏幕录制、输入监控、完全磁盘访问；部署路径不需要联网（`.so`、LUT 包、双显缓存都已带入 bundle）。
- **运行 App 不再需要系统安装 Python**：v2.4.0 起 App 自带 Python 3.14.7（解释器 `Contents/Resources/python-runtime/bin/python3`、标准库、OpenSSL 3.5.7 与 `deps/python` 依赖），运行时把 `PYTHONHOME` 指向 bundle 内的 `python-runtime`；只有内置运行时缺失时才回退到 `A7R3_PYTHON` 或系统 Python 3.10+。自定义组合现场编译仍需要本机 LLVM 与 A7R3 v3.10 固件库（与 Python 无关）。
- 相机进入 Service Mode 后，重启相机或拔线重连即可回到正常 USB 模式；再次使用时重新注入即可。

## 构建（开发者）

普通使用者拿到 App 后不需要执行本节，也不需要 LLVM / pip。

`macos/build_app.sh` 的前置条件：

- macOS 12+ 与 Xcode Command Line Tools（`clang`、`swiftc`、`iconutil`、`sips`、`codesign`）。
- **python.org 官方 framework 版 Python 3.10+**（当前用 3.14.7；脚本会把该 Python 的运行时装进 App，Homebrew 这类非 framework 布局暂不支持），并且所选解释器能导入 `usb`（pyusb）、`Cryptodome`（pycryptodomex）、`keystone`（keystone-engine）；可用 `pip install -r requirements.txt`，或把 `PYTHONPATH` / `A7R3_DEPS_DIR` 指向它们所在的公共父目录。`keystone/libkeystone.dylib` 必须存在。
- `libusb-1.0.0.dylib`。脚本自动探测 Homebrew / MacPorts 常见路径；也可用 `A7R3_LIBUSB_PATH` 指定（支持 `~`）。
- 可选：可用的 LLVM（`clang` + `ld.lld`，如 `~/.local/opt/llvm/bin` 或 `brew install llvm`）与 A7R3 v3.10 固件库。`build_app.sh` 会用 `tools/build_addon.py` 预编译四套内置预设变体（full/photo/video/lite）；缺 LLVM 或固件库时 full 回退到 `build/demo_native_tab7_ram.so`，其余预设将被跳过（运行时改走现场编译，若本机仍无工具链则无法注入该组合）。
- 仓库 `build/` 中已有 `demo_native_tab7_ram.so`、`dual_hud_payload.bin`、`dual_hud_v2_payload.bin`，以及 `prebuilt/a7r3_fl4.ko`、`prebuilt/default-18.bin`。先按 [README 方式二](../README.md#方式二开发者--从源码编译windows--macos--linux) 准备 `.so`；如果本地有编译器但还没生成两个双显缓存：

  ```bash
  # 只读获取 viewStlrec.uxc 并生成 dual_hud_payload.bin 与 dual_hud_v2_payload.bin
  python3 tools/gen_dual_hud_payload.py --from-camera
  ```

  也可以把仓库内置的 `prebuilt/demo_native_tab7_ram.so` 复制为 `build/demo_native_tab7_ram.so` 后使用（App 统一走 `build/` 优先的部署路径）。

路径相关的变量可写入被 `.gitignore` 忽略的 `.env.local`（模板见 `.env.example`），`build_app.sh` 会自动加载；不要把 `.env.local`、固件库或含个人路径的文件提进仓库。

```bash
# 1. 可选：干净的独立 Python 环境装运行依赖
python3 -m pip install -r requirements.txt
# 如需自己交叉编译 .so：brew install llvm libusb

# 2. 打包 App；不传输出目录时写到仓库上一级目录
./macos/build_app.sh
# 也可以指定输出目录： ./macos/build_app.sh ~/Applications
```

产物是 `A7R3 一键注入.app`（v2.5.0 约 77 MB）。`build_app.sh` 会：预编译四套内置功能变体到 `Contents/Resources/variants/`；编译 `tools/macos/switch_senser.c`；编译 `macos/` 下的 Swift 源文件（`main`、`AppDelegate`、`Theme`、`Components`、`FeatureCatalog`、`AppModel`、`RootView`、`AboutView`、`SelfTest`）；用 `macos/AppIcon.png` 经 `sips` / `iconutil` 生成 `AppIcon.icns`；把仓库（排除 `.git` / `.env.local` / `__pycache__`）和三个 Python 依赖、libusb 动态库一起打包；把构建机的 python.org 运行时装进 `Contents/Resources/python-runtime/`（精简标准库、移除 GUI/测试扩展、把 libpython / OpenSSL / hashlib / ssl 的加载路径改成 bundle 内相对路径并重新 ad-hoc 签名）；同时附带 `docs/客户首次打开与放行指南.md` 到 App 与输出目录；清理权限、ad-hoc 签名并做 `codesign --verify --deep --strict`；最后用新构建的 App 替换旧 App。

App 运行时只用到 `Contents/Resources/repo`、`Contents/Resources/variants`、`python-runtime`、`deps/python`、`deps/lib/libusb-1.0.0.dylib`、`bin/switch_senser`；使用内置预设不需要系统 Python、LLVM 或 Sony 固件库，只有自定义组合的现场编译才需要本机 LLVM 与 A7R3 v3.10 固件库。当前是**本地 ad-hoc 签名**，没有 Developer ID / 公证；跨机器分发时请把 App 与 [客户首次打开与放行指南](客户首次打开与放行指南.md) 一起发给客户，按指南放行一次即可（方法 A 系统设置「仍要打开」/ 方法 B 右键打开 / 方法 C `xattr -dr com.apple.quarantine`）；不需要关闭 SIP 或 Gatekeeper。

自检（不碰相机、不弹管理员授权）：

```bash
'A7R3 一键注入.app/Contents/MacOS/A7R3Injector' --self-test
```

生成 DMG 安装镜像（可选）：

```bash
# 默认读取仓库上一级的 A7R3 一键注入.app，并在同目录生成 A7R3 一键注入 v2.5.0.dmg
./macos/build_dmg.sh
# 也可以显式指定 App 与输出目录
./macos/build_dmg.sh '../A7R3 一键注入.app' ~/Desktop
```

`build_dmg.sh` 用 `macos/make_dmg_background.swift` 渲染 720×460（含 @2x Retina）暖纸色背景图，在可写 HFS+ 镜像里放入 App、指向 `/Applications` 的「应用程序」快捷方式与背景图，再用 Finder AppleScript 设置图标视图布局（App 在左、应用程序在右、带「拖入安装」箭头）并写 `.DS_Store`，最后转为压缩 UDZO 镜像。镜像只包含一个 App 副本，首次打开时请先把 App 拖入「应用程序」再按放行指南打开；构建脚本同时把《客户首次打开与放行指南》放到 DMG 旁边。

### 重新生成图标（可选）

`macos/AppIcon.png` 已随源码提交，构建时不需要额外依赖。图标与界面左上角标题字标一致：橙底（`#C0452A`）配暖白宋体「拓」字（`#FFF6EC`）。只有想调整图标才需要 Pillow 运行 `python3 macos/make_icon.py macos/AppIcon.png`（使用 macOS 自带 Songti SC Black；Pillow 仅用于生成图标，不是 App 或构建脚本的依赖）。

## 本次移植改了什么

| 文件 | 内容 |
| --- | --- |
| `macos/main.swift`, `macos/AppDelegate.swift` | AppKit 宿主窗口（含 `--self-test` 入口）、相机状态检测、一键注入、安全卸载、实时日志、外观切换（白色 / 黑色 / 跟随系统）。 |
| `macos/Theme.swift`, `macos/Components.swift` | v2.0.0 起：拾影同款配色（浅色暖纸 / 深色暖黑 / 朱砂强调色）与 SwiftUI 组件（卡片、预设胶囊、复选框行、按钮、底部状态栏）。 |
| `macos/FeatureCatalog.swift`, `macos/AppModel.swift` | v2.0.0 起：读取 `tools/features_manifest.json`，解析预设与依赖、计算传递闭包、生成注入参数与 `--no-lut` 判定、内置变体 / 现场编译产物规划与临时目录清理、`--self-test` 自检套件；v2.4.0 起优先使用 App 内置 `python-runtime/bin/python3` 并把 `PYTHONHOME` 指向 bundle 内运行时，内置运行时缺失时才回退系统 Python；v2.5.0 起读取 `Info.plist` 中的 `A7R3UpstreamRepo` / `A7R3UpstreamTag` / `A7R3UpstreamCommit` 供关于页面声明配套上游版本。 |
| `docs/客户首次打开与放行指南.md` | v2.4.0：给最终客户的首次打开放行指南（Gatekeeper 拦截弹窗说明、macOS 15+ 系统设置「仍要打开」、macOS 12–14 右键打开、终端 `xattr -dr com.apple.quarantine` 兜底、管理员授权与常见问题）；构建时复制到 App 资源与输出目录。 |
| `macos/RootView.swift`, `macos/AboutView.swift`, `macos/SelfTest.swift` | v2.1.0 起：主界面（状态卡、预设 / 自定义与功能勾选列表、底部日志面板）、关于窗口、`--self-test` 入口；v2.4.0 起自检扩展为 107 项断言（含内置 Python 运行时 4 项检查）；v2.5.0 起自检 113 项，关于页面显示「上游仓库：Kevin2651486613/a7r3-ram-extension-menu」「配套上游版本：v3.4（提交 64902c8）」；说明文案为未勾选功能从拓展菜单隐藏。 |
| `src/core/a7r3_menu_layout.h`, `src/modules/a7r3_native_tab7.c` | v2.5.0：按上游 v3.4 分组菜单重做裁剪 —— 依据 `A7R3_FEAT_*` 决定每个分组 / 子菜单 / 功能项是否挂入；分组与子菜单无可见项时整体隐藏；可见顶级项按固定顺序每页最多 6 行（除末页外撑满）打包并动态填充节点指针数组。`GRP_CFG`（设定保存与重置）始终可见，`PTP_RAW` 仅在选择 `ptp_raw` 时出现；显示增强 / 拍摄增强 / 回放增强 / 视频增强的子项各自按功能宏过滤。 |
| `tools/test_menu_layout.py` | v2.5.0：宿主端菜单布局测试（用系统 clang 编译测试探针，覆盖 4 套预设、全部 27 个功能单选、空选择、`frame_mask+video_mod` 等 35 个场景；逐项核对顶级页与显示 / 拍摄 / 回放 / 视频子页，断言除末页外每页满 6 行、`GRP_CFG` 恒在）。 |
| `src/modules/a7r3_dma_abi.h` | v2.5.0 适配上游 v3.4：上游 `src/modules/a7r3_ptp_raw.c` 引用的 `experiments/phase1c_ptp_raw/a7r3_dma_abi.h` 因 `.gitignore` 规则不在公开仓库内；本仓库依据 `prebuilt/a7r3_dma.ko` ioctl 与 `tools/pc_ptp_raw.py` 的结构体布局重建该头文件（`A7R3_DMA_SLOT_CAP=128`、槽位 / 拷贝请求结构、`/tmp_bt/a7r3_dma` 路径等），并把 include 改为 `"a7r3_dma_abi.h"`。仅经编译验证，真机 PTP RAW 未测试。 |
| `macos/Info.plist`, `macos/AppIcon.png`, `macos/make_icon.py` | App 元数据（v2.5.0；含上游配套 repo/tag/commit 键）与图标（橙底白字「拓」印章）；`make_icon.py` 只是图标生成器，不参与构建必需流程。 |
| `macos/build_app.sh` | 一键构建 / 打包 / 内嵌裁剪后的 Python 运行时与放行指南 / ad-hoc 签名脚本。 |
| `macos/build_dmg.sh`, `macos/make_dmg_background.swift` | v2.4.0 起：生成「拖入应用程序」DMG 安装镜像（暖纸色背景 + 2x Retina、Finder 图标布局与 `.DS_Store`、UDZO 压缩），并可旁置放行指南。 |
| `tools/macos/switch_senser.c` | macOS 用户态切换助手：IOKit 抓取 USB 设备 → Bulk-Only MSC INQUIRY → 厂商 `start_senser` 请求 → Senser 协议三轮认证（cmd 1/3/5）→ 轮询到 054c:0336。`--dry` 仅做只读检测。 |
| `tools/env_config.py` | `.env.local` 的 `~` 展开，允许用户相对家目录写路径。 |
| `tools/vendor/pmca/usb/driver/generic/libusb.py` | 支持 `A7R3_LIBUSB_PATH` 指向非 Homebrew 的 libusb；忽略 macOS 15 DriverKit 的 detach `EACCES`。 |
| `tools/ram_loader/build_ram_tools.py`, `tools/build_addon.py` | LLVM 探测兼容 `~/.local/opt/llvm/bin` 与 `LLVM-*`；clang ≥ 19 使用 `--ld-path=`；clang ≥ 20 关闭新增警告。 |
| `tools/deploy_ram.py` | libusb 后端选择；>320 KiB 文件分段上传再在 `/tmp_bt` 合并；`/tmp_bt` 必须为 tmpfs 才继续；写入前只读校验 4 个 v3.10 锚点；保持相机唤醒的 keepalive；macOS 切换提示指向 App / `switch_senser`。 |
| `tools/a7r3_addon_console.py` | `check` 兼容 `A7R3_LIBUSB_PATH`；`open` / `quit` 前确保 `/tmp_bt` 挂载为 tmpfs；不搬入任何下游私有功能模块。 |

本次适配的上游 `v3.4`（`64902c8`）自带 27 项功能；没有搬入下游私有功能（如焦点颜色、快门音效嵌入、LUT 按键等）。除上表说明的 `a7r3_dma_abi.h` 重建外，没有改写上游功能实现；纯 RAM、fail-closed 检查、明文哈希校验与既有钩子还原逻辑不改。

## 故障排查

| 现象 | 处理 |
| --- | --- |
| 一直「未检测到相机」 | 确认用数据线直连、相机开机；USB 模式为 Mass Storage 或 Service Mode；重新插拔后点「刷新状态」；退出可能占用相机的软件（如 Imaging Edge）。 |
| 从 Mass Storage 切换失败 / 提示 exclusive access | 关闭占用相机的软件，重新插拔相机再点一次「一键注入」；确认没有别的进程在访问 054c:0bff。 |
| 切换成功后部署报错 | 看日志与界面提示；多数情况相机会留在 Service Mode，可点「刷新状态」后再次点「一键注入」重试，或断电重启相机后重来。 |
| 弹出管理员授权时点了取消 | 不会切换；可直接再次点「一键注入」。 |
| 安全卸载后相机界面仍像 Service Mode | 这是正常现象：重启相机回到正常模式。 |
| App 首次打开时提示「无法验证开发者」或「已损坏，无法打开」 | 这是未公证 App 的 Gatekeeper 提示：按 [客户首次打开与放行指南](客户首次打开与放行指南.md) 放行一次即可（macOS 15+ 系统设置 → 隐私与安全性 → 仍要打开；macOS 12–14 右键打开；或终端 `xattr -dr com.apple.quarantine '/Applications/A7R3 一键注入.app'`）。不要关闭 SIP。 |
| App 打开时报错 / 无反应 | 运行异常可看 `~/Library/Logs/A7R3Injector/last-run.log`，或在终端运行 `open -W 'A7R3 一键注入.app'` 看错误；若日志提示找不到 Python，说明 App 复制不完整或 `python-runtime` 被删除，请重新完整拷贝 App。 |

更多通用问题见 [README 常见问题与排查](../README.md#常见问题与排查)；纯内存与挂钩安全规则见 [CONTRIBUTING.md](../CONTRIBUTING.md) 与 [DISCLAIMER.md](../DISCLAIMER.md)。
