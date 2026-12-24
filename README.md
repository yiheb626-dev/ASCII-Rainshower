# 驟雨の狭間 / Rainshower V3.1

这是一部黑、白、蓝三色的 ASCII 音乐动画。全长约 3 分 46.57 秒。画面含快速明暗切换、强闪光和旋转镜头。

## V3.1 修改记录

| 时间 | 画面变化 |
| --- | --- |
| 0:13 | 片名逐字闪入后保持居中大字，约 0:16.63 退场。 |
| 0:45–1:24 | 雨幕主体段的基础采样密度降低 55%，近景粗雨线再单独减量。保留下落方向和拖尾。 |
| 2:26–2:34 | 去掉持续压暗，沿断桥与涡旋做两拍一切的跟拍，最后切入钢索上的雨珠。 |
| 2:35–2:36 | 俯拍特写提前两秒，保持 60 帧。2:36 直接进入第一颗悬浮水珠，其余三组记忆按原时点入场。 |
| 3:20–3:34 | 楼层和窗格分批落位，桥塔回正，钢架与路面先后锁合，主缆张紧，灯光沿桥面扫过。约 3:36.63 回到旅人。 |
| 3:42 | 旅人、桥与日光的字符在约 0.55 秒内汇成片尾标题。 |

## 播放

在 Windows 10 或 11 的 64 位系统上，将便携包完整解压后双击 **Rainshower.exe**。若已经在工程目录里，可直接运行该文件。保留同级的 `assets` 和 `src` 目录。两者分别存放音乐、字形与标志，以及运行时使用的着色器。

程序通过 OpenGL 实时生成画面，由 XAudio2 播放声音。请使用支持 OpenGL 3.3 的显卡驱动，建议使用独立显卡。双显卡笔记本可在 Windows 图形设置中将程序指定为高性能应用。播放器不需要网络、Python、FFmpeg、Blender、原版 MP4 或另行安装字体。

| 操作 | 按键 |
| --- | --- |
| 暂停或继续 | 空格 |
| 全屏或还原 | F、F11 或回车 |
| 向前或向后跳 5 秒 | 左右方向键 |
| 暂停并逐帧退进 | 逗号、句点 |
| 调整音量 | 上下方向键 |
| 从头开始 | R 或 Home |
| 退出 | Esc 或 Q |

数字键 1 至 9 的定位点依次为开场、第一段 Build Up、标志、倒置城市、风中的城市、悬停前、风眼空镜、第二段 Build Up 和重建。

在 PowerShell 中还可以指定起始秒数。没有音频设备时，可使用静音模式。

```powershell
.\Rainshower.exe --start 117.32
.\Rainshower.exe --start 154.7 --silent
```

## 画面和声音

- 程序和成片共用同一个 3840 × 2160 渲染目标。窗口会根据显示器缩放。播放时以音频时钟为准，刷新率受显卡、驱动和显示器影响。成片固定为每秒 60 帧，共 13,594 帧。H.264 压缩和 4:2:0 色度采样会带来细微差异。
- 画面由 C++ 场景和 GLSL 着色器生成。主场景使用 480 × 144 个字符格，水面反射与场景深度单独渲染。两枚标志根据局部亮度在 ASCII 字符上反相。字幕使用更小的字符格保留细笔画。除片头大标题外，落定后的可见字高以参考片同类文字的 105% 为目标，字形、假名、标点与抗锯齿会造成小幅差异。
- 使用提供的 Silentroom《Rainshower》M4A。成片复制原 AAC 音频流，程序使用其解码得到的 44.1 kHz 双声道 PCM。两者采用相同的 3,071 采样点偏移。原版视频仅用于分析，运行和编码均不读取它。
- 诗文取自 Gottfried Keller《Abendregen》。原片中的诗句保留了彩虹意象，结尾画面采用穿云日光。音乐和标志的权利归相应权利人所有。

## 镜头索引

| 时间 | 画面 | 主要文件 |
| --- | --- | --- |
| 0:00–0:23 | 水滴、回弹水柱、波纹、城市空镜及旅人 | `splash.hpp`、`optics.glsl`、`shots.hpp` |
| 0:23–0:46 | 桥面破碎、涡旋、两枚标志和穿越水膜 | `bridge.hpp`、`vortex.hpp`、`ink.glsl` |
| 0:46–1:49 | 列车、雨幕、窗灯、飞鸟和断环 | `district.hpp`、`gale.hpp`、`rain.glsl` |
| 1:49–2:25 | 悬停、输电塔、城市碎裂、切片和空间坍缩 | `conductors.hpp`、`vortex.hpp`、`monsoon.glsl` |
| 2:25–2:36 | 断桥、悬索及最后 60 帧的俯拍特写 | `afterstorm.hpp`、`tremor.glsl` |
| 2:36–3:20 | 四组倒影和分裂、第二次风暴及收束 | `optics.glsl`、`vortex.hpp`、`monsoon.glsl` |
| 3:20–3:42 | 城市归位、主缆张紧、河湾、日光和背影 | `city.hpp`、`bridge.hpp`、`afterstorm.hpp` |
| 3:42–片尾 | 上一镜的字符在标题笔画上汇合 | `title.hpp`、`morph.vert`、`morph.glsl` |

## 从源码构建和检验

只有开发、再编码和检查工具需要下面的环境。编译使用含 Windows SDK 兼容头文件、XAudio2.9 和 OpenGL 扩展声明的 64 位 MinGW-w64 g++。在项目根目录运行 `build.cmd`。修改 GLSL 后重启程序即可。修改 C++ 或生成的 `src/cuts.hpp` 后重新编译。

便携包已带有所有生成资产。再生成字库时，`tools/type.py` 需要 Pillow、NumPy 以及该脚本列出的 Consolas Bold、Noto Serif SC、Arial、Times New Roman 和游ゴシック字体。音频分析脚本 `tools/score.py` 使用随包 M4A 生成 PCM 与四频段包络。`tools/cuts.py` 根据 174 BPM 节拍和局部瞬态生成三个分段镜头表。

渲染和验收工具需要 Python、NumPy、SciPy、Pillow。请把带有 h264_nvenc 和所需滤镜的 FFmpeg 放在 PATH 中，或将 FFMPEG 环境变量指向它。默认编码使用 NVIDIA 显卡。完整解码测试默认用 CUDA，设置 CPU_VERIFY=1 可改用 CPU 解码。

```powershell
.\build.cmd
python tools/continuity.py
python tools/look.py review 480 3 31.50 37.55 92.10 122.25 155.62 220.30
python tools/inspect_film.py 117 134
python tools/render.py output/review-4K60.mp4 --start 117.32 --length 16.55
python tools/render.py output/master-4K60.mp4
python tools/verify.py output/master-4K60.mp4
```

`tools/render.py` 会拒绝覆盖已有结果。预览图和分析数组写入 `_work`。成片单独交付，便携包包含实时播放器、资产和源码。
