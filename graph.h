#pragma once
#pragma once
#include <vector>
#include <string>
#include <istream>

struct Graph {
    int n = 0;
    // Оптимизированное хранение: матрица в одном векторе размером n*n
    std::vector<int> w;

    Graph() = default;
    explicit Graph(int n_) : n(n_), w(n_* n_, 0) {}

    int get(int i, int j) const {
        return w[i * n + j];
    }

    void set(int i, int j, int val) {
        w[i * n + j] = val;
    }

    static Graph readFromStream(std::istream& in);
};
