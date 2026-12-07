#pragma once
#include <vector>

#include "aresta.h"

// Tema A: arvore geradora com maximo de folhas (maximizacao)
// Tema B: arvore geradora com minimo de vertices de ramificacao (minimizacao)
enum class Tema { A, B };

struct Solucao {
    std::vector<Aresta> arestas;
    int valor = -1;  // valor da funcao objetivo (-1 = ainda nao calculado)
};
