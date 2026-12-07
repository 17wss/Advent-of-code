# Advent of Code 2026 Day 4 (Perilous Pier) — $O(N \log N)$ FFT 解法詳解

## 1. 問題抽象與核心轉化

給定一個長度為 $N$ 的字串 $S$，每個字元為 6 種顏色之一（`r, o, y, g, b, v`）或萬用字元 `?`（可匹配任意顏色）。目標是找出**最小的合法週期 $p \in [1, N]$**，使得所有滿足 $i \equiv j \pmod p$ 的位置上，非 `?` 字元全部相同。

### 從「檢查週期」轉化為「檢查衝突距離」
週期 $p$ **不合法**，若且唯若存在一對下標 $(i, j)$ 滿足：
1. $S[i] \neq \text{'?'}$ 且 $S[j] \neq \text{'?'}$
2. $S[i] \neq S[j]$（顏色衝突）
3. 距離 $d = j - i$ 是 $p$ 的倍數

因此可以把整個演算法拆成兩步，每一步皆為 $O(N \log N)$：
1. **用 FFT 一次算出所有距離 $d \in [1, N-1]$ 是否存在衝突**（`has_conflict[d]`）—— $O(N \log N)$
2. **用調和級數枚舉候選週期 $p$ 及其倍數** —— $O(N \log N)$

---

## 2. 第一步：用 FFT 求出所有衝突距離

### 方法 A：多項式展開法（通用字元集）

把 `?` 映射為 $0$，各顏色映射為 $1 \sim 6$，定義距離 $d$ 的總衝突值為：
$$\text{Conflict}(d) = \sum_{i=0}^{N-1-d} a_i \cdot a_{i+d} \cdot (a_i - a_{i+d})^2$$
- 只要任一端為 `?`（$a_i = 0$ 或 $a_{i+d} = 0$）或兩端同色（$a_i = a_{i+d}$），該項為 $0$；
- 只有兩端皆非 `?` 且不同色時，該項嚴格大於 $0$。

展開後得到三項互相關，利用 FFT 可以在 **3 次正 FFT + 1 次逆 FFT** 內算完。這背後其實壓縮了 3 個訊號處理／演算法技巧，我們拆開一步一步看：

#### 2.1 先把三項改寫成三個陣列

原本展開的公式是：
$$\text{Conflict}(d) = \sum_i a_i^3 \cdot a_{i+d} - 2 \sum_i a_i^2 \cdot a_{i+d}^2 + \sum_i a_i \cdot a_{i+d}^3$$

先預處理出三個長度為 $N$ 的陣列：
- $A_1[i] = a_i$
- $A_2[i] = a_i^2$
- $A_3[i] = a_i^3$

那這三項就變成：
- $\sum_i A_3[i] \cdot A_1[i+d]$
- $-2 \sum_i A_2[i] \cdot A_2[i+d]$
- $\sum_i A_1[i] \cdot A_3[i+d]$

每一項都長得像 $\sum_i X[i] \cdot Y[i+d]$。

#### 2.2 什麼是「互相關」？為什麼等價於「反轉後的卷積」？

- **卷積（Convolution）** 是「下標相加等於定值」（多項式乘法就是卷積）：
  $$(X * Y)[k] = \sum_{i + j = k} X[i] \cdot Y[j]$$
- **互相關（Cross-correlation）** 則是「下標相減等於定值 $d$」：
  $$(X \star Y)[d] = \sum_{j - i = d} X[i] \cdot Y[j] = \sum_i X[i] \cdot Y[i+d]$$

FFT 天生是拿來算卷積（下標相加）的，但我們要算的是互相關（下標相減）。怎麼把「相減」變成「相加」？只要把 $X$ 反轉成 $X_{\text{rev}}[u] = X[N - 1 - u]$ 就好了：

令 $u = N - 1 - i$，原本的條件 $j - i = d$ 就會變成：
$$u + j = (N - 1 - i) + j = N - 1 + d$$

所以：
$$\sum_i X[i] \cdot Y[i+d] = \sum_{u + j = N - 1 + d} X_{\text{rev}}[u] \cdot Y[j] = (X_{\text{rev}} * Y)[N - 1 + d]$$

這就是「互相關等價於反轉一個陣列後的卷積」的意思——把 $X$ 倒過來跟 $Y$ 做多項式乘法，取第 $N - 1 + d$ 項係數，就得到距離 $d$ 的答案。

#### 2.3 為什麼只需要「3 次正 FFT + 1 次逆 FFT」？

如果把三組互相關分開算，每組都要 2 次正 FFT + 1 次逆 FFT，總共要 9 次 FFT。但利用兩個 FFT 的數學性質，可以省掉一大半：

