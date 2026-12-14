# SuperMario 自研引擎测试工程

在 CLion 中打开仓库根目录，选择 Windows x64 MinGW 工具链和 Debug 配置，运行或调试 SuperMario。使用项目已有的地图、动画图集、角色帧配置与音频。默认开放全部四关，方便直接定位测试场景。

## 操作和调试

主菜单和结算页可用鼠标左键操作。关卡右上角可点击暂停，暂停菜单支持继续、重玩、返回和声音开关。

第一关五连砖从左数第二块问号砖含成长蘑菇。蘑菇会升起、移动、掉落并在碰墙时折返。拾取后加 1000 分，角色变大，可以顶碎普通砖。受到敌人伤害会缩小并短暂无敌，掉坑仍会复位。

| 按键 | 功能 |
| --- | --- |
| 左右方向键或 A / D | 选关、移动 |
| 回车或空格 | 开始、确认 |
| 空格、W 或上方向键 | 跳跃，长按跳得更高 |
| Shift | 加速 |
| S 或下方向键 | 在可进入的管口下管，横向出口向右走 |
| Esc 或 P | 暂停、继续。菜单按 Esc 退出 |
| R / Q | 重玩本关 / 在暂停或结算时返回菜单 |
| M / F2 | 静音 / 切换跳跃音效 |
| F3 | 显示坐标、区域、碰撞体总数和帧率。黄框为角色，绿框为地形，红框为敌人，蓝框为管道触发区 |
| F5 / F6 | 冻结或恢复模拟 / 冻结时推进一个 1/120 秒物理步。窗口和音频继续工作 |

## 测试入口

- `Game/src/Scenes/GameLevel.cpp` 解析关卡，执行角色移动、碰撞、管道、金币和终点判定。断点可放在 `step`、`collide` 和 `enter`。
- `Game/src/Entities/Player/Player.cpp` 读取 `assets/data/player/mario.json` 的小形态帧，处理运动和动画。
- `Game/src/Scenes/MapRenderer.cpp` 通过引擎相机绘制关卡，碰撞用 600 高度的世界坐标，贴图按源图高度换算。
- `Game/tests/RouteTests.cpp` 以固定帧输入测试四关的起点、跳跃与终点，另测问号砖、成长与受伤、受伤复位及第一关地下通道。调整物理参数后，回放可能需要重新录制。
- `Game/tests/CheckRaylibImports.cmake` 检查 MinGW 生成的 EXE，避免 PlaySound 和 CloseWindow 被 Win32 同名导出替代。

```powershell
cmake --build cmake-build-debug
ctest --test-dir cmake-build-debug --output-on-failure
```

最高分和最快时间保存在 `%LOCALAPPDATA%\SuperMario\progress.txt`。优先读取程序旁的 assets，开发构建缺少本地地图时回退到源码资源。中文字体可使用 assets/fonts/ui.ttf 或 Windows 自带中文字体。

## 当前范围

用于本地引擎验证。敌人巡逻及城堡机关为简化行为，问号砖按地图配置区分成长蘑菇（type 3）和金币。其他特殊道具、完整敌人状态、关底战与过关演出尚未实现。
