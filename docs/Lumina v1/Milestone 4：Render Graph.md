# Milestone 4：Render Graph

> **阶段状态：计划中**
>
> **目标：** 在现有 OpenGL Reference Backend 与单 Graphics Queue 的基础上，建立一个 Backend-independent、可编译、可验证的逐帧渲染流程组织层。

> [!important]
> 本文是 Lumina v1-M4 的实际开发任务表。任务开始时使用 `⬜`；Roadmap 原有任务完成并验证后使用 `✅`；本 Milestone 新增任务完成并验证后使用 `☑️`。

## 一、当前实现基线

M4 基于已经完成的 M3 RHI 继续开发，不重新实现 Renderer 或 OpenGL Backend：

```text
Application
    ↓
Renderer::BeginFrame
    ↓
RenderCommand / 单 RHICommandBuffer
    ↓
RHICommandQueue::Submit
    ↓
RHISwapChain::Present
```

当前约束：

- OpenGL 是 v1 唯一的 Reference Backend。
- 当前只有单 Graphics Queue、单 CommandBuffer、串行执行。
- `RenderCommand` 负责当前帧 CommandBuffer 的 Begin、End 和 Submit。
- 当前 OpenGL SwapChain BackBuffer 以默认 `RHIFrameBuffer*` 暴露，不是可采样的 `RHITexture*`。
- SwapChain BackBuffer 由 SwapChain 拥有，Render Graph 只能将它作为 External Render Target 借用。
- `RHISwapChain::Present()` 保持在命令提交之后，不作为普通绘制命令执行。
- M4 只组织一帧渲染流程，不提前实现 Scene、ECS、Material 或完整 Renderer Frontend。
- Sandbox 的验证 Layer 可以临时持有示例 Render Graph；后续由 Rendering Pipeline 接管 Graph 的声明。

## 二、目标架构

```text
Rendering Pipeline / Sandbox Validation Layer
                ↓ 声明 Pass、Resource、Read/Write Usage
          Render Graph Build
                ↓
          Render Graph Compile
    ├─ Validation
    ├─ Dependency Construction
    ├─ Pass Culling
    ├─ Topological Scheduling
    ├─ Resource Lifetime Analysis
    └─ Barrier Plan
                ↓
          Render Graph Execute
                ↓
      RHICommandBuffer / RHI Resources
                ↓
          OpenGL Backend
                ↓
      Submit → SwapChain Present
```

Render Graph 只负责“如何组织和执行一帧”，不负责决定场景中“画什么”。

## 三、任务表

### 1. RHI 最小前置扩展

Render Graph 生成 Backend-independent 的资源使用意图和 Barrier Plan，具体图形 API 映射仍由 Backend 完成。

- ☑️ 定义 Backend-independent 的 Resource Usage / State
  - Undefined
  - ColorAttachmentWrite
  - DepthAttachmentWrite
  - ShaderRead
  - Present
- ⏳ StorageRead / StorageWrite（出现真实 Storage Pass 后加入）
- ⏳ TransferRead / TransferWrite（出现真实 Copy / Blit Pass 后加入）
- ☑️ 定义资源 Barrier 描述
  - RHI Resource 引用（M4 验证 Texture 路径）
  - Before Usage
  - After Usage
- ☑️ 为 `RHICommandBuffer` 增加批量 Resource Barrier 命令
- ☑️ 补齐 RHI Texture 创建描述中的 Usage 信息
- ⏳ Buffer 创建 Usage 与 Barrier 扩展（出现真实 Graph Buffer Producer / Consumer 后加入）
- ☑️ 用明确的 Attachment Load / Store 语义替代仅靠 Clear 布尔值表达 RenderPass 行为
- ☑️ 在 OpenGL Backend 中实现 Usage / Barrier 映射
  - 不需要同步时允许明确 no-op
  - M4 当前 Attachment Write → Shader Read 路径按 OpenGL 规范映射并保留调试记录
  - 不在 Render Graph 中出现任何 OpenGL 类型或函数
- ☑️ 保证现有 Triangle 渲染链路在 RHI 扩展后仍然可以运行

