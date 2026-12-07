#include "Guloso.h"

ResultadoBusca Guloso::executar(std::mt19937& rng) const {
    ResultadoBusca r;
    r.melhor = construtivo_.construir(0.0, rng, true);  // rng nao e consumido (det = true)
    r.alphaVencedor = 0.0;
    r.media = r.melhor.valor;
    return r;
}
