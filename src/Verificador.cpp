#include "Verificador.h"

#include <algorithm>
#include <numeric>
#include <set>
#include <utility>

int Verificador::raiz(std::vector<int>& p, int x) {
    while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
    return x;
}

ResultadoVerificacao Verificador::verificar(const std::vector<Aresta>& arestas,
                                            int valorReportado) const {
    ResultadoVerificacao r{false, "", -1};
    const int n = g_.n();

    if ((int)arestas.size() != n - 1) {
        r.mensagem = "numero de arestas " + std::to_string(arestas.size()) +
                     " diferente de |V|-1 = " + std::to_string(n - 1);
        return r;
    }

    std::vector<int> pai(n), deg(n, 0);
    std::iota(pai.begin(), pai.end(), 0);
    std::set<std::pair<int, int>> vistas;

    for (const Aresta& e : arestas) {
        int u = e.origem(), v = e.destino();
        if (u < 0 || u >= n || v < 0 || v >= n || u == v) {
            r.mensagem = "aresta com vertice invalido";
            return r;
        }
        if (!g_.temAresta(u, v)) {
            r.mensagem = "aresta (" + std::to_string(u + 1) + "," + std::to_string(v + 1) +
                         ") nao pertence ao grafo";
            return r;
        }
        if (!vistas.insert(std::make_pair(std::min(u, v), std::max(u, v))).second) {
            r.mensagem = "aresta repetida na solucao";
            return r;
        }
        int a = raiz(pai, u), b = raiz(pai, v);
        if (a == b) { r.mensagem = "a solucao contem ciclo"; return r; }
        pai[a] = b;
        deg[u]++; deg[v]++;
    }

    int componentes = 0;
    for (int v = 0; v < n; ++v) if (raiz(pai, v) == v) componentes++;
    if (componentes != 1) { r.mensagem = "a solucao nao e conexa"; return r; }

    int valor = 0;
    for (int d : deg) valor += (tema_ == Tema::A) ? (d == 1) : (d > 2);
    r.valorRecalculado = valor;
    if (valor != valorReportado) {
        r.mensagem = "funcao objetivo reportada " + std::to_string(valorReportado) +
                     " mas recalculada " + std::to_string(valor);
        return r;
    }
    r.ok = true;
    r.mensagem = "solucao viavel";
    return r;
}
