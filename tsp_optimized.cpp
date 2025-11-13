#include "tsp_optimized.h"
#include <vector>
#include <limits>
#include <algorithm>

int solveOptimizedHamiltonianPath(const Graph& g, std::vector<int>& bestPath) {
    int n = g.n;
    if (n == 0) {
        bestPath.clear();
        return 0;
    }

    const int INF = std::numeric_limits<int>::max() / 4;
    int FULL = (1 << n);

    // dp[mask][v] — минимальная стоимость пути, проходящего через вершины из mask и заканчивающегося в v
    // Храним в одном векторе (mask * n + v) для лучшей локальности
    std::vector<int> dp(FULL * n, INF);
    std::vector<int> parent(FULL * n, -1);

    auto idx = [n](int mask, int v) {
        return mask * n + v;
        };

    // Инициализация: путь длины 1
    for (int v = 0; v < n; ++v) {
        dp[idx(1 << v, v)] = 0;
    }

    for (int mask = 1; mask < FULL; ++mask) {
        for (int v = 0; v < n; ++v) {
            int dpVal = dp[idx(mask, v)];
            if (!(mask & (1 << v)) || dpVal == INF) continue;

            // Пытаемся расширить путь, добавив вершину u
            for (int u = 0; u < n; ++u) {
                if (mask & (1 << u)) continue;
                int nmask = mask | (1 << u);
                int cand = dpVal + g.get(v, u);
                int& cur = dp[idx(nmask, u)];
                if (cand < cur) {
                    cur = cand;
                    parent[idx(nmask, u)] = v;
                }
            }
        }
    }

    // Ищем лучший конец пути среди всех вершин
    int bestWeight = INF;
    int last = -1;
    int fullMask = FULL - 1;

    for (int v = 0; v < n; ++v) {
        int val = dp[idx(fullMask, v)];
        if (val < bestWeight) {
            bestWeight = val;
            last = v;
        }
    }

    // Восстановление пути
    bestPath.assign(n, -1);
    int curMask = fullMask;
    int pos = n - 1;
    int cur = last;

    while (cur != -1 && pos >= 0) {
        bestPath[pos] = cur;
        int prev = parent[idx(curMask, cur)];
        curMask ^= (1 << cur);
        cur = prev;
        --pos;
    }

    return bestWeight;
}
