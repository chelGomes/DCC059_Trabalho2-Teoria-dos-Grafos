#include "GulosoRandomizado.h"

ResultadoBusca GulosoRandomizado::executar(std::mt19937& rng) const {
    ResultadoBusca r;
    r.iteracoes = iteracoes_;
    r.alphaVencedor = alpha_;
    double total = 0;
    for (int it = 0; it < iteracoes_; ++it) {
        Solucao s = construtivo_.construir(alpha_, rng, false);
        total += s.valor;
        if (r.melhor.valor < 0 || construtivo_.melhorQue(s.valor, r.melhor.valor)) r.melhor = s;
    }
    r.media = total / iteracoes_;
    return r;
}
