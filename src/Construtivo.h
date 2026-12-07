#pragma once
#include <random>
#include <vector>

#include "Grafo.h"
#include "Tipos.h"

// Algoritmo construtivo guloso com lista restrita de candidatos (LCR),
// compartilhado por todas as heuristicas. Implementa o tema A ou o B.
class Construtivo {
public:
    Construtivo(const Grafo& g, Tema tema) : g_(g), tema_(tema) {}

    // alpha = 0 -> puramente guloso. det = true -> desempate pelo primeiro candidato.
    Solucao construir(double alpha, std::mt19937& rng, bool det) const;

    int avaliar(const std::vector<Aresta>& arestas) const;  // funcao objetivo
    bool melhorQue(int a, int b) const;                     // a e melhor que b?
    Tema tema() const { return tema_; }

private:
    Solucao construirA(double alpha, std::mt19937& rng, bool det) const;  // max folhas
    Solucao construirB(double alpha, std::mt19937& rng, bool det) const;  // min ramificacoes
    static int escolherRCL(const std::vector<double>& custo, double alpha, std::mt19937& rng,
                           bool det);

    const Grafo& g_;
    Tema tema_;
};
