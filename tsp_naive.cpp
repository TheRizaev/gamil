#pragma once
#include "tsp_naive.h"
#include <algorithm>
#include <limits>

int solveNaiveHamiltonianPath(const Graph& g, std::vector<int>& bestPath) {
    int n = g.n;
    std::vector<int> perm(n);
    for (int i = 0; i < n; ++i) perm[i] = i;

    long long bestWeight = std::numeric_limits<long long>::max();
    std::vector<int> curPath = perm;

    // Перебираем все перестановки
    do {
        long long w = 0;
        for (int i = 0; i + 1 < n; ++i) {
            w += g.get(perm[i], perm[i + 1]);
        }
        if (w < bestWeight) {
            bestWeight = w;
            curPath = perm;
        }
    } while (std::next_permutation(perm.begin(), perm.end()));

    bestPath = curPath;
    return static_cast<int>(bestWeight);
}
