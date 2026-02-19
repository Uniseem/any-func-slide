# ANY_F_SLIDE - Function Slope Simulation

[中文](#中文)

## Overview
ANY_F_SLIDE is a Qt-based desktop application that simulates the motion of a ball sliding down an arbitrary mathematical function curve. The application features a built-in mathematical expression parser, real-time physics simulation, and animated visualization.

## Features
- **Mathematical Expression Parser**: Supports a wide range of mathematical functions and operations
- **Physics Simulation**: Models ball motion with gravity, velocity, and time calculations
- **Interactive Visualization**: Real-time animation with QCustomPlot graphics
- **Error Handling**: Detects invalid expressions and physical constraints
- **Documentation Viewer**: Built-in image viewer for function documentation

## Supported Functions
The TRAN class parser supports the following mathematical functions:
- **Basic operations**: `+`, `-`, `*`, `/`, `^` (exponentiation)
- **Trigonometric**: `sin(x)`, `cos(x)`, `tan(x)`
- **Inverse trigonometric**: `asin(x)`, `acos(x)`, `atan(x)`
- **Hyperbolic**: `sinh(x)`, `cosh(x)`, `tanh(x)`
- **Exponential/Logarithmic**: `exp(x)`, `log(x)` (natural), `log10(x)`
- **Other**: `sqrt(x)`, `abs(x)`

**Note**: Multiplication must be explicitly written with `*` (e.g., `3*sin(x)` not `3sin(x)`).

## Installation

### Prerequisites
- Qt 6.8.2 or higher
- MinGW 64-bit compiler (Windows)
- qmake build system

### Build Instructions
1. Open the project file `ANY_F_SLIDE.pro` in Qt Creator
2. Configure with MinGW 64-bit kit
3. Build the project (Debug or Release)
4. Run the executable `ANY_F_SLIDE.exe`

### Running Pre-built Version
The `any_func_slide发行版/` directory contains a standalone Windows executable with all required Qt dependencies.

## Usage
1. Launch the application
2. Enter a mathematical function in the input field (e.g., `x^2`, `sin(x)+cos(x)`)
3. Specify the x-range (`left` to `right`) and number of segments (`n`)
4. Click "开始仿真" to run the simulation
5. Watch the ball slide down the function curve with real-time animation
6. View total time and final velocity in the results panel

## Physics Model
The simulation uses the following physics principles:
- **Conservation of energy**: `v = sqrt(2*g*Δy + v₀²)`
- **Time calculation**: Integrates along the curve segments
- **Motion constraints**: Stops if velocity becomes imaginary (energy conservation violated)

## Project Structure
```
ANY_F_SLIDE源码/
├── main.cpp              # Application entry point
├── mainwindow.cpp/h/ui   # Main window implementation
├── qcustomplot.cpp/h     # Custom plotting library
├── usage_explain.cpp/h/ui # Documentation viewer
├── images.qrc           # Resource file for images
├── document.tex         # LaTeX documentation
└── README.md           # This file
```

## License
This project is available for educational and personal use.

## Contributing
Feel free to fork the repository and submit pull requests for improvements.

---

<a id="中文"></a>
# ANY_F_SLIDE - 任意函数下滑仿真

## 概述
ANY_F_SLIDE 是一个基于 Qt 的桌面应用程序，用于模拟小球沿任意数学函数曲线下滑的运动。该应用程序包含内置的数学表达式解析器、实时物理仿真和动画可视化。

## 功能特点
- **数学表达式解析器**：支持广泛的数学函数和运算
- **物理仿真**：基于重力、速度和时间的球体运动模型
- **交互式可视化**：使用 QCustomPlot 的实时动画
- **错误处理**：检测无效表达式和物理约束
- **文档查看器**：内置函数文档图片查看器

## 支持的函数
TRAN 类解析器支持以下数学函数：
- **基本运算**：`+`, `-`, `*`, `/`, `^`（指数运算）
- **三角函数**：`sin(x)`, `cos(x)`, `tan(x)`
- **反三角函数**：`asin(x)`, `acos(x)`, `atan(x)`
- **双曲函数**：`sinh(x)`, `cosh(x)`, `tanh(x)`
- **指数/对数函数**：`exp(x)`, `log(x)`（自然对数）, `log10(x)`
- **其他函数**：`sqrt(x)`, `abs(x)`

**注意**：乘法必须明确使用 `*` 表示（例如：`3*sin(x)` 不能写成 `3sin(x)`）。

## 安装

### 环境要求
- Qt 6.8.2 或更高版本
- MinGW 64位编译器（Windows）
- qmake 构建系统

### 编译步骤
1. 在 Qt Creator 中打开项目文件 `ANY_F_SLIDE.pro`
2. 使用 MinGW 64位套件配置项目
3. 构建项目（Debug 或 Release 版本）
4. 运行可执行文件 `ANY_F_SLIDE.exe`

### 运行预编译版本
`any_func_slide发行版/` 目录包含独立的 Windows 可执行文件及其所需的 Qt 依赖库。

## 使用方法
1. 启动应用程序
2. 在输入框中输入数学函数（例如：`x^2`, `sin(x)+cos(x)`）
3. 指定 x 范围（`left` 到 `right`）和分段数量（`n`）
4. 点击"开始仿真"运行仿真
5. 观看小球沿函数曲线下滑的实时动画
6. 在结果面板中查看总时间和最终速度

## 物理模型
仿真使用以下物理原理：
- **能量守恒**：`v = sqrt(2*g*Δy + v₀²)`
- **时间计算**：沿曲线段积分
- **运动约束**：如果速度变为虚数（违反能量守恒）则停止

## 项目结构
```
ANY_F_SLIDE源码/
├── main.cpp              # 应用程序入口点
├── mainwindow.cpp/h/ui   # 主窗口实现
├── qcustomplot.cpp/h     # 自定义绘图库
├── usage_explain.cpp/h/ui # 文档查看器
├── images.qrc           # 图片资源文件
├── document.tex         # LaTeX 文档
└── README.md           # 本文件
```

## 许可证
本项目可用于教育和个人用途。

## 贡献
欢迎 fork 本仓库并提交改进的 pull request。