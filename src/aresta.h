#pragma once

// Aresta de um grafo nao direcionado entre dois vertices (ids 0-indexados).
// O peso existe para o caso de instancias ponderadas; no tema A vale sempre 1.
class Aresta {
public:
    Aresta(int u, int v, double peso = 1.0) : u_(u), v_(v), peso_(peso) {}

    int origem() const { return u_; }
    int destino() const { return v_; }
    double peso() const { return peso_; }

    bool incideEm(int x) const;      // x e uma das extremidades?
    int outroExtremo(int x) const;   // extremidade oposta a x
    bool operator==(const Aresta& o) const;  // {u,v} e {v,u} sao a mesma aresta

private:
    int u_, v_;
    double peso_;
};
