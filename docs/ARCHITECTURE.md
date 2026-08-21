# Lumina 引擎架构

> 文档定位：描述 Lumina 长期稳定的架构原则、模块边界和依赖方向。
>
> 本文不记录具体开发进度；版本范围参见 `DESIGN.md`，实际完成情况参见各版本的 Milestone 文档。

## 1. 项目定位

Lumina 是一个使用现代 C++ 开发、以风格化渲染（Stylized Rendering）为长期核心竞争力的游戏引擎。

长期技术方向：

```text
Modern C++
Data Driven
Render Graph
ECS
Asset Pipeline
Modular Architecture
Vulkan / DirectX 12
Stylized Rendering
```

Lumina 不以复刻完整通用 3A 引擎为目标，而是优先建立清晰、可扩展、可验证的运行时与工具链，并逐步发展具有特色的风格化渲染能力。

## 2. 核心设计原则

1. **Runtime 与 Editor 分离**：Editor 是 Runtime 的客户端，Runtime 不依赖也不知道 Editor 的存在。
2. **Render Graph 驱动帧渲染流程**：渲染功能通过 Pass 和资源依赖组合，而不是依靠隐式的全局执行顺序。
3. **RHI 保持 Backend-independent**：Renderer 和 Render Graph 不直接调用 OpenGL、Vulkan 或 DirectX 12 API。
4. **ECS 管理世界数据**：Scene 负责实体与组件，Renderer 只消费渲染所需的数据。
5. **数据驱动优先**：场景、材质、资源元数据和导入设置尽量由数据描述，而不是散落在硬编码逻辑中。
6. **明确 ownership 与 lifetime**：接口必须表达对象是拥有、共享还是借用，GPU 资源必须在其 Device/Context 之前释放。
7. **模块化优先，插件化按需演进**：先建立清晰模块边界；只有确有独立部署、可选安装或动态发现需求的功能才发展为运行时插件。
8. **每个阶段都可编译、可运行、可验证**：避免长期堆叠无法集成验证的子系统。

## 3. 总体架构

```text
                         Lumina Editor / Game
                                  │
                                  ▼
┌───────────────────────────────────────────────────────────┐
│ Runtime                                                   │
│                                                           │
│  Project / Scene / ECS / Gameplay                         │
│                    │                                      │
│                    ▼                                      │
│  Renderer Frontend / Rendering Pipeline                   │
│                    │                                      │
│                    ▼                                      │
│  Render Graph                                             │
│                    │                                      │
│                    ▼                                      │
│  RHI                                                      │
└───────────────────────────┬───────────────────────────────┘
                            │
                            ▼
┌───────────────────────────────────────────────────────────┐
│ Graphics Backend                                          │
│ OpenGL（v1 参考后端）│ Vulkan / DirectX 12（现代后端）   │
└───────────────────────────┬───────────────────────────────┘
                            │
                            ▼
┌───────────────────────────────────────────────────────────┐
│ Platform                                                  │
│ Window │ Input │ FileSystem │ Thread │ DynamicLibrary     │
└───────────────────────────────────────────────────────────┘

横向基础设施：Core、Math、Asset、Serialization、Profiler
```

## 4. 依赖规则

架构层级必须体现为单向依赖，而不仅是目录分类。

```text
    Editor / Game
          │
          ▼
   Scene / Gameplay
          │
          ▼
   Renderer Frontend
          │
          ▼
     Render Graph
          │
          ▼
         RHI
          ▲
          │ implements
    Graphics Backend
          │
          ▼
       Platform
```

允许和禁止的关键依赖：

| 依赖关系                      | 规则                                       |
| ----------------------------- | ------------------------------------------ |
| Editor → Runtime              | 允许；Editor 使用 Runtime 提供的能力       |
| Runtime → Editor              | 禁止；Runtime 公共接口不得出现 Editor 类型 |
| Renderer → RHI                | 允许                                       |
| Render Graph → RHI            | 允许                                       |
| RHI → 具体 Backend            | 禁止                                       |
| Backend → RHI                 | 允许；Backend 实现 RHI 接口                |
| Scene → Renderer              | 允许通过明确的渲染提交接口                 |
| Renderer → Scene/ECS 内部实现 | 尽量避免；使用快照、视图或渲染数据接口     |
| Asset → Editor                | 禁止                                       |
| Platform → 上层 Runtime       | 禁止                                       |

## 5. 模块职责

### 5.1 Core

Core 提供不依赖高层系统的公共基础能力：

```text
Build Config
Compiler / Platform Detection
Log
Assert
UUID
Time / Timer
Path / FileSystem 基础
Math
基础 Profiling
```

原则：

