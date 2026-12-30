# Z-Moves

21 招式的程序化编排源码。ID 使用主系列招式编号；通用 Z 招式的物理／特殊编号共用一个预设。冰、虫、飞行是暂定版。

入口见根目录 `presets.json`。合成器以 320×180 像素、原演出帧、施法点、目标点和实际命中点为输入，输出透明的 `back`、`front` 与显示位置。

- 纯程序化核心：水 Z 的 `water_z/breaker63.gd`，飞行 Z 的 `z_basin63.gd` 与 `z_live/flying/kernel.gd`，地面 Z 的 `z_live/ground_approved/`。
- 其他编排保留原图集接口及帧参数，须由调用者按同名路径提供自有或 PixelFX 生成的图集。专属 Z 还需要调用者提供角色素材。本仓库不含图集、角色、美术或音频。
- 冰 Z 的 `native/ice_beam.cpp` 已加入 C++ 构建，独立接口 `int gba_vfx_z_ice_rgba(uint64_t packed, uint8_t* rgba, size_t len)`，双层 RGBA 缓冲共 460800 字节。GDScript 的 `native_ctl` 回调接受 91 和 packed，将该缓冲 DEFLATE 后返回 Base64。其余冰冻图集可在 PixelFX 工程的 ice 模块中使用 `generators/freeze.js` 配合上游 core 和 _lib.js 生成。

GDScript 编排仅是可选集成层；C++ 核心可独立使用。MIT 和第三方署名见根目录。

纯程序化水 Z 不需要加载任何图集：

```gdscript
var fx = preload("z_moves/water_z/hydro.gd").new()
var frame = fx.render("water", 120.0, Vector2(90,110), Vector2(210,100),
    Vector2i(18,105), Vector2i(90,100), true, Vector2(210,100))
```
