#pragma once
#include "test.h"
#include "graph.h"
#include "tsp_naive.h"
#include "tsp_optimized.h"

#include <fstream>
#include <iostream>
#include <chrono>

void runTests(const std::string& inputFile) {
    std::ifstream in(inputFile);
    if (!in) {
        std::cerr << "Cannot open input file: " << inputFile << "\n";
        return;
    }

    Graph g = Graph::readFromStream(in);

    std::vector<int> pathNaive, pathOpt;
    int wNaive = 0, wOpt = 0;

    using Clock = std::chrono::high_resolution_clock;

    // Наивный вариант
    auto start1 = Clock::now();
    wNaive = solveNaiveHamiltonianPath(g, pathNaive);
    auto end1 = Clock::now();
    auto dur1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1).count();

    // Оптимизированный
    auto start2 = Clock::now();
    wOpt = solveOptimizedHamiltonianPath(g, pathOpt);
    auto end2 = Clock::now();
    auto dur2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2).count();

    std::cout << "===== TEST RESULTS =====\n";
    std::cout << "Vertices: " << g.n << "\n";

    std::cout << "[Naive]       weight = " << wNaive
        << ", time = " << dur1 << " ms\n";

    std::cout << "[Optimized]   weight = " << wOpt
        << ", time = " << dur2 << " ms\n";

    if (wNaive == wOpt) {
        std::cout << "OK: weights are equal\n";
    }
    else {
        std::cout << "WARNING: weights differ!\n";
    }

    std::cout << "Naive path (1-based): ";
    for (int v : pathNaive) std::cout << (v + 1) << ' ';
    std::cout << "\n";

    std::cout << "Optimized path (1-based): ";
    for (int v : pathOpt) std::cout << (v + 1) << ' ';
    std::cout << "\n";
}
