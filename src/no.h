#pragma once
#include <vector>

// No (vertice) do grafo: guarda o id e a lista de vizinhos (ordenada, sem repeticoes).
class No {
public:
    explicit No(int id) : id_(id) {}

    int id() const { return id_; }
    int grau() const { return (int)vizinhos_.size(); }
    const std::vector<int>& vizinhos() const { return vizinhos_; }

    void adicionarVizinho(int v);   // insere sem checar repeticao (chame organizar() depois)
    void organizar();               // ordena e remove vizinhos repetidos
    bool temVizinho(int v) const;   // busca binaria (requer organizar())

private:
    int id_;
    std::vector<int> vizinhos_;
};