- **性質 A：在頻域裡，「反轉陣列」只需取共軛複數，不用重算 FFT**

  對於實數陣列 $X, Y$，互相關定理保證：
  $$\text{FFT}(X \star Y) = \overline{\text{FFT}(X)} \odot \text{FFT}(Y)$$
  （其中 $\overline{z}$ 表示共軛複數，$\odot$ 表示逐元素相乘）。

  因此，我們只需要對 $A_1, A_2, A_3$（零填充到長度 $\ge 2N$）各做 1 次正 FFT，共 **3 次正 FFT**，得到：
  $$\widehat{A_1} = \text{FFT}(A_1), \quad \widehat{A_2} = \text{FFT}(A_2), \quad \widehat{A_3} = \text{FFT}(A_3)$$

- **性質 B：FFT 是線性的，可以先在頻域加起來，最後只做 1 次逆 FFT**

  因為 $\text{IFFT}(U + V + W) = \text{IFFT}(U) + \text{IFFT}(V) + \text{IFFT}(W)$，我們不用分別做 3 次逆 FFT 再相加，而是直接在頻域逐元素合成一個陣列（只需 $O(N)$ 時間）：
  $$\widehat{C} = \overline{\widehat{A_3}} \odot \widehat{A_1} - 2 \overline{\widehat{A_2}} \odot \widehat{A_2} + \overline{\widehat{A_1}} \odot \widehat{A_3}$$
  *(註：第一項與第三項其實互為共軛複數，實部相加就是 $2\operatorname{Re}(\overline{\widehat{A_3}} \odot \widehat{A_1}) - 2|\widehat{A_2}|^2$。)*

  最後只做 **1 次逆 FFT**：
  $$\text{Conflict} = \text{IFFT}(\widehat{C})$$
  回傳結果的第 $d$ 項就是 $\text{Conflict}(d)$！

#### 2.4 整體流程與時間複雜度
- 準備 $A_1, A_2, A_3$：$O(N)$
- 3 次正 FFT 算出 $\widehat{A_1}, \widehat{A_2}, \widehat{A_3}$：$3 \times O(N \log N)$
- 頻域內逐元素乘加減算出 $\widehat{C}$：$O(N)$
- 1 次逆 FFT 還原出所有 $d \in [1, N-1]$ 的 $\text{Conflict}(d)$：$O(N \log N)$

全部加起來，就能在 $O(N \log N)$ 時間內一次算出所有距離 $d$ 的衝突值。

---

### 方法 B：單位複根法（`fft.cpp` 採用的優化版，2 次正 FFT + 1 次逆 FFT）

由於本題只有 $K \le 6$ 種顏色，`fft.cpp` 採用數值精度更高、FFT 次數更少的單位複根編碼：
- 若 $S[i] = \text{'?'}$：$m_i = 0,\; z_i = 0$
- 若 $S[i]$ 為第 $k$ 種顏色（$k \in \{0, \dots, K-1\}$）：$m_i = 1,\; z_i = e^{2\pi i k / K}$

對於任意兩個位置 $(i, i+d)$：
- 有 `?` 或同色時：$m_i m_{i+d} - \operatorname{Re}(\overline{z_i} z_{i+d}) = 0$
- 不同色時：$m_i m_{i+d} - \operatorname{Re}(\overline{z_i} z_{i+d}) = 1 - \cos(\Delta \theta) \ge 1 - \cos(2\pi / K) > 0$（6 色時至少為 $0.5$）

在頻域直接合成並做 1 次逆 FFT：
$$\text{Conflict}(d) = \operatorname{Re}\!\left(\text{IFFT}\!\left(|\widehat{M}|^2 - |\widehat{Z}|^2\right)\right)[d]$$
總共只需 **2 次正 FFT + 1 次逆 FFT**，且只要判斷 `Conflict[d] > 0.5 * (1 - cos(2*pi/K))` 即可完全避開浮點誤差。

---

## 3. FFT 的步驟是什麼？

**FFT（快速傅立葉變換）** 的目標，是把一個長度為 $L$ 的陣列（可視為多項式 $P(x) = \sum_{j=0}^{L-1} a_j x^j$），快速算出它在 $L$ 個單位複根 $\omega_L^k = e^{-2\pi i k / L}$（$k = 0, 1, \dots, L-1$）上的函數值。

如果暴力代入每個點，需要 $O(L^2)$；FFT 利用分治法（**Cooley–Tukey 演算法**）把它降到 $O(L \log L)$。以下是標準步驟：

