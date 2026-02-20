# 單軸電子雲台 | Single-Axis Electronic Gimbal

[繁體中文](#繁體中文) | [English](#english)

---

## 繁體中文

這是一個使用 C++ 開發的單軸電子雲台控制系統。該專案採用模組化設計，包含感測器讀取、濾波算法、PID 控制以及電機驅動的模擬。

### 核心功能
- **PID 控制**：精確的比例-積分-微分控制算法，用於維持目標角度。
- **互補濾波 (Complementary Filter)**：結合加速度計與陀螺儀數據，提供穩定且反應迅速的角度估算。
- **模擬環境**：內建 Mock IMU 與 Motor 類別，可在無需實體硬體的情況下進行邏輯驗證。
- **模組化設計**：各組件（濾波器、PID、控制器）解耦，易於移植至 STM32 或 Arduino 等嵌入式平台。

### 專案結構
- `main.cpp`: 進入點與模擬運行邏輯。
- `include/`: 定義核心類別的標頭檔。
  - `Gimbal.hpp`: 控制器邏輯。
  - `PID.hpp`: PID 演算。
  - `Filters.hpp`: 互補濾波實現。
  - `IMU.hpp` & `Motor.hpp`: 硬體抽象層接口。

### 相關文檔
- [互補濾波算法講解](./docs/Filtering_Algorithm.md) - 詳細說明專案中使用的濾波邏輯。

### 如何編譯
使用 Clang 或 GCC 編譯：
```bash
g++ -std=c++11 main.cpp -o gimbal_sim
./gimbal_sim
```

---

## English

A C++ based control system for a Single-Axis Electronic Gimbal. This project features a modular architecture including sensor data processing, filtering algorithms, PID control, and motor simulation.

### Key Features
- **PID Control**: Precise Proportional-Integral-Derivative algorithm for maintaining target orientation.
- **Complementary Filter**: Combines accelerometer and gyroscope data for stable and responsive angle estimation.
- **Simulation Environment**: Includes Mock IMU and Motor classes for logic verification without physical hardware.
- **Modular Design**: Decoupled components (Filters, PID, Controller) for easy porting to embedded platforms like STM32 or Arduino.

### Project Structure
- `main.cpp`: Entry point and simulation loop logic.
- `include/`: Header files for core classes.
  - `Gimbal.hpp`: High-level controller logic.
  - `PID.hpp`: PID algorithm implementation.
  - `Filters.hpp`: Complementary Filter implementation.
  - `IMU.hpp` & `Motor.hpp`: Hardware Abstraction Layer (HAL) interfaces.

### Documentation
- [Complementary Filter Explanation](./docs/Filtering_Algorithm.md) - Deep dive into the filtering logic used in this project.

### How to Build
Compile using Clang or GCC:
```bash
g++ -std=c++11 main.cpp -o gimbal_sim
./gimbal_sim
```
