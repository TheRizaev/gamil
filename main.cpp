#include "graph.h"
#include "tsp_optimized.h"
#include "test.h"

#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage:\n"
            << "  " << argv[0] << " <input_file> <output_file> [--test]\n";
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = argv[2];

    // Если указан флаг --test, сначала прогоняем тесты
    if (argc >= 4 && std::string(argv[3]) == "--test") {
        runTests(inputFile);
    }

    std::ifstream in(inputFile);
    if (!in) {
        std::cerr << "Cannot open input file: " << inputFile << "\n";
        return 1;
    }

    Graph g = Graph::readFromStream(in);

    std::vector<int> bestPath;
    int bestWeight = solveOptimizedHamiltonianPath(g, bestPath);

    std::ofstream out(outputFile);
    if (!out) {
        std::cerr << "Cannot open output file: " << outputFile << "\n";
        return 1;
    }

    out << bestWeight << "\n";
    for (int i = 0; i < (int)bestPath.size(); ++i) {
        if (i) out << ' ';
        out << (bestPath[i] + 1);
    }
    out << "\n";

    return 0;
}
