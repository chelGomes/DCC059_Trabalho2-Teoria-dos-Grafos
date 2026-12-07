#include "no.h"

#include <algorithm>

void No::adicionarVizinho(int v) { vizinhos_.push_back(v); }

void No::organizar() {
    std::sort(vizinhos_.begin(), vizinhos_.end());
    vizinhos_.erase(std::unique(vizinhos_.begin(), vizinhos_.end()), vizinhos_.end());
}

bool No::temVizinho(int v) const {
    return std::binary_search(vizinhos_.begin(), vizinhos_.end(), v);
}
