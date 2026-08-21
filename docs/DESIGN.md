# Lumina 版本设计与能力演进

> 文档定位：定义 Lumina 各主要版本的目标、范围、非目标和验收标准。
>
> 本文不维护具体任务完成状态；实际进度以对应版本的 Roadmap 和 Milestone 文档为准。

## 1. 产品愿景

Lumina 的长期目标不是成为功能最庞大的通用引擎，而是成为一套架构清晰、便于扩展，并具有高品质风格化渲染能力的现代游戏开发工具。

总体演进分为三个阶段：

| 版本 | 核心目标 | 一句话概括 |
| --- | --- | --- |
| **v1：Engine Foundation** | 建立可运行、可编辑、可渲染场景的现代引擎骨架 | **让引擎跑起来** |
| **v2：Production Runtime** | 引入现代图形 Backend，补齐游戏运行时和资源生产能力 | **让游戏做出来** |
| **v3：Stylized Engine** | 集中发展高品质风格化渲染与完整创作工具链 | **让游戏变得惊艳** |

版本划分用于控制范围，不代表架构到某个版本才开始考虑。特别是：Stylized Rendering 在 v3 集中实现，但 Material、Shader、Render Graph 和 Asset 的早期设计必须为它保留扩展空间。

## 2. 版本开发原则

1. 每个 Milestone 都必须可编译、可运行、可验证。
2. 优先完成完整纵向流程，再扩充功能广度。
3. 使用一个 Backend 验证上层架构，不在早期并行维护多个未稳定实现。
4. v1 优先架构正确和工具闭环，不以生产级画质为发布条件。
5. v2 优先选择 Vulkan 或 DirectX 12 中的一个作为主 Backend，完整打通后再考虑第二个。
6. v3 的特色渲染建立在稳定的 Scene、Asset、Render Graph、RHI 和 Editor 工具链之上。
7. 每个版本必须明确非目标，防止范围持续膨胀。

## 3. Lumina v1：Engine Foundation

### 3.1 版本目标

Lumina v1 是一个可以运行、可以编辑、可以保存场景，并能显示基础 3D 内容的现代引擎基础版。

目标流程：

```text
Lumina Editor
    ↓
创建或打开 Project
    ↓
创建 Scene
    ↓
Entity + Component
    ↓
Renderer Frontend
    ↓
Render Graph
    ↓
RHI
    ↓
OpenGL Reference Backend
    ↓
显示基础 3D 场景
```

v1 的重点是架构闭环：Runtime、Scene、Asset、Renderer 和 Editor 能够协同工作，而不是追求复杂画质。

### 3.2 核心范围

#### Foundation

```text
CMake / ThirdParty
Core / Utilities
Application / Main Loop
Window / Input / Event
Layer System
Math
```

#### Rendering Foundation

```text
Renderer Lifecycle
RHI
OpenGL Reference Backend
Render Graph Framework
Buffer / Texture / Sampler
Shader / Pipeline / Descriptor
SwapChain / Render Target / Render Pass
基础 Mesh / Material
基础 Forward Rendering
Editor Viewport
```

#### World and Data

```text
ECS
Scene
Transform
Camera
MeshRenderer
Light
Hierarchy
Scene Serialization
AssetHandle / Registry / Cache 基础
Texture / Mesh / Shader 基础导入
```

#### Editor Foundation

```text
ImGui / DockSpace
Hierarchy
Inspector
Viewport
Content Browser
Console
基础 Selection / Gizmo
Project 创建与打开
```

### 3.3 OpenGL 在 v1 的定位

OpenGL 仅作为 v1 的参考和测试 Backend：

- 验证 Renderer → RHI → Backend 的完整调用链。
- 支撑 Render Graph、Scene、Asset 和 Editor 的开发。
- 保证基础功能正确、稳定、易调试。
- 不要求模拟 Vulkan/DirectX 12 的全部显式 API 行为。
- 不追求长期高性能优化或完整现代 GPU 功能。

RHI 在 v1 阶段属于 Experimental。它能够支撑 OpenGL 和上层系统，但在 Vulkan/DirectX 12 Backend 落地后仍允许根据真实显式 API 需求调整。

### 3.4 v1 画质范围

v1 必须具备：

```text
显示基础 Mesh
Material 参数和纹理绑定
Camera
基础方向光或简单光照
基础 Forward Renderer
Scene View / Game View
```

