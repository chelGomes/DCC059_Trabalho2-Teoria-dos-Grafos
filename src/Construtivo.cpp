#include "Construtivo.h"

#include <algorithm>

int Construtivo::avaliar(const std::vector<Aresta>& arestas) const {
    std::vector<int> deg(g_.n(), 0);
    for (const Aresta& e : arestas) { deg[e.origem()]++; deg[e.destino()]++; }
    int r = 0;
    for (int d : deg) r += (tema_ == Tema::A) ? (d == 1) : (d > 2);
    return r;
}

bool Construtivo::melhorQue(int a, int b) const { return tema_ == Tema::A ? a > b : a < b; }

// Escolhe um indice da lista restrita: custo <= cmin + alpha * (cmax - cmin).
// Os custos sao sempre de MINIMIZACAO (no tema A usamos custo = -ganho).
int Construtivo::escolherRCL(const std::vector<double>& custo, double alpha, std::mt19937& rng,
                             bool det) {
    double cmin = *std::min_element(custo.begin(), custo.end());
    double cmax = *std::max_element(custo.begin(), custo.end());
    double limite = cmin + alpha * (cmax - cmin) + 1e-9;
    std::vector<int> rcl;
    for (int i = 0; i < (int)custo.size(); ++i)
        if (custo[i] <= limite) rcl.push_back(i);
    if (det) return rcl.front();
    std::uniform_int_distribution<int> d(0, (int)rcl.size() - 1);
    return rcl[d(rng)];
}

// ---------------- Tema A: maximo de folhas ----------------
// Comeca por um vertice de grau alto e, a cada passo, "expande" o vertice da arvore
// (ainda nao expandido) com mais vizinhos fora dela, ligando todos esses vizinhos.
Solucao Construtivo::construirA(double alpha, std::mt19937& rng, bool det) const {
    const int n = g_.n();
    std::vector<char> dentro(n, 0), expandido(n, 0);
    Solucao s;
    int cobertos = 0;

    auto expandir = [&](int u) {
        expandido[u] = 1;
        for (int w : g_.vizinhos(u))
            if (!dentro[w]) { dentro[w] = 1; s.arestas.push_back({u, w}); ++cobertos; }
    };

    std::vector<double> custo(n);
    for (int v = 0; v < n; ++v) custo[v] = -g_.grau(v);
    int raiz = escolherRCL(custo, alpha, rng, det);
    dentro[raiz] = 1; ++cobertos;
    expandir(raiz);

    while (cobertos < n) {
        std::vector<int> cand;
        std::vector<double> c;
        for (int v = 0; v < n; ++v) {
            if (!dentro[v] || expandido[v]) continue;
            int ganho = 0;
            for (int w : g_.vizinhos(v)) if (!dentro[w]) ++ganho;
            if (ganho > 0) { cand.push_back(v); c.push_back(-ganho); }
        }
        if (cand.empty()) break;  // grafo desconexo
        expandir(cand[escolherRCL(c, alpha, rng, det)]);
    }
    s.valor = avaliar(s.arestas);
    return s;
}

// ---------------- Tema B: minimo de vertices de ramificacao ----------------
// Cresce a arvore por arestas (u,v), u na arvore e v fora. Custo marginal = 1 se u ja
// tem grau 2 na arvore (passaria a ramificar). Entre as de custo minimo, o alpha escolhe
// pelo criterio de Warnsdorff: v com menos vizinhos ainda fora da arvore.
Solucao Construtivo::construirB(double alpha, std::mt19937& rng, bool det) const {
    const int n = g_.n();
    std::vector<char> dentro(n, 0);
    std::vector<int> degT(n, 0);
    Solucao s;

    std::vector<double> custoIni(n);
    for (int v = 0; v < n; ++v) custoIni[v] = g_.grau(v);
    int inicio = escolherRCL(custoIni, alpha, rng, det);
    dentro[inicio] = 1;
    int cobertos = 1;

    while (cobertos < n) {
        std::vector<int> w(n, -1);  // vizinhos de v fora da arvore (calculado sob demanda)
        std::vector<Aresta> cand;
        std::vector<int> marg;
        std::vector<double> c;
        for (int u = 0; u < n; ++u) {
            if (!dentro[u]) continue;
            for (int v : g_.vizinhos(u)) {
                if (dentro[v]) continue;
                if (w[v] < 0) {
                    w[v] = 0;
                    for (int x : g_.vizinhos(v)) if (!dentro[x]) ++w[v];
                }
                cand.push_back({u, v});
                marg.push_back(degT[u] == 2 ? 1 : 0);
                c.push_back(w[v]);
            }
        }
        if (cand.empty()) break;  // grafo desconexo
        // so entram na lista restrita as arestas de custo marginal minimo (nao criam
        // ramificacao desnecessaria); o alpha age apenas sobre o desempate w[v].
        int minMarg = *std::min_element(marg.begin(), marg.end());
        std::vector<Aresta> cand2;
        std::vector<double> c2;
        for (size_t i = 0; i < cand.size(); ++i)
            if (marg[i] == minMarg) { cand2.push_back(cand[i]); c2.push_back(c[i]); }
        Aresta e = cand2[escolherRCL(c2, alpha, rng, det)];
        s.arestas.push_back(e);
        degT[e.origem()]++; degT[e.destino()]++;
        dentro[e.destino()] = 1;
        ++cobertos;
    }
    s.valor = avaliar(s.arestas);
    return s;
}

Solucao Construtivo::construir(double alpha, std::mt19937& rng, bool det) const {
    return tema_ == Tema::A ? construirA(alpha, rng, det) : construirB(alpha, rng, det);
}
