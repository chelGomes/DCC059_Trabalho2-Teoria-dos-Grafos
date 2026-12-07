#pragma once
#include "Algoritmo.h"

// Algoritmo guloso (deterministico): uma unica construcao com alpha = 0.
class Guloso : public Algoritmo {
public:
    Guloso(const Grafo& g, Tema tema) : Algoritmo(g, tema) {}
    ResultadoBusca executar(std::mt19937& rng) const override;
    std::string nome() const override { return "guloso"; }
};
