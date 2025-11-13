#include "graph.h"
#include <stdexcept>

Graph Graph::readFromStream(std::istream& in) {
    int n;
    if (!(in >> n)) {
        throw std::runtime_error("Failed to read number of vertices");
    }
    Graph g(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int w;
            if (!(in >> w)) {
                throw std::runtime_error("Failed to read weight");
            }
            g.set(i, j, w);
        }
    }
    return g;
}