以下可以作为演示增强，但不作为 v1 架构完成的硬性阻塞条件：

```text
简单 Metallic/Roughness PBR
单方向光 Shadow Map
Skybox / HDRI
基础 Post Process
```

即使实现这些功能，v1 也不承诺生产级 PBR、复杂阴影或最终画质。

### 3.5 v1 非目标

```text
Vulkan 与 DirectX 12 同时落地
生产级高性能 Renderer
复杂多线程渲染
完整物理、动画、音频、导航
完整脚本语言和 Gameplay Framework
动态插件热卸载
完整 Shader Graph / Material Graph
GPU Driven / Bindless / Mesh Shader
高品质 Stylized Rendering
```

### 3.6 v1 验收标准

v1 完成时，应可以演示：

```text
启动 Lumina Editor
→ 新建或打开 Project
→ 创建 Scene
→ 创建 Camera、Light、Mesh Entity
→ 在 Viewport 中显示场景
→ 修改 Transform 和基础 Material
→ 保存 Scene
→ 关闭并重新打开
→ 正确恢复并运行场景
```

同时满足：

- Runtime 不依赖 Editor。
- Renderer 和 Render Graph 不绕过 RHI 调用 OpenGL。
- GPU 资源在 Device/Context 之前释放。
- Resize、最小化、关闭和重新打开流程稳定。
- 每个主要模块拥有基础测试或可重复验证样例。

## 4. Lumina v2：Production Runtime

### 4.1 版本目标

Lumina v2 将 Lumina 从“架构基础版”推进为能够支撑实际游戏开发的运行时。

v2 有两条主线：

```text
现代图形基础
+
游戏与资源生产能力
```

由于范围较大，建议分阶段交付，而不是作为一个不可拆分的大 Milestone。

### 4.2 v2.0：Modern Graphics Foundation

首先选择 Vulkan 或 DirectX 12 中的一个作为主 Backend。

```text
Modern Graphics Backend
├─ Instance / Adapter / Device
├─ Queue / Command Recording
├─ SwapChain Images
├─ Multi-frame Synchronization
├─ Explicit Resource State
├─ Descriptor Management
├─ Graphics / Compute Pipeline
├─ Shader Compilation / Reflection
├─ Upload / Staging
├─ GPU Timestamp / Debug Marker
└─ Render Graph Backend Execution
```

目标不是保持与 OpenGL 内部实现一致，而是使用现代 Backend 反向验证和修正 RHI 抽象。

建议流程：

```text
Triangle
→ Buffer / Texture
→ Descriptor / Pipeline
→ SwapChain / Multi-frame
→ Render Graph
→ Mesh / Material
→ Editor Viewport
```

只有第一个现代 Backend 稳定后，再评估是否在 v2.x 加入另一个 Backend。

### 4.3 v2.1：Asset Production

```text
完整 Asset Database
Importer
Cooker
Dependency Tracking
Resource Hot Reload
异步加载
版本和缓存管理
Build / Packaging Pipeline
```

目标是把 Editor 中的源资产可靠地转换为 Runtime 可消费的数据，并支持项目构建和发布。

### 4.4 v2.2：Gameplay Runtime

按项目需要逐步加入：

```text
Physics
Audio
Script
Animation
Navigation
Prefab
Gameplay Tag / State 基础
```

这些系统应建立在 Scene/ECS 和 Asset Pipeline 之上，并保持可选、模块化的依赖关系。

### 4.5 v2 渲染范围

v2 应将基础画面能力推进到可用于实际项目：

```text
稳定 Forward 或 Forward+
基础 PBR
基础 Shadow
Sky / Environment
基础 Post Process
GPU Profiling
Render Graph Resource Management
```

但复杂 Stylized Rendering 仍不是 v2 的中心目标。

### 4.6 v2 非目标

```text
同时追求 Vulkan 和 DirectX 12 的所有高级功能
完整 AAA 渲染特性集合
所有系统动态插件化
Nanite、Virtual Shadow Map 等大型专项技术
最终品质的 Stylized Renderer
```

### 4.7 v2 验收标准

```text
使用现代 Graphics Backend 稳定运行 Editor 和 Runtime
→ 导入真实项目资产
→ 创建包含基础 Gameplay 的场景
→ 支持资源重载和项目构建
→ 生成可独立运行的游戏版本
```

## 5. Lumina v3：Stylized Engine

