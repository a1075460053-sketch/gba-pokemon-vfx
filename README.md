# GBA Pokémon Procedural VFX

GBA 风格的 2D 像素特效算法库，核心采用 C++20。

- 招式预设使用标准招式编号。普通招式与 Z 招式分组；冰、虫、飞行 Z 为暂定版。
- 支持坐标、方向、时间、随机种子和命中位置。
- 双层 320×180 RGBA 输出；另有电弧、曲线喷流、角色附着组件。
- C++ 核心不依赖游戏引擎，不包含原作图片、音频或 ROM。

## 构建

Linux，G++ 与 zlib 开发库：

```sh
bash build.sh
```

## 使用

```cpp
#include "effects.hpp"

gba_vfx::Frame frame;
frame.source = {80, 90};
frame.target = {230, 75};
frame.time = 0.3f;
gba_vfx::Image image;
gba_vfx::render(202, frame, image); // Giga Drain
```

按顺序绘制 RGBA 后层、角色与前层。每层 320×180×4 字节。
预设及参数见 [presets.json](presets.json)，C++ 通用接口见 [effects.hpp](effects.hpp)。流体与电弧分别使用 [streams/](streams/) 和 [electric/](electric/) 的专用接口；光墙、反射壁、精神强念和岩崩使用 [gdscript/](gdscript/) 的 Godot 4 接口。
招式编号参考 [Pokémon Showdown 招式数据](https://github.com/smogon/pokemon-showdown/blob/3d04c821e98f0eb57591433cd517e0a25963319e/data/moves.ts)。

```sh
python3 examples/render.py 202 0.3
```

## Z 招式

[z_moves/](z_moves/) 收录 21 种 Z 招式的现有编排与程序化源码。部分编排使用外部生成图集，仓库只提供代码和参数，不含图集；不是 C++ 通用 render 接口的预设。

## License

MIT。电系算法移植自 [PixelFX](https://github.com/patch-gg/pixelfx)，感谢 Patch、Hugo Duprez。原许可证见 [NOTICE.md](NOTICE.md)。

非官方项目，与 Pokémon、Nintendo 无关联。
