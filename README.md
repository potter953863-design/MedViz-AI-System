# 医学影像可视化智能工具（Qt / C++ 原型）

简要说明如何在一台新的 Windows 电脑上配置环境并运行本项目（包含 C++ 前端与 Python AI 后端）。

---

## 1. 功能概览（当前版本）

- **专业医疗 Dark 主题 UI**  
  - 使用 Qt Fusion 风格，自定义暗色调 `QPalette + QSS`，菜单栏 / 工具栏扁平化，适合长时间阅片。  
  - 主窗口标题：**“Intelligent Medical Image Visualization System / 智能医学影像可视化系统”**。

- **登录界面（LoginDialog）**  
  - 启动后首先弹出半透明深色登录窗，带阴影和动画效果。  
  - 默认账号密码：**admin / 123456**，错误会有红色提示与轻微“抖动”动画。

- **DICOM 播放与可视化**  
  - 通过菜单 `File -> Open DICOM Folder...` 打开 DICOM 序列目录（如 `assets\series-00000`）。  
  - 使用 `DicomPlayer` 顺序播放帧，居中显示在暗色背景的影像区域，可随窗口大小自适应缩放。

- **窗宽 / 窗位（亮度 / 对比度）交互调节**  
  - 在主窗口中**按住鼠标左键拖动**：  
    - 左右拖动：调整对比度（Contrast，模拟窗宽）。  
    - 上下拖动：调整亮度（Brightness，模拟窗位）。  
  - 内部使用查找表（LUT）对像素进行实时线性变换，并立即刷新影像。

- **AI 推理与分割可视化（本地 Flask + Paddle 后端）**  
  - `server/app.py` 提供 HTTP 接口：  
    - `POST /inference`：接收 Base64 图像，返回检测框 + 分割 Mask（Base64 PNG）。  
    - `POST /train`：模拟启动一个后台训练任务（打印简单训练日志）。  
  - C++ 端 `InferenceClient` 发送当前帧到后端：  
    - 当返回 `type = "segmentation"` 且包含 `overlay` 时，会在图像上叠加红色病灶 Mask。  
    - 同时根据检测结果绘制病灶框 + 引线 + 标签（中英短标签+置信度）。
  - 后端内部优先尝试加载 Paddle 模型，若缺少模型文件会自动退回到**混合算法**：  
    - 使用 OpenCV 阈值 + 轮廓分析生成**伪结节检测框**和 Mask，可在任何灰度影像上看到效果。

- **语言切换（mock i18n）**  
  - 菜单栏中有 `Language / 语言` 菜单，可在 **English / 简体中文** 之间即时切换。  
  - 切换后会立即更新：窗口标题、菜单标题、工具栏动作文本、状态栏提示等（当前为硬编码，后续可接 Qt Linguist `.qm` 文件）。

- **模块划分**  
  - `app/`：`MainWindow`、`LoginDialog` 和程序入口等 UI 层。  
  - `core/`：`CoreController`，负责协调 DICOM 播放与 AI 推理。  
  - `io/`：`DicomReader` / `DicomPlayer`，负责读取及逐帧播放。  
  - `net/`：`RemoteApi`（QtNetwork HTTP 客户端，负责与 Python 服务交互）。  
  - `ai/`：`InferenceClient`（封装推理请求与结果解析）。

---

## 2. 环境要求

- **操作系统**：Windows 10/11，64 位  
- **C++ 部分**  
  - **编译器**：Visual Studio 2022（安装“使用 C++ 的桌面开发”工作负载）  
  - **CMake**：≥ 3.20（已添加到 PATH）  
  - **Qt**：建议安装 Qt 6（组件：`Qt 6.xx MSVC 2019/2022 64-bit`，至少包含 `Qt6Core/Gui/Widgets/Network`）  
    - 推荐从 Qt 官方安装器安装，不使用 Anaconda Qt，以减少配置难度。  
  - **可选**：DCMTK（如未安装，本项目会自动退化为使用占位 / 简化 DICOM 读取逻辑）

- **Python AI 服务部分**  
  - 推荐安装 **Anaconda / Miniconda**。  
  - 新建环境（名称建议与脚本一致：`medviz`），并安装依赖：

    ```powershell
    conda create -n medviz python=3.10
    conda activate medviz
    pip install flask paddlepaddle opencv-python numpy
    ```

  - 确保能在项目根目录下运行：

    ```powershell
    python server/app.py
    ```

---

## 3. Qt 安装与 CMake 配置

1. 从 Qt 官网下载安装器，安装 Qt 6（例如 6.6 或 6.7）及 MSVC 64 位组件。  
2. 记住 Qt 安装路径，例如：  
   - `C:\Qt\6.7.0\msvc2019_64`  
3. 在 **VS 开发命令行** 或 PowerShell 中配置 `CMAKE_PREFIX_PATH`（指向包含 `lib\cmake\Qt6` 的目录），例如：

```powershell
$env:CMAKE_PREFIX_PATH = "C:/Qt/6.7.0/msvc2019_64"
```

