#pragma once
#pragma once
#include "graph.h"
#include <vector>

// ѕолный перебор всех гамильтоновых путей
// ¬озвращает минимальный вес, а в path Ч сам путь (последовательность вершин 0..n-1)
int solveNaiveHamiltonianPath(const Graph& g, std::vector<int>& bestPath);