- 优先使用可靠的标准库和成熟第三方库。
- Allocator、JobSystem、Reflection、自定义容器等只在出现明确需求时引入。
- 不为了“引擎化”而提前重写 `std::string`、`std::vector` 等基础设施。

### 5.2 Platform

Platform 隔离操作系统和窗口系统差异：

```text
Window
Input
Mouse / Keyboard / Cursor
FileSystem Platform Implementation
Thread
DynamicLibrary
Console
Network（未来）
```

平台实现可以依赖少量 Core 基础设施，但不能依赖 Scene、Renderer、Editor 等高层模块。

### 5.3 Application、Event 与 Layer

Application 管理 Runtime 的顶层生命周期和主循环。

Layer 用于组合相对独立的运行时或工具功能：

- Layer 管理自身拥有的资源。
- Application/LayerStack 管理 Layer 的挂载、卸载和更新顺序。
- Event 从 Platform 进入 Application，再按明确顺序传播到 Layer。
- 遍历过程中发生的 Layer Push/Pop 应在安全点延迟应用，避免迭代器失效。

Layer 不是长期的 Scene 或渲染数据容器；随着 ECS 和 Scene 建立，具体世界数据应进入对应系统。

### 5.4 Asset 与 Resource

需要区分两类概念：

```text
Asset
├─ 面向项目和磁盘数据
├─ UUID / AssetHandle
├─ Importer / Registry / Cache
└─ Mesh、Texture、Material、Scene 等

RHI Resource
├─ 面向 GPU 和图形 Backend
├─ Buffer / Texture / Sampler
├─ Pipeline / Descriptor
└─ 由 RHIDevice 创建并受 GPU 生命周期约束
```

Asset 可以持有或生成 RHI Resource，但二者不能混为同一个生命周期层级。

### 5.5 Scene 与 ECS

Scene 管理世界级数据和实体关系：

```text
Scene
├─ Entity
├─ Transform
├─ Camera
├─ MeshRenderer
├─ Light
├─ Hierarchy
└─ Serialization
```

ECS 负责高效组织组件数据；System 负责行为。Renderer 不应直接控制 Entity 生命周期，而应消费 Scene/RenderSystem 提供的渲染数据。

### 5.6 Renderer Frontend

Renderer Frontend 负责从场景数据构造一帧渲染需求：

```text
Renderer Frontend
├─ Render Scene / Render View
├─ Camera / View Data
├─ Renderable 收集
├─ 可见性与排序
├─ Material / Mesh 提交
└─ 构建 Rendering Pipeline
```

Renderer 负责全局渲染生命周期，但不负责拥有所有场景资源。

### 5.7 Rendering Pipeline

Rendering Pipeline 表达一组渲染策略：

```text
Forward
Shadow
Transparency
Post Process
UI
Stylized Pipeline（未来）
```

这些功能通过 Render Graph 创建 Pass 和资源依赖，而不是直接硬编码全局执行顺序。

### 5.8 Render Graph

Render Graph 是帧渲染流程的组织者：

```text
Pass Declaration
Resource Declaration
Read / Write Usage
Dependency Construction
Topological Scheduling
Resource Lifetime
Pass Culling
Barrier / State Intent
Execution
Debug Visualization
```

Render Graph 声明抽象资源用途，例如：

```text
ColorAttachmentWrite
DepthAttachmentWrite
ShaderRead
StorageRead / StorageWrite
TransferRead / TransferWrite
Present
```

具体 Backend 决定这些用途如何映射为 OpenGL memory barrier、Vulkan image layout/pipeline barrier 或 DirectX 12 resource state。

### 5.9 RHI

RHI 为 Renderer 和 Render Graph 提供 Backend-independent 的硬件接口：

```text
Context / Device
Command Buffer / Command Queue
Buffer / Texture / Sampler
Shader / Pipeline
Descriptor / Binding
SwapChain
Render Target / FrameBuffer
Render Pass
Synchronization（现代 Backend）
```

RHI 原则：

- 公共头文件中不暴露 `GLuint`、`VkImage`、`ID3D12Resource` 等 Backend 类型。
- RHI 描述资源意图和使用方式，不照搬某一个 API 的全部对象模型。
- Backend-specific 扩展必须有清晰边界。
- RHI API 在现代显式 Backend 落地前视为 Experimental，可以根据 Vulkan/DirectX 12 实践调整。

### 5.10 Graphics Backend

Backend 实现 RHI，并且所有具体 API 调用都位于对应目录：

```text
Renderer/Backend/OpenGL
Renderer/Backend/Vulkan（未来）
Renderer/Backend/D3D12（未来）
```

#### OpenGL Backend 的定位

OpenGL 是 Lumina v1 的参考与验证后端：

