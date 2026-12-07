#pragma once
#include "Algoritmo.h"

// GRASP: repete o construtivo randomizado (alpha fixo) e guarda a melhor solucao.
class GulosoRandomizado : public Algoritmo {
public:
    GulosoRandomizado(const Grafo& g, Tema tema, double alpha, int iteracoes)
        : Algoritmo(g, tema), alpha_(alpha), iteracoes_(iteracoes) {}
    ResultadoBusca executar(std::mt19937& rng) const override;
    std::string nome() const override { return "grasp"; }

private:
    double alpha_;
    int iteracoes_;
};