### 2. Graph Core

- ⬜ `RenderGraph`
  - 持有当前 Graph 的声明数据和编译结果
  - 明确 `Build / Compile / Execute / Reset` 生命周期
- ⬜ `RenderGraphBuilder`
  - 只用于 Pass Setup 阶段
  - 声明资源创建、导入、读取、写入和输出
  - 声明 Color / Depth Attachment 及 Load / Store 行为
  - 声明 External Render Target
- ⬜ `RenderGraphContext` / `RenderGraphRegistry`
  - Execute 阶段根据逻辑 Handle 查询 RHI Texture 或 External Render Target
  - 不向 Pass 暴露 Backend-specific 对象
- ⬜ Pass Node
  - Pass Name
  - Setup Callback
  - Execute Callback
  - Read / Write Usage
  - Side Effect 标记
- ⬜ Typed Resource Handle
  - Texture Handle
  - External Render Target Handle
  - Invalid Handle
  - Index / Generation
  - 逻辑资源版本
- ⏳ Buffer Handle（出现真实 Graph Buffer Producer / Consumer 后加入）
- ⬜ 将 Graph 声明阶段与 GPU 执行阶段分离
- ⬜ Compile 完成后冻结拓扑，Execute 阶段禁止修改 Graph

### 3. Resource Declaration 与 Ownership

- ⬜ Transient Texture 声明
  - Graph 持有逻辑资源描述
  - `RenderGraphRegistry` 持有对应 RHI 资源的所有权
- ⬜ Attachment View / FrameBuffer 解析
  - 根据 Pass 的 Color / Depth Attachment 声明构造目标 FrameBuffer
  - Compiled Graph 持有内部 FrameBuffer 和 RHIRenderPass
  - 相同 Attachment 组合允许在 Graph 生命周期内复用 FrameBuffer
- ⬜ Imported Texture 声明
  - Graph 只持有非 owning 引用
  - Imported Resource 必须声明初始 Usage
- ⬜ External Render Target 声明
  - 用于借用当前 `RHISwapChain::GetBackBuffer()` 返回的默认 FrameBuffer
  - Graph 不创建、不 Resize、不销毁该 FrameBuffer
  - 不强行把 OpenGL 默认 FrameBuffer 抽象成 `RHITexture`
- ⬜ External Output / Present Resource 标记
- ⬜ 明确三类资源生命周期
  - Transient：Graph 创建并拥有
  - Imported / External Target：外部拥有，Graph 借用
  - Persistent / History：Renderer 拥有，每帧导入；M4 不自动管理跨帧历史
- ⬜ Pass 不缓存或拥有通过 Handle 解析得到的 RHI Resource
- ⬜ Pass Execute Callback 中捕获的数据在 Graph Execute 完成前保持有效
- ⬜ Graph 持有的 GPU 资源必须在 Device / Context 销毁前释放
- ⬜ Resize 后使尺寸相关 Graph 资源失效并安全重建

> [!note]
> v1-M4 计算资源的 First Use / Last Use，但物理 Transient Resource 可以由 Compiled Graph 持有到 `Reset` 或重建；本阶段不做显存别名和复杂跨帧资源池。

### 4. Dependency Construction

- ⬜ 根据 Pass 的 Read / Write 声明自动建立资源依赖
- ⬜ 支持并验证基础 hazard
  - RAW：Write → Read
  - WAR：Read → Write
  - WAW：Write → Write
- ⬜ 资源写入生成新的逻辑版本，后续读取指向明确版本
- ⬜ 无依赖 Pass 保持稳定、可重复的顺序
- ⬜ 显式依赖只用于无法通过资源表达的 Side Effect
- ⬜ 检测非法 Graph
  - 读取未导入且没有 Producer 的资源
  - 使用 Invalid / Stale Handle
  - 不兼容的 Resource Usage
  - 不合法的多写入关系
  - Pass 依赖环

### 5. Compilation 与 Scheduling

