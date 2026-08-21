# ***Lumina v1：Engine Foundation***

> **Lumina v1 = 一个可以运行、可以编辑、可以渲染场景的现代游戏引擎基础版。**

不是追求功能数量，而是追求**架构正确、扩展容易、代码优雅**。

# Lumina v1 Roadmap

> **目标：打造一个具备现代架构的游戏引擎基础版本。**

我建议把 **Lumina v1** 做成一个真正的商业项目开发计划，而不是简单的功能列表。

整个 v1 可以拆分成 **12 个 Milestone**，每个 Milestone 都有明确的交付目标（Deliverable）。每完成一个阶段，Lumina 都应该是**可编译、可运行、可验证**的，而不是一直堆代码到最后。

## Milestone 1：Engine Foundation（基础框架）

> **目标：建立整个引擎的基础设施。**

### Build System

* ⬜ CMake 工程搭建
* ⬜ Engine 静态库
* ⬜ Sandbox 可执行程序
* ⬜ ThirdParty 管理
* ⬜ 输出目录规范

### Core

* ⬜ Core 宏定义
* ⬜ 平台检测
* ⬜ 编译器检测
* ⬜ 配置文件

### Utilities

* ⬜ Log（spdlog）
* ⬜ Assert
* ⬜ UUID
* ⬜ Time
* ⬜ Timer
* ⬜ FileSystem
* ⬜ Path

### Runtime

* ⬜ Application
* ⬜ Window（GLFW）
* ⬜ Main Loop
* ⬜ Event 基础框架
* ⬜ Layer System

### 完成效果

```
Lumina Editor 启动

↓

创建窗口

↓

打印日志

↓

稳定运行
```

---

## Milestone 2：Platform & Input

> **目标：完成平台层。**

### Event 扩展

* ⬜ Window Event
* ⬜ Keyboard Event
* ⬜ Mouse Event
* ⬜ Resize Event
* ⬜ Focus Event

### Input

* ⬜ Keyboard
* ⬜ Mouse
* ⬜ Cursor

### Window 扩展

* ⬜ 全屏
* ⬜ 窗口模式
* ⬜ DPI
* ⬜ VSync

### 完成效果

```
按键

↓

Event

↓

Application

↓

Layer

↓

Sandbox
```

---

## Milestone 3：Renderer Hardware Interface（RHI）

> **目标：抽象图形 API。**

### Graphics Device

* ⬜ Device
* ⬜ Command Queue
* ⬜ Command Buffer

### Resources

* ⬜ Buffer
* ⬜ Texture
* ⬜ Sampler

### Pipeline

* ⬜ Shader
* ⬜ Pipeline State
* ⬜ Descriptor

### Render Target

* ⬜ SwapChain
* ⬜ FrameBuffer
* ⬜ RenderPass

### 完成效果

```
Renderer

↓

RHI

↓

OpenGL（v1）
```

> **说明：** 为了尽快完成 v1，建议先实现 **OpenGL** 作为后端，用 RHI 封装接口。v2 再加入 Vulkan 或 DX12，而不是一开始就支持多个图形 API。

---

## Milestone 4：Render Graph

> **目标：现代渲染流程。**

### Graph

* ⬜ Pass
* ⬜ Resource
* ⬜ Dependency

### Scheduling

* ⬜ 自动排序
* ⬜ Barrier 管理
* ⬜ 生命周期管理

### Pass

* ⬜ Clear Pass
* ⬜ Geometry Pass
* ⬜ Present Pass

### 完成效果

```
RenderGraph

↓

自动执行 Pass
```

---

## Milestone 5：ECS

> **目标：现代 Entity 系统。**

### Entity

* ⬜ Entity
* ⬜ EntityManager

### Component

* ⬜ Transform
* ⬜ Camera
* ⬜ Mesh
* ⬜ Light

### System

* ⬜ TransformSystem
* ⬜ RenderSystem

### Scene

* ⬜ Entity 创建
* ⬜ Entity 删除

### 完成效果

```
Scene

↓

Entity

↓

Component

↓

System
```

