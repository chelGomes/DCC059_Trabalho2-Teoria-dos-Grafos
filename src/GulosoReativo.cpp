#include "GulosoReativo.h"

#include <algorithm>

ResultadoBusca GulosoReativo::executar(std::mt19937& rng) const {
    const int k = (int)alphas_.size();
    const bool maximiza = construtivo_.tema() == Tema::A;
    std::vector<double> prob(k, 1.0 / k), soma(k, 0.0);
    std::vector<int> cnt(k, 0);
    ResultadoBusca r;
    r.iteracoes = iteracoes_;
    double total = 0;

    for (int it = 0; it < iteracoes_; ++it) {
        std::discrete_distribution<int> dist(prob.begin(), prob.end());
        int i = dist(rng);
        Solucao s = construtivo_.construir(alphas_[i], rng, false);
        soma[i] += s.valor; cnt[i]++; total += s.valor;
        if (r.melhor.valor < 0 || construtivo_.melhorQue(s.valor, r.melhor.valor)) {
            r.melhor = s;
            r.alphaVencedor = alphas_[i];
        }

        if ((it + 1) % bloco_ == 0) {  // atualiza as probabilidades ao fim de cada bloco
            const double best = r.melhor.valor;
            std::vector<double> q(k, 0.0);
            double sq = 0;
            for (int j = 0; j < k; ++j) {
                if (cnt[j] > 0) {
                    double media = soma[j] / cnt[j];
                    q[j] = maximiza ? (media + 1) / (best + 1) : (best + 1) / (media + 1);
                }
                sq += q[j];
            }
            for (int j = 0; j < k; ++j) {
                prob[j] = sq > 0 ? q[j] / sq : 1.0 / k;
                prob[j] = std::max(prob[j], 0.02);  // piso: nenhum alpha some de vez
            }
        }
    }
    r.media = total / iteracoes_;
    return r;
}
