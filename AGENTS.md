# AGENTS.md

Lumina 是一个使用 C++ 开发的现代游戏引擎，核心特色是风格化渲染（Stylized-Render）。

## 修改代码前

必须：

- 阅读 `docs/ARCHITECTURE.md`、`docs/DESIGN.md`、`docs/RULES.md`
- 生成代码时风格和现有保持一致
- 查看相关 Milestone 文档，位于 `docs/Lumina vx/Lumina vx RoadMap.md`、`docs/Lumina vx/Milestone....md`
- 理解当前模块的职责和依赖关系
- 明确对象的 ownership 和 lifetime
- 保持现有抽象边界

禁止：

- 为了方便访问对象而破坏封装
- 绕过 RHI 抽象层直接调用 Backend API
- 将 Backend-specific 类型泄漏到 RHI 层
- 在不了解整体架构的情况下进行大规模重构