---

## Milestone 6：Asset System

> **目标：统一资源管理。**

### Asset

* ⬜ Asset 基类
* ⬜ UUID
* ⬜ Asset Handle

### Import

* ⬜ Texture
* ⬜ Mesh
* ⬜ Shader

### Manager

* ⬜ AssetManager
* ⬜ Cache
* ⬜ Registry

### Serialization

* ⬜ YAML
* ⬜ Meta 文件

### 完成效果

```
Assets/

↓

自动导入

↓

UUID
```

---

## Milestone 7：Scene System

> **目标：完整场景管理。**

### Scene

* ⬜ Scene
* ⬜ SceneManager

### Hierarchy

* ⬜ Parent
* ⬜ Child

### Serialization

* ⬜ 保存
* ⬜ 加载

### Camera

* ⬜ Scene Camera
* ⬜ Runtime Camera

### 完成效果

```
scene.lscene

↓

恢复整个场景
```

---

## Milestone 8：Renderer

> **目标：完成第一版渲染器。**

### Rendering

* ⬜ Mesh
* ⬜ Material
* ⬜ PBR

### Lighting

* ⬜ Directional Light
* ⬜ Point Light

### Shadow

* ⬜ Shadow Map

### Environment

* ⬜ Skybox
* ⬜ HDRI

### 完成效果

```
PBR

+

Shadow

+

Skybox
```

---

## Milestone 9：Editor

> **目标：拥有真正可用的编辑器。**

### UI

* ⬜ ImGui
* ⬜ DockSpace

### Panels

* ⬜ Hierarchy
* ⬜ Inspector
* ⬜ Content Browser
* ⬜ Console

### Viewport

* ⬜ Scene View
* ⬜ Runtime View

### 完成效果

```
Editor

↓

Hierarchy

↓

Inspector

↓

Viewport
```

---

## Milestone 10：Editor Tools

> **目标：提升编辑体验。**

### Gizmo

* ⬜ Move
* ⬜ Rotate
* ⬜ Scale

### Selection

* ⬜ Picking
* ⬜ Outline

### Camera

* ⬜ Editor Camera
* ⬜ Orbit
* ⬜ Fly Mode

### Shortcut

* ⬜ Ctrl+S
* ⬜ Ctrl+D
* ⬜ Delete

### 完成效果

```
像 Unity 一样操作物体
```

---

## Milestone 11：Project Pipeline

> **目标：完成项目管理能力。**

### Project

* ⬜ 新建项目
* ⬜ 打开项目

### Asset Database

* ⬜ 自动扫描
* ⬜ 自动刷新

### Scene

* ⬜ 自动保存
* ⬜ 默认场景

### Build

* ⬜ Sandbox
* ⬜ Release

### 完成效果

```
Project

↓

Assets

↓

Scene

↓

Editor
```

---

## Milestone 12：Lumina v1 Release

> **目标：发布第一个可用版本。**

### Demo Scene

* ⬜ Plane
* ⬜ Cube
* ⬜ Directional Light
* ⬜ Skybox

### Engine

* ⬜ 稳定运行
* ⬜ Bug 修复
* ⬜ 性能优化

### Documentation

* ⬜ API 文档
* ⬜ 架构文档
* ⬜ 开发规范

### Release

* ⬜ v1.0.0 Tag
* ⬜ 示例项目
* ⬜ 发布版本

### 完成效果

```
启动 Lumina

↓

打开项目

↓

编辑 Scene

↓

保存

↓

重新打开

↓

正常运行
```

---

# 最终开发顺序

```text
Milestone 1   Engine Foundation
        ↓
Milestone 2   Platform & Input
        ↓
Milestone 3   Renderer Hardware Interface (OpenGL Backend)
        ↓
Milestone 4   Render Graph
        ↓
Milestone 5   ECS
        ↓
Milestone 6   Asset System
        ↓
Milestone 7   Scene System
        ↓
Milestone 8   Renderer
        ↓
Milestone 9   Editor
        ↓
Milestone 10  Editor Tools
        ↓
Milestone 11  Project Pipeline
        ↓
Milestone 12  Lumina v1 Release
```