- ⬜ `RenderGraph::Compile()`
- ⬜ Graph Validation
- ⬜ Dependency Graph 构建
- ⬜ 基础 Pass Culling
  - 从 Present / External Output / Side Effect 反向标记活跃 Pass
  - 移除不会影响最终输出的 Pass
- ⬜ 稳定拓扑排序
- ⬜ Cycle Detection 与清晰错误日志
- ⬜ 计算每个逻辑资源的 First Use / Last Use
- ⬜ 根据相邻 Usage 生成 Barrier Plan
- ⬜ 同一资源连续相同 Usage 不生成冗余 Barrier
- ⬜ 生成不可变的 Compiled Pass List
- ⬜ Compile 失败时禁止执行不完整 Graph

### 6. Execution

- ⬜ `RenderGraph::Execute(RHICommandBuffer&)`
  - CommandBuffer 为非 owning 引用
  - 只在当前 `BeginFrame / EndFrame` 录制区间内有效
- ⬜ 为 Graph Execute 提供当前正在录制的 RHICommandBuffer
- ⬜ 按 Compiled Pass List 串行执行
- ⬜ 在目标 Pass 前批量提交对应 Resource Barrier
- ⬜ Execute Callback 通过 `RenderGraphContext` 解析资源
- ⬜ Graph 只通过 RHI 发出 GPU 命令
- ⬜ Graph Execute 不负责 CommandBuffer Submit
- ⬜ Graph Execute 不直接调用 `RHISwapChain::Present()`
- ⬜ 保持现有帧生命周期

```text
Renderer::BeginFrame
    ↓
RenderGraph::Execute(CurrentCommandBuffer)
    ↓
Renderer::EndFrame
    ├─ CommandBuffer::End
    ├─ CommandQueue::Submit
    └─ SwapChain::Present
```

### 7. v1 Reference Pipeline

使用独立 Sandbox 验证流程，不在 Render Graph Core 中硬编码 `ClearPass`、`GeometryPass` 等具体类。

- ⬜ SceneColor Transient Texture
- ⬜ SwapChain BackBuffer 作为 External Render Target 导入
- ⬜ Clear Pass
  - Write SceneColor as ColorAttachmentWrite
- ⬜ Geometry Pass
  - Load / Write SceneColor as ColorAttachmentWrite
  - 继续使用当前 Triangle 的 Pipeline、VertexArray 和 Shader
- ⬜ Present Composite Pass
  - Read SceneColor as ShaderRead
  - Write External BackBuffer Target as ColorAttachmentWrite
  - 只负责输出到 BackBuffer，不调用 SwapChain Present
- ⬜ BackBuffer Final Usage 标记为 Present
- ⬜ Resize / Minimize 后重建 SceneColor 和相关 FrameBuffer
- ⬜ 在关闭窗口前释放 Graph 持有的 Transient RHI Resources

Reference Pipeline：

```text
Clear Pass
    Write SceneColor
        ↓
Geometry Pass
    Write SceneColor
        ↓
Present Composite Pass
    Read SceneColor
    Write BackBuffer
        ↓
Submit
        ↓
SwapChain Present
```

### 8. Debug 与可诊断性

- ⬜ 所有 Pass 和 Resource 支持稳定的调试名称
- ⬜ 输出 Compiled Pass Order
- ⬜ 输出每个 Pass 的 Read / Write Usage
- ⬜ 输出被 Culling 的 Pass 及原因
- ⬜ 输出 Resource First Use / Last Use
- ⬜ 输出生成的 Barrier Plan
- ⬜ Graph 校验错误包含 Pass Name、Resource Name 和失败原因
- ⬜ 提供文本 Graph Dump；图形化编辑器不属于 M4

### 9. Tests 与验证

Graph Compiler 测试应尽量不依赖窗口和真实 OpenGL Context。

