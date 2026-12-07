#pragma once
#include <string>
#include <vector>

#include "Grafo.h"
#include "Tipos.h"

struct ResultadoVerificacao {
    bool ok;
    std::string mensagem;
    int valorRecalculado;
};

// Verificador independente dos algoritmos: confere se as arestas formam uma
// arvore geradora do grafo e recalcula a funcao objetivo do zero.
class Verificador {
public:
    Verificador(const Grafo& g, Tema tema) : g_(g), tema_(tema) {}

    ResultadoVerificacao verificar(const std::vector<Aresta>& arestas, int valorReportado) const;

private:
    static int raiz(std::vector<int>& pai, int x);  // Union-Find
    const Grafo& g_;
    Tema tema_;
};