---

# 目录建议

```
Lumina
│
├── CMakeLists.txt
├── CMakePresets.json
├── vcpkg.json
│
├── Engine
│   |
│   ├── CMakeLists.txt
│   │
│   ├── include
│   │   │
│   │   └── Lumina
│   │       │
│   │       ├── Core
│   │       │   ├── Application
│   │       │   ├── Event
│   │       │   ├── Input （抽象层）
│   │       │   ├── Window（抽象层）
│   │       │   ├── Layer
│   │       │   ├── Base
│   │       │   ├── Log
│   │       │   ├── Memory
│   │       │   ├── Time
│   │       │   ├── FileSystem
│   │       │   ├── UUID
│   │       │   └── Version.h
│   │       │
│   │       ├── Platform
│   │       │   ├── Windows
│   │       │   |   └── GLFW
│   │       │   |       ├── GLFWWindow.h
│   │       │   |       └── GLFWInput.h
│   │       │   |
│   │       │   ├── Linux
│   │       │   └── macOS
│   │       │
│   │       ├── Math
│   │       │   ├── Vector.h
│   │       │   ├── Matrix.h
│   │       │   ├── Quaternion.h
│   │       │   └── Transform.h
│   │       │
│   │       ├── ECS
│   │       │   ├── Entity.h
│   │       │   ├── Component.h
│   │       │   ├── Registry.h
│   │       │   └── System.h
│   │       │
│   │       ├── Scene
│   │       │   ├── Scene.h
│   │       │   ├── SceneManager.h
│   │       │   └── Serializer.h
│   │       │
│   │       ├── Asset
│   │       │   ├── Asset.h
│   │       │   ├── AssetManager.h
│   │       │   ├── Texture.h
│   │       │   ├── Mesh.h
│   │       │   └── Shader.h
│   │       │
│   │       ├── Renderer
│   │       │   ├── Renderer.h
│   │       │   ├── RenderCommand.h
│   │       │   │
│   │       │   ├── RenderGraph
│   │       │   ├── Buffer
│   │       │   ├── Texture
│   │       │   └── Shader
│   │       │
│   │       ├── ImGui
│   │       │   └── ImGuiLayer.h
│   │       │
│   │       └── Project
│   │           ├── Project.h
│   │           └── ProjectSerializer.h
│   │
│   │
│   └── src
│       │
│       ├── Core
│       ├── Platform
│       ├── Math
│       ├── ECS
│       ├── Scene
│       ├── Asset
│       ├── Renderer
│       ├── ImGui
│       └── Project
│
│
├── Editor
│   │
│   ├── CMakeLists.txt
│   |
│   └── LuminaEditor
│       ├── include
│       └── src
│
│
├── Sandbox
│   |
│   ├── CMakeLists.txt
│   |
│   ├── src
│   └── Assets
│
│
├── Assets
│   ├── Models
│   ├── Textures
│   ├── Shaders
│   └── Scenes
│
│
├── Scripts
│
│
└── ThirdParty
    ├── std
    ├── Tarcy
    └── imgui
```

# 对这个路线图的两点建议

相比之前的版本，我建议做两处调整，更符合独立开发和现代引擎演进的实际情况：

1. **RHI 先只实现一个后端。** 如果目标是尽快完成 v1，推荐先用 **OpenGL**（学习成本低、调试方便），通过 RHI 抽象接口，为 v2 增加 Vulkan 或 DX12 预留扩展点。这样既能保持架构现代，又不会把大量时间耗在多后端适配上。

2. **Project Pipeline 单独作为一个里程碑。** 新建项目、资源数据库、自动扫描、构建发布等能力，与编辑器 UI 本身是两个层面的工作。拆开后，每个阶段的目标会更清晰，也更容易测试和验收。

按照这个计划推进，**每个 Milestone 都会产出一个可以运行、可以验证的版本**，而不是等到最后才把所有模块拼在一起。这也是很多成熟游戏引擎团队采用的开发节奏。