> 只要保证 `CMAKE_PREFIX_PATH` 指向正确的 Qt 目录即可，版本号可以根据你的实际安装调节。

---

## 4. C++ 工程构建（手动方式）

下面以 **“x64 Native Tools Command Prompt for VS 2022”** 或 **“Developer PowerShell for VS 2022”** 为例。

1. 打开命令行，进入项目目录：

```powershell
cd "C:\Users\你的用户名\Desktop\Intelligent tools for medical image visualization"
```

2. 首次配置 CMake（这里 DCMTK 为可选，默认关闭）：

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="$env:CMAKE_PREFIX_PATH" -DENABLE_DCMTK=OFF
```

3. 编译 Release：

```powershell
cmake --build build --config Release
```

如果没有报错，`build\app\Release\medviz.exe` 即为可执行文件。

> 工程的 `app/CMakeLists.txt` 已配置 `LoginDialog` / `MainWindow` / `core` / `io` / `ai` / `net` 等模块的链接关系，不需要手动修改。

---

## 5. 一键启动脚本：`run_medviz.bat`（推荐）

在项目根目录下提供了 `run_medviz.bat`，用于**一键启动 Python AI 后端 + C++ GUI 前端**：

1. 双击运行 `run_medviz.bat`（或在命令行中执行）：

   - **步骤 1：启动 AI Server**  
     - 脚本中会打开一个新命令行窗口，执行：

       ```bat
       conda activate medviz && python server/app.py
       ```

     - 请确保你已经创建了名为 `medviz` 的 Conda 环境，并安装好 `flask/paddlepaddle/opencv-python/numpy`。

   - **步骤 2：等待后端就绪**  
     - 脚本会 `timeout /t 3`，给 Flask 一点初始化时间。

   - **步骤 3：启动 C++ 前端**  
     - 临时将 vcpkg 的 `bin` 路径加入 `PATH`（用于找到依赖 DLL）：

       ```bat
       set PATH=C:\vcpkg\installed\x64-windows\bin;%PATH%
       ```

     - 然后启动 `build\app\Release\medviz.exe`。

2. 如果脚本提示找不到 `medviz.exe`，请先按照上面的**构建步骤**完成编译。

> 运行过程中会保留一个 “MedViz AI Server” 窗口（Flask 日志）以及 C++ 主界面窗口，便于你同时观察前后端行为。

---

## 6. 程序使用说明

1. **登录**  
   - 启动后首先显示深色登录窗口。  
   - 账号：`admin`，密码：`123456`，输入正确后进入主界面；错误会在下方显示红色提示“账号或密码错误”并有轻微抖动动画。

2. **打开 DICOM 序列**  
   - 进入主界面后，使用菜单 **`File -> Open DICOM Folder...`**。  
   - 选择项目内自带的测试数据，例如：`assets\series-00000` 这样的子目录。  
   - 选择后，影像会居中显示在暗色背景中，并可通过工具栏或菜单进行播放控制。

3. **播放控制**  
   - `Playback -> Play` / 工具栏按钮：开始按序播放当前序列。  
   - `Playback -> Pause` / 工具栏按钮：暂停播放。  
   - 底部状态栏会显示当前操作状态，并随语言切换变为中/英。

4. **AI 推理与训练**  
   - 菜单 `AI -> Run Inference`：  
     - 将当前帧编码为 Base64，通过 `RemoteApi` 发送到 `http://127.0.0.1:5000/inference`。  
     - 收到检测结果后，会在图像上绘制红色病灶 Mask（分割结果）以及带引线的简短文字标签（例如 Nodule / ROI + 置信度百分比）。  
   - 菜单 `AI -> Start Training`：  
     - 调用 `POST /train`，在 Python 控制台可看到简单的训练日志输出。

5. **调窗（亮度 / 对比度）交互**  
   - 在主窗口任意位置**按住鼠标左键并拖动**：  
     - 左右：改变对比度（类似 CT 窗宽）。  
     - 上下：改变亮度（类似 CT 窗位）。  
   - 该操作不依赖真实 DICOM 窗宽窗位元数据，对所有加载图像通用。

6. **语言切换（Language / 语言 菜单）**  
   - 顶部菜单栏中有 `Language` 菜单：  
     - `English`：界面文本切换为英文。  
     - `简体中文`：界面文本切换为中文。  
   - 目前使用内部枚举和硬编码字符串立即刷新，**无需重启程序**；将来可以无缝替换为 Qt Linguist `.ts/.qm` 方案。

---

## 7. 将来扩展方向（可选）

- 启用 DCMTK 或 GDCM，替换为更完整的 DICOM 读取、窗宽/窗位与多模态支持。  
- 在 `RemoteApi` 中接入真实的飞桨（PaddlePaddle）分布式训练 / 部署服务，处理真实 JSON 返回结构。  
- 在 `InferenceClient` 中支持更多任务类型（分类、检测、分割、跟踪等），以及更丰富的可视化样式。  
- 增加用户管理、权限控制、日志记录、配置持久化等工程化功能。  
- 对 DICOM 读取与 AI 推理进行多线程 / 异步优化，提升大数据集下的交互流畅度。
