#pragma once
#pragma once
#include "graph.h"
#include <vector>

// ДП по подмножествам (Held–Karp) для гамильтонова пути
// Сложность: O(n^2 * 2^n)
int solveOptimizedHamiltonianPath(const Graph& g, std::vector<int>& bestPath);
