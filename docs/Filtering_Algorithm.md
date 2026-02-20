# 互補濾波算法講解 (Complementary Filter)

本文件詳細介紹了本單軸電子雲台專案中所使用的核心濾波算法：**互補濾波 (Complementary Filter)**。

## 1. 為什麼需要濾波？

在雲台控制中，我們通常使用 **慣性測量單元 (IMU)**，它包含：
*   **加速度計 (Accelerometer)**：可以測量靜態下的重力方向，從而計算出姿態角。
    *   **優點**：長期不漂移。
    *   **缺點**：動態響應差，極易受到車體震動或運動加速度的干擾（噪聲大）。
*   **陀螺儀 (Gyroscope)**：可以測量角速度。
    *   **優點**：動態響應極佳，不受震動干擾。
    *   **缺點**：積分計算角度時會產生累積誤差（漂移，Drift），長期來看角度不準確。

**互補濾波** 的核心思想就是結合這兩者的優點：取加速度計的「長期穩定性」和陀螺儀的「短期準確性」。

---

## 2. 算法原理

互補濾波器的數學公式非常簡潔高效：

$$Angle_{new} = \alpha \times (Angle_{old} + \text{GyroRate} \times dt) + (1 - \alpha) \times \text{AccelAngle}$$

### 參數說明：
*   **$\alpha$ (Alpha)**：濾波係數，通常取值在 0.95 ~ 0.99 之間。
*   **$(Angle_{old} + \text{GyroRate} \times dt)$**：這是由陀螺儀積分得到的預測角度，屬於**高通部分**（取其短期變化）。
*   **$\text{AccelAngle}$**：這是由加速度計直接計算出的角度，屬於**低通部分**（取其長期趨勢）。

### 直觀理解：
*   當 $\alpha = 0.98$ 時，意味著我們 trust 陀螺儀提供的變化趨勢占 98%，而只取加速度計計算值來修正那 2% 的漂移。
*   這就像是一個人蒙著眼走路（陀螺儀，反應快但會走歪），每隔一段時間睜眼看一下地標（加速度計，準確但不能一直盯著看）。

---

## 3. 代碼實現 (`Filters.hpp`)

在我們的項目中，該算法實現如下：

```cpp
class ComplementaryFilter {
public:
  ComplementaryFilter(double alpha = 0.98) : alpha(alpha), angle(0) {}

  double update(double accelAngle, double gyroRate, double dt) {
    // 互補濾波核心公式
    angle = alpha * (angle + gyroRate * dt) + (1.0 - alpha) * accelAngle;
    return angle;
  }

private:
  double alpha;
  double angle;
};
```

---

## 4. 如何調優 $\alpha$ 值？

*   **如果雲台反應遲鈍**：可能是過度信賴加速度計（$\alpha$ 太小）。增加 $\alpha$ 值。
*   **如果雲台隨震動劇烈抖動**：可能是加速度計噪聲進入過多。進一步加大 $\alpha$ 值（例如從 0.95 改到 0.98）。
*   **如果雲台靜止時緩慢走位**：可能是陀螺儀漂移補償不足。減小 $\alpha$ 值，引入更多加速度計修正。

---

## 5. 與卡爾曼濾波 (Kalman Filter) 的對比

| 特性 | 互補濾波 | 卡爾曼濾波 |
| :--- | :--- | :--- |
| **計算複雜度** | 極低 (適合 8-bit MCU) | 高 (涉及矩陣運算) |
| **調試難度** | 簡單 (只需調一個 $\alpha$) | 困難 (需調 Q, R 矩陣) |
| **精度** | 良好 | 極高 |
| **延遲** | 極低 | 較低 |

對於單軸雲台這類即時性要求高且算法相對簡單的應用，**互補濾波** 通常是性價比最高的選擇。
