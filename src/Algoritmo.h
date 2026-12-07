#pragma once
#include <random>
#include <string>

#include "Construtivo.h"

struct ResultadoBusca {
    Solucao melhor;
    double alphaVencedor = -1;  // alpha que gerou a melhor solucao
    double media = 0;           // media dos valores de todas as iteracoes
    int iteracoes = 1;
};

// Interface comum dos tres algoritmos (guloso, randomizado e reativo).
class Algoritmo {
public:
    Algoritmo(const Grafo& g, Tema tema) : construtivo_(g, tema) {}
    virtual ~Algoritmo() {}
    virtual ResultadoBusca executar(std::mt19937& rng) const = 0;
    virtual std::string nome() const = 0;

protected:
    Construtivo construtivo_;
};
