#pragma once
#include <string>
#include <vector>

#include "aresta.h"
#include "no.h"

// Grafo nao direcionado e nao ponderado, formado por objetos No e Aresta.
class Grafo {
public:
    // Formatos aceitos: ver Grafo.cpp (benchmark "V:/E:" ou "n m" seguido de pares "u v").
    bool lerArquivo(const std::string& caminho, std::string& erro);

    int n() const { return (int)nos_.size(); }
    int m() const { return (int)arestas_.size(); }
    int grau(int v) const { return nos_[v].grau(); }
    const std::vector<int>& vizinhos(int v) const { return nos_[v].vizinhos(); }
    bool temAresta(int u, int v) const { return nos_[u].temVizinho(v); }

    const No& no(int v) const { return nos_[v]; }
    const std::vector<No>& nos() const { return nos_; }
    const std::vector<Aresta>& arestas() const { return arestas_; }  // cada aresta uma vez (u < v)

private:
    std::vector<No> nos_;
    std::vector<Aresta> arestas_;
};