### 5.1 版本目标

Lumina v3 集中发展引擎的核心差异化能力：高品质风格化渲染与配套创作工具。

### 5.2 Stylized Rendering

可根据实际项目选择重点方向，而不是一次实现全部效果：

```text
Anime / NPR
Toon Lighting
Ramp Shading
Outline
Hair
Skin
Water
Cloud / Sky
Ink
Watercolor
Chinese Painting
Stylized Post Process
```

每项技术都应同时考虑 Runtime、Material、Asset、Render Graph 和 Editor 参数编辑体验。

### 5.3 Rendering Technology

在实际需求和性能数据支持下演进：

```text
Render Graph Optimization
GPU Driven Rendering
Clustered Lighting
Bindless Resources
Mesh Shader
Advanced Shadow
Large World / Streaming
GPU Culling
Advanced Profiling
```

Virtual Shadow Map、Nanite 类技术属于探索项，不作为 v3 的默认完成条件。

### 5.4 Editor Toolchain

```text
Material Graph
Shader Graph
Node Editor
Terrain
Foliage
VFX Tools
Renderer Debugger
Frame / GPU Profiler
Stylized Material Authoring
Packaging and Optimization Tools
```

### 5.5 v3 验收方向

v3 不应只以“实现了多少效果”衡量，而应通过代表性 Demo 验证：

```text
明确且统一的美术风格
可由美术人员在 Editor 中调整
稳定的现代 Backend 性能
完整的资源生产流程
可诊断、可分析、可迭代
```

## 6. 图形技术演进

```text
v1
OpenGL Reference Backend
→ 验证 RHI、Render Graph 和上层系统

v2
Vulkan 或 DirectX 12 Primary Backend
→ 验证显式同步、资源状态和现代渲染架构
→ 根据需要再加入第二个现代 Backend

v3
Modern Backend Optimization
→ GPU Driven、Bindless、Mesh Shader 等按需求演进
→ 支撑 Stylized Renderer
```

重要原则：

- OpenGL 实现可以简单，但不能把 OpenGL 类型和状态模型泄漏到 RHI。
- RHI 不追求封装所有图形 API 的全部能力，而是服务 Lumina Renderer 的真实需求。
- 现代 Backend 是 RHI 稳定化的重要验证阶段。
- 不为了同时兼容多个 Backend 而把公共接口降级为最低能力集合。

## 7. Material 与 Stylized 的前置设计

虽然 Stylized Renderer 在 v3 集中开发，Material 系统从 v1 开始就应保持可扩展：

```text
Material
├─ Shader / Pipeline
├─ Parameter Block
├─ Texture Bindings
├─ Render State
├─ Pass / Technique
└─ Feature Keywords
```

PBR 是一种 Material Model，而不是 Material 抽象本身。未来 Toon、Hair、Water、Ink 等模型应能复用相同的 Asset、Shader、Render Graph 和 Editor 基础设施。

## 8. Module 与 Plugin 演进

```text
v1：模块边界和独立构建目标
v2：可选模块、Importer 和 Backend 的可配置组合
v3：根据实际需求发展运行时插件和工具插件
```

不提前承诺：

```text
稳定的跨编译器 C++ Plugin ABI
所有系统动态加载
任意模块热卸载
运行中无状态迁移的全引擎热重载
```

插件化是一种部署和扩展机制，不能替代正确的模块职责与依赖设计。

## 9. 进度与文档约定

Roadmap/Milestone 文档状态标记统一使用：

```text
⬜ 计划中
✅ 已完成（Roadmap计划项）并验证
☑️ 已完成（Milestone新增项）并验证
⏳ 未来开发
```

注：Roadmap 中只表示计划实现项，实际实现项以Milestone 为主 。

Milestone 完成必须同时满足：

```text
代码已集成
可以编译
可以运行
有明确验证方式
已记录已知限制
相关文档与实际实现一致
```

## 10. 范围控制

新功能进入当前版本前，应回答：

1. 它是否服务当前版本的核心目标？
2. 它是否有可独立验证的最小实现？
3. 它会不会迫使尚未稳定的模块提前过度抽象？
4. 它是否可以推迟而不阻塞完整纵向流程？
5. 它的 ownership、lifetime 和模块依赖是否明确？

如果一个功能主要服务未来版本，应先记录设计约束，而不是立刻实现完整系统。
