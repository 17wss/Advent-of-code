# Advent of Code 2026 Solutions

| Day | Part 1 | Part 2 |
|-----|--------|--------|
| [Day 1](#day-1) | ★☆☆☆☆ | ★☆☆☆☆ |
| [Day 2](#day-2) | ★☆☆☆☆ | ★★☆☆☆ |
| [Day 3](#day-3) | ★☆☆☆☆ | ★★☆☆☆ |
| [Day 4](#day-4) | ★★☆☆☆ | ★★☆☆☆ |
| [Day 5](#day-5) | ★☆☆☆☆ | ★★☆☆☆ |
| [Day 6](#day-6) | ★★☆☆☆ | ★★★☆☆ |
| [Day 7](#day-7) | ★★☆☆☆ | ★★★★★ |
| [Day 8](#day-8) | ★★☆☆☆ | ★★★★☆ |
| [Day 9](#day-9) | ★★★☆☆ | ★★★★☆ |

# Day 1

## Part 1 ★☆☆☆☆
...

## Part 2 ★☆☆☆☆
...
---

# Day 2

## Part 1 ★☆☆☆☆


## Part 2 ★★☆☆☆

- greedy
---

# Day 3

## Part 1 ★☆☆☆☆


## Part 2 ★★☆☆☆
- 正方形旋轉很抽象，把所有旋轉的正方形都算在左上列舉的那個點就簡單很多
---

# Day 4

## Part 1 ★★☆☆☆
$O(n^2)$ 解法：
- 由小到大枚舉可能的週期長度 `l`（從 `1` 到 `n`）。
- 檢查（`i = r, r + l, r + 2l, ...`）是不是都符合規則，第一個滿足條件的 `l` 即為最短週期。

## Part 2 ★★☆☆☆
基本上同一個 $O(n^2)$ 解法即可跑過；也可以透過 FFT 加速至 $O(n \log n)$（`Day4/fft_explanation.md`）。

---

# Day 5

## Part 1 ★☆☆☆☆
Backtracking

## Part 2 ★★☆☆☆
所有合法狀態只有 `0 ~ 9999`
- 從 `0` 出發做 DFS，搭配 `visited` 陣列記錄已拜訪過的狀態。

---

# Day 6

## Part 1 ★★☆☆☆
假設正方形邊長為 $n$，共有 4 個角落點（`degree = 2`）與 $4(n - 2)$ 個邊界點（`degree = 3`）：
- 將所有 `degree = 3` 的點往 `degree = 4`的點做bfs，同時記錄經過的點
- 最後剩下的唯一一點即為正方形中心點，時間複雜度 $O(n^2)$。

## Part 2 ★★★☆☆
1. 隨便找一個 `degree = 2` 的角落點當作局部原點 `(0, 0)`，再找一個相鄰角落（距離為 `side = n - 1`）當作 `(0, side)`。
2. 透過 BFS 求出任意點 $u$ 到這兩個角落的最短距離（即曼哈頓距離）$d_0 = r + c$、$d_1 = r + (\text{side} - c)$，即可還原其局部座標：
   $$r = \frac{d_0 + d_1 - \text{side}}{2}, \quad c = \frac{d_0 - d_1 + \text{side}}{2}$$
   藉此求出燈泡 `1`、`2`、`3` 的局部座標 $p_1, p_2, p_3$。

- **方法一（枚舉方向）**：
  如果對不上目標座標，就枚舉正方形的 8 種旋轉／翻轉方式（等同嘗試不同角落當 `(0, 0)` 與不同相鄰角落當 `(0, side)`）搭配平移量，找出唯一同時讓 `1`、`2`、`3` 對齊目標座標的變換。

- **方法二（變換矩陣）**：
  以 $p_1$ 為基準，利用差向量 $(p_2 - p_1,\; p_3 - p_1)$ 與目標差向量 $(q_2 - q_1,\; q_3 - q_1)$ 直接解出 $2 \times 2$ 變換矩陣 $M$，再將 $p_{2026} - p_1$ 乘上 $M$ 並加上 $q_1$，即可直接得到 `2026` 的最終座標。

---

# Day 7

## Part 1 ★★☆☆☆
遞迴

## Part 2 ★★★★★

- `A is at x0,y0` $\Rightarrow 1 \cdot A = (x_0, y_0)$
- `A is dx,dy from B` $\Rightarrow 1 \cdot A - 1 \cdot B = (dx, dy)$
- `A is between B and C` $\Rightarrow 2 \cdot A - 1 \cdot B - 1 \cdot C = (0, 0)$

可以用 python z3-solver 求解或是轉成 rref 求解

---

# Day 8

## Part 1 ★★☆☆☆
直接模擬

## Part 2 ★★★★☆
把擴展後的字串看成 `seed + 1 + 2 + ... + n` 一段一段的區間，對目標區間 `[l, r]` 反向遞迴查回 `seed`：

- `r <= seed_sz`：直接回傳 `seed` 對應子字串
- `l <= seed_sz < r`：切開成 `solve(l, seed_sz) + solve(seed_sz + 1, r)`
- 其餘情況：找出 `l` 落在第 `n` 區（$S_{n-1} = \text{seed\_sz} + \frac{n(n-1)}{2},\; S_n = \text{seed\_sz} + \frac{n(n+1)}{2}$）
  - 如果 `r > S_n`（跨區）：切開遞迴再合併 `solve(l, S_n) + solve(S_n + 1, r)`
  - 如果 `r <= S_n`（同區）：對應回複製來源區間 `[c - r, c - l]`（$c = S_{n-1} + 2n$），遞迴算完再 `reverse`

![Interval-Splitting Recursive Solution](Day8/interval_recursion.gif)

---

# Day 9

## Part 1 ★★★☆☆
- 從所有 `.` 開始做 BFS，根據上下左右鄰居判斷當下這格的水管（每格剛好連 2 個方向）
- 如果當下上下左右不夠判斷，先維持 `.` 原樣
- 每當一格 `.` 被決定後，把周圍還是 `.` 的鄰居推回 queue，因為鄰居改變後它們可能就能被判斷了

## Part 2 ★★★★☆
- 先用 Part 1 的 BFS 把能確定的 `.` 填完，剩下的用 DFS 回溯找單一完整迴圈（Hamiltonian cycle / path）
- 過程中要小心圖上提前形成小的 cycle，用可還原的 disjoint set 維護連通塊大小，一偵測到提前成環就剪枝，確保最後只有一條完整路徑