- 用于验证 Application → Renderer → RHI → Draw → Present 的完整流程。
- 用于开发和验证 Render Graph、Scene、Asset 与 Editor 框架。
- 保持功能正确、稳定、易于调试。
- 不追求模拟 Vulkan/DirectX 12 的全部显式 API 行为。
- 允许 CommandBuffer 即时执行，CommandQueue::Submit 在 OpenGL 下可以是轻量或 no-op。
- 不作为 Lumina 长期高性能主后端。

#### Vulkan / DirectX 12 的定位

Vulkan 或 DirectX 12 将在后续版本成为主要现代 Backend，用于验证并发展：

```text
Explicit Resource State
Multi-frame Synchronization
Command Recording
Queue Submission
Descriptor Management
Pipeline Cache
GPU Profiling
Modern Render Graph Execution
```

首次实现时应选择一个主 Backend 完整打通，再开发第二个，避免同时维护两个尚未稳定的实现。

### 5.11 Editor

Editor 是独立于 Runtime 的客户端和工具层：

```text
Hierarchy
Inspector
Viewport
Content Browser
Console
Material Editor
Profiler
Node Editor
```

规则：

- Editor 可以调用 Runtime。
- Runtime 禁止依赖 Editor。
- Editor 状态不能成为 Runtime 核心系统的隐式依赖。
- Editor Viewport 使用 Runtime Renderer 和 Render Graph，而不是维护另一套渲染架构。

### 5.12 Module 与 Plugin

Lumina 采用“模块化优先、插件化按需演进”的策略。

v1 主要目标：

```text
独立 CMake Target
清晰公共接口
单向依赖
可替换实现
无隐式全局耦合
```

未来只有确实需要独立部署、可选安装或动态发现的功能才发展为 Plugin，例如 Importer、脚本语言、特定工具或可选 Backend。

动态加载、热卸载和稳定 C++ 插件 ABI 不属于 v1 的目标。

## 6. Ownership 与生命周期

全局渲染生命周期必须满足：

```text
Create Window
→ Create Graphics Context
→ Create Device
→ Create SwapChain
→ Create Renderer Resources
→ Run Frames
→ Stop Updates
→ Detach Layers / Release Scene GPU Resources
→ Release Render Graph Resources
→ Release Command Resources
→ Device WaitIdle
→ Destroy SwapChain
→ Destroy Device / Context
→ Destroy Window
```

基本约定：

- `std::unique_ptr<T>`：唯一所有权。
- `std::shared_ptr<T>`：确有多方共享所有权。
- `T*`：可为空的借用引用。
- `T&`：不可为空的借用引用。
- Default FrameBuffer 由 SwapChain/窗口系统表示，不按普通离屏 FrameBuffer 的方式拥有和销毁。
- RenderPass 描述一次渲染过程，不负责 FrameBuffer 生命周期。

## 7. 数据驱动与风格化渲染

Stylized Rendering 在后期版本集中开发，但早期数据模型不得被固定为单一 PBR 工作流。

Material 应具有可扩展结构：

```text
Material
├─ Shader / Pipeline
├─ Parameter Block
├─ Texture Bindings
├─ Render State
├─ Pass / Technique
└─ Feature Keywords
```

PBR、Toon、Hair、Water、Ink 等应作为不同 Material Model 或 Rendering Technique，而不是把 `Material` 基类永久定义成 Metallic/Roughness 参数集合。

## 8. 当前非目标

在基础架构尚未稳定时，不提前追求：

```text
同时实现多个现代 Graphics Backend
生产级多线程渲染
完整动态插件与热卸载
自研全部容器和内存系统
GPU Driven / Mesh Shader / Bindless
Virtual Shadow Map
Nanite 类技术
完整 Shader Graph / Material Graph
高品质 Stylized Rendering 全家桶
```

这些能力可以进入长期规划，但不得阻塞当前版本的可运行交付。

## 9. 目录原则

当前项目顶层保持：

```text
Lumina/
├─ Engine/
│  ├─ include/Lumina/
│  ├─ src/
│  └─ Test/
├─ Editor/
├─ Sandbox/
├─ Assets/
├─ docs/
├─ Scripts/
└─ ThirdParty/
```

目录表达模块边界，但架构正确性最终由公共接口和依赖方向保证，而不是仅由文件位置保证。

## 10. 架构决策记录

长期影响架构的决定建议使用简洁 ADR 记录：

```text
docs/ADR/
├─ 0001-opengl-as-v1-reference-backend.md
├─ 0002-rhi-backend-independence.md
├─ 0003-render-graph-driven-rendering.md
└─ 0004-runtime-editor-separation.md
```

每份 ADR 包含：背景、决定、原因、后果和状态。`ARCHITECTURE.md` 保留稳定原则，具体决策过程进入 ADR。
