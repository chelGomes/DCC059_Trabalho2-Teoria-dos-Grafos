#include "Grafo.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

namespace {
bool ehNumero(const std::string& s) {
    return !s.empty() && std::all_of(s.begin(), s.end(), [](unsigned char c) { return std::isdigit(c); });
}
}  // namespace

// Formatos aceitos:
//  (1) benchmark do tema A:     V: 30 / E: 44 / "Edge_Id Vi Vj" / "e1 1 2" ...
//  (2) formato simples:         "n m" na primeira linha, depois "u v" por linha
// Linhas de titulo e linhas vazias sao ignoradas; vertices de 1..n (ou 0..n-1).
bool Grafo::lerArquivo(const std::string& caminho, std::string& erro) {
    std::ifstream in(caminho);
    if (!in) { erro = "nao foi possivel abrir " + caminho; return false; }

    int n = -1;
    std::vector<Aresta> brutas;
    std::string linha;
    while (std::getline(in, linha)) {
        std::istringstream ss(linha);
        std::vector<std::string> t;
        std::string tok;
        while (ss >> tok) t.push_back(tok);
        if (t.empty()) continue;

        std::string p = t[0];
        if (p == "V:" || p == "V") {                       // "V: 30"
            if (t.size() >= 2 && ehNumero(t[1])) n = std::stoi(t[1]);
        } else if (p == "E:" || p == "E") {                // "E: 44" (nao usado)
            continue;
        } else if (t.size() == 2 && ehNumero(t[0]) && ehNumero(t[1])) {
            if (n < 0) n = std::stoi(t[0]);                // formato simples: "n m"
            else brutas.push_back(Aresta(std::stoi(t[0]), std::stoi(t[1])));
        } else if (t.size() >= 3 && ehNumero(t[t.size() - 2]) && ehNumero(t[t.size() - 1])) {
            brutas.push_back(Aresta(std::stoi(t[t.size() - 2]), std::stoi(t[t.size() - 1])));  // "e1 1 2"
        }                                                  // demais linhas: titulos
    }
    if (n <= 0) { erro = "numero de vertices nao encontrado"; return false; }

    int menor = n, maior = -1;
    for (const Aresta& e : brutas) {
        menor = std::min({menor, e.origem(), e.destino()});
        maior = std::max({maior, e.origem(), e.destino()});
    }
    int desloc = (menor == 0 && maior <= n - 1) ? 0 : 1;  // vertices 0-indexados ou 1-indexados
    if (maior - desloc >= n || menor - desloc < 0) { erro = "vertice fora do intervalo"; return false; }

    nos_.clear();
    arestas_.clear();
    for (int v = 0; v < n; ++v) nos_.push_back(No(v));
    for (const Aresta& e : brutas) {
        int u = e.origem() - desloc, v = e.destino() - desloc;
        if (u == v) continue;  // ignora lacos
        nos_[u].adicionarVizinho(v);
        nos_[v].adicionarVizinho(u);
    }
    for (No& no : nos_) no.organizar();  // remove arestas repetidas

    for (int u = 0; u < n; ++u)
        for (int v : nos_[u].vizinhos())
            if (u < v) arestas_.push_back(Aresta(u, v));
    return true;
}
