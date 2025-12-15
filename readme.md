# ParallelExperiment（Qt 并行计算验证项目）

本项目用于验证/对比不同 CPU 并行策略的性能差异，核心任务选择 **Mandelbrot（曼德勃罗集）分形图像生成**，可直观看到并行带来的时间缩短以及线程数对加速比的影响。

## 依赖

- Qt 5 或 Qt 6（Widgets）
- QtCharts（用于柱状图/折线图）
- CMake ≥ 3.16，C++17
- OpenMP（可选：如果编译器支持则启用；否则 OpenMP 引擎会退化为串行执行）

## 在 QtCreator 运行

1. 用 QtCreator 打开本目录（CMake 工程）。
2. 选择合适 Kit（MSVC 或 MinGW）。
3. Configure → Build → Run。

## 功能说明（UI）

- **Engine**
  - `Serial`：单线程基准。
  - `OpenMP`：OpenMP 并行（对比 schedule(static) / schedule(dynamic)）。
  - `QThreadPool (Tiles)`：基于 `QThreadPool` 的分块并行（Tile）。
- **Threads**
  - OpenMP：`num_threads(N)`。
  - QThreadPool：线程池 `maxThreadCount = N`。
- **Resolution / Max Iterations**
  - 分辨率越高、迭代次数越大，计算耗时越长，更容易观察加速效果。
- **OpenMP schedule**
  - `static`：静态分配（可能负载不均衡）。
  - `dynamic`：动态分配（通常更利于负载均衡）。
- **Tile size / Progressive tiles**
  - `Tile size` 越小任务越细，调度开销更大但负载更均衡。
  - `Progressive tiles` 会在渲染时实时回传 tile（更适合演示），会增加额外开销；做性能对比建议使用 `Auto Benchmark`。
- **Start Render**
  - 按当前参数渲染一次，并显示耗时。
  - 如果先跑过同参数下的 `Serial`（或跑过 `Auto Benchmark`），会计算并显示 `Speedup / Efficiency`。
- **Auto Benchmark**
  - 自动跑 `Serial` 基准 + `OpenMP` + `QThreadPool`，线程数为 `1,2,4,...,maxThreads`（maxThreads 使用当前 Threads 设置）。
  - 输出：
    - 柱状图：`Serial/OpenMP/QThreadPool` 在固定线程数（Threads）下的耗时对比
    - 折线图：线程数 vs 加速比（Speedup），用于验证阿姆达尔定律趋势
- **Cancel**
  - 尝试取消当前渲染/基准测试（通过原子标记让计算尽快退出）。

## 交互（右侧画布）

- 鼠标滚轮：缩放（以鼠标指针为缩放中心）
- 左键拖拽：平移（松开后触发重新渲染）

右上角会显示当前 `Center` 与 `Units/px`（复平面单位/像素）。