- ⬜ 建立 Render Graph 基础测试目标
- ⬜ Handle 有效性和 Generation 测试
- ⬜ RAW / WAR / WAW Dependency 测试
- ⬜ 稳定拓扑排序测试
- ⬜ Cycle Detection 测试
- ⬜ Invalid Read / Missing Producer 测试
- ⬜ Pass Culling 测试
- ⬜ Side Effect Pass 保留测试
- ⬜ First Use / Last Use 测试
- ⬜ Barrier Plan 测试
- ⬜ Imported Texture / External Render Target 不被 Graph 销毁测试
- ⬜ Compile 失败后禁止 Execute 测试
- ⬜ OpenGL Sandbox 集成验证
- ⬜ Window Resize 验证
- ⬜ Window Minimize / Restore 验证
- ⬜ 正常关闭时无 OpenGL Resource Leak / Context-after-destroy 错误

### 10. Documentation

- ⬜ 记录 Render Graph 的模块职责和依赖边界
- ⬜ 记录 Graph Build / Compile / Execute 生命周期
- ⬜ 记录 Transient / Imported / Persistent Resource ownership
- ⬜ 记录 Pass Setup / Execute Callback 的捕获和生命周期规则
- ⬜ 记录 Resource Usage 与 OpenGL Barrier 映射
- ⬜ 记录 M4 已知限制
- ⬜ 完成后更新本 Milestone 的实际实现项和验证结果

## 四、推荐开发顺序

```text
1. Resource Usage 与 RHI Barrier 契约
        ↓
2. Handle、Pass、Resource、Builder 数据模型
        ↓
3. Validation 与 Dependency Construction
        ↓
4. Culling、Topological Sort、Lifetime、Barrier Plan
        ↓
5. Resource Registry 与 Execute
        ↓
6. Clear → Geometry → Present Reference Pipeline
        ↓
7. Tests、Resize、Shutdown 与 Debug Dump
        ↓
8. 文档同步和最终验收
```

每完成一步都必须保持项目可编译；从 Graph Compiler 开始优先使用不依赖 GPU 的测试验证算法，再接入 OpenGL。

## 五、明确非目标

以下功能不属于 Lumina v1-M4：

```text
Async Compute
多 Queue 调度
并行 Command Recording
Subresource / Mip / Array Layer 级状态追踪
Transient Resource Memory Aliasing
生产级跨帧资源池
自动跨帧同步
Vulkan / DirectX 12 Barrier 实现
Pass Merge / RenderPass Fusion
GPU Profiling
Graph 可视化编辑器
Scene / ECS Renderer
Material / Lighting / Shadow / PBR
完整 Buffer / Storage / Transfer 资源依赖追踪
```

这些能力可以在现代 Backend 或完整 Renderer 提供真实需求后再扩展，M4 不为尚未出现的需求提前设计复杂抽象。

## 六、完成效果

```text
声明 Pass、Resource 和 Usage
        ↓
Render Graph 自动校验、裁剪和排序
        ↓
计算资源生命周期与 Barrier Plan
        ↓
通过 RHICommandBuffer 自动执行 Pass
        ↓
Submit
        ↓
SwapChain Present
        ↓
稳定显示 Triangle
```

## 七、Milestone 验收标准

M4 只有同时满足以下条件才可以标记完成：

- ⬜ Debug 配置可以完整编译。
- ⬜ Sandbox 可以通过 Render Graph 稳定显示 Triangle。
- ⬜ Clear、Geometry、Present Composite 的执行顺序由资源依赖得到。
- ⬜ 加入无最终消费者的测试 Pass 后，该 Pass 会被正确 Culling。
- ⬜ 非法 Handle、Missing Producer 和 Cycle 会在 Compile 阶段报告，不进入 Execute。
- ⬜ Compiled Graph 可以输出 Pass Order、Resource Lifetime 和 Barrier Plan。
- ⬜ Render Graph 与 Renderer 不直接包含或调用 OpenGL API。
- ⬜ SwapChain BackBuffer 不被 Graph 销毁，实际 Present 仍发生在 Submit 之后。
- ⬜ Resize、Minimize、Restore 后继续正确渲染。
- ⬜ Layer / Graph GPU 资源在 RendererContext 和 Window 之前释放。
- ⬜ CPU Graph Tests 和 OpenGL 集成验证均通过。
- ⬜ 已知限制、ownership、lifetime 和模块边界已记录。