### 步驟 0：補零（Zero-padding）
把輸入陣列的尾端補上 $0$，讓總長度 $L$ 變成 $2$ 的冪（$L = 2^m$），這樣每一層才能剛好對半切分。
*(如果是做兩個長度為 $N$ 的陣列卷積／互相關，要補到 $L \ge 2N$，避免結果循環重疊。)*

### 步驟 1：遞迴終止條件
如果目前陣列長度 $L = 1$，直接回傳自己 $[a_0]$。

### 步驟 2：按奇偶下標拆成兩半（Divide）
把多項式拆成偶數項與奇數項兩個長度為 $L/2$ 的子陣列：
- 偶數項：$P_{\text{even}} = [a_0, a_2, a_4, \dots, a_{L-2}]$
- 奇數項：$P_{\text{odd}} = [a_1, a_3, a_5, \dots, a_{L-1}]$

在數學上，原本的多項式可以改寫成：
$$P(x) = P_{\text{even}}(x^2) + x \cdot P_{\text{odd}}(x^2)$$

### 步驟 3：對兩半遞迴做 FFT（Conquer）
分別對 $P_{\text{even}}$ 和 $P_{\text{odd}}$ 呼叫長度為 $L/2$ 的 FFT，得到結果 $Y_{\text{even}}$ 和 $Y_{\text{odd}}$。

*(關鍵原因：原本要代入 $L$ 個點 $\omega_L^0, \omega_L^1, \dots, \omega_L^{L-1}$，平方之後 $(\omega_L^k)^2 = \omega_{L/2}^k$ 只剩下 $L/2$ 個不同的點，所以子問題規模真的砍半了！)*

### 步驟 4：蝴蝶運算合併（Combine）
利用單位根的對稱性 $\omega_L^{k + L/2} = -\omega_L^k$，對每個 $k = 0, 1, \dots, L/2 - 1$，算出旋轉因子 $w = \omega_L^k = e^{-2\pi i k / L}$，一次就能同時得到前半段與後半段的答案：
$$Y[k] = Y_{\text{even}}[k] + w \cdot Y_{\text{odd}}[k]$$
$$Y[k + L/2] = Y_{\text{even}}[k] - w \cdot Y_{\text{odd}}[k]$$

這個一加一減的交叉計算，因為資料流畫起來像蝴蝶，所以叫做**蝴蝶運算（Butterfly operation）**。

### 逆 FFT（IFFT）的步驟
跟正 FFT 幾乎完全一樣，只需要改兩個地方：
1. 旋轉因子的指數負號改成正號：$w = e^{+2\pi i k / L}$。
2. 全部算完後，把陣列每個元素都除以 $L$。

### 為什麼複雜度是 $O(L \log L)$？
- 每次拆成 $2$ 個長度 $L/2$ 的子問題，合併時做 $L/2$ 次蝴蝶運算花 $O(L)$：
  $$T(L) = 2T(L/2) + O(L)$$
- 遞迴樹共有 $\log_2 L$ 層，每層總運算量都是 $O(L)$，因此總時間複雜度為 $O(L \log L)$。

*(補充：實際程式庫如 NumPy 或本目錄的 `fft.cpp`，為了省去遞迴開銷，會先做一次「**位元反轉置換（Bit-reversal permutation）**」把所有元素直接排到最底層的奇偶分組位置，再由下往上用迴圈做 $\log_2 L$ 層蝴蝶運算，數學原理完全相同。)*

---

## 4. 第二步：調和級數枚舉週期（$O(N \log N)$）

算出 `has_conflict[1..N-1]` 後，從小到大枚舉候選週期 $p = 1, 2, \dots, N$：
- 檢查 $p$ 的所有倍數 $d = p, 2p, 3p, \dots < N$；
- 第一個「所有倍數均無衝突」的 $p$ 即為最小合法週期。

最壞情況下的總檢查次數受**調和級數**限制：
$$\sum_{p=1}^{N} \left\lfloor \frac{N-1}{p} \right\rfloor \le N \sum_{p=1}^{N} \frac{1}{p} \approx N \ln N = O(N \log N)$$

---

## 5. `Part2.cpp` ($O(N^2)$) vs `fft.cpp` ($O(N \log N)$) 比較

| 實作檔案 | 最壞時間複雜度 | 本題 `input` 實測時間 | 適用情境 |
| :--- | :--- | :--- | :--- |
| `Part2.cpp` | $O(N^2)$ | ~2 ms | 一般／隨機測資（錯誤週期幾乎立刻衝突 `break`） |
| `fft.cpp` | $O(N \log N)$ | ~15 ms | 任意測資（包含大量 `?` 的最壞對抗測資仍穩定高效） |
