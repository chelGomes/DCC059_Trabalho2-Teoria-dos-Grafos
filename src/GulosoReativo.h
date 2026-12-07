#pragma once
#include <vector>

#include "Algoritmo.h"

// GRASP reativo: o alpha e sorteado de um conjunto; as probabilidades sao atualizadas
// ao fim de cada bloco de iteracoes, favorecendo os alphas com melhor qualidade media.
class GulosoReativo : public Algoritmo {
public:
    GulosoReativo(const Grafo& g, Tema tema, const std::vector<double>& alphas, int iteracoes,
                  int bloco)
        : Algoritmo(g, tema), alphas_(alphas), iteracoes_(iteracoes), bloco_(bloco) {}
    ResultadoBusca executar(std::mt19937& rng) const override;
    std::string nome() const override { return "reativo"; }

private:
    std::vector<double> alphas_;
    int iteracoes_;
    int bloco_;
};
