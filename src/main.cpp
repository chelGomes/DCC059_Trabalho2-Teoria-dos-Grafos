#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <memory>
#include <iostream>
#include <random>
#include <sstream>

#include "Grafo.h"
#include "Guloso.h"
#include "GulosoRandomizado.h"
#include "GulosoReativo.h"
#include "Verificador.h"

using namespace std;

static void uso() {
    cerr << "Uso: ./trabalho <instancia> <tema A|B> <guloso|grasp|reativo> [opcoes]\n"
            "  -a a1[,a2,...]  alpha(s). grasp usa o 1o; reativo usa todos (padrao 0.1,0.3,0.5)\n"
            "  -i N            iteracoes (padrao: grasp 30, reativo 300)\n"
            "  -b N            tamanho do bloco do reativo (padrao 30)\n"
            "  -s N            semente (padrao: data/hora)\n"
            "  -o arquivo.csv  arquivo de resultados (padrao resultados.csv)\n"
            "  -p              imprime as arestas da solucao (formato 'u v')\n";
}

static void erro(const string& m) { cerr << "Erro: " << m << "\n"; uso(); exit(1); }

int main(int argc, char** argv) {
    if (argc < 4) { uso(); return 1; }
    string instancia = argv[1], temaS = argv[2], algo = argv[3];

    Tema tema;
    if (temaS == "A" || temaS == "a") tema = Tema::A;
    else if (temaS == "B" || temaS == "b") tema = Tema::B;
    else erro("tema deve ser A ou B");
    if (algo != "guloso" && algo != "grasp" && algo != "reativo") erro("algoritmo invalido");

    vector<double> alphas;
    int iter = -1, bloco = 30;
    bool temSemente = false, imprimir = false;
    unsigned int semente = 0;
    string csv = "resultados.csv";

    for (int i = 4; i < argc; ++i) {
        string o = argv[i];
        auto prox = [&]() -> string { if (i + 1 >= argc) erro("falta valor para " + o); return argv[++i]; };
        if (o == "-a") {
            stringstream ss(prox()); string t;
            while (getline(ss, t, ',')) alphas.push_back(atof(t.c_str()));
        } else if (o == "-i") iter = atoi(prox().c_str());
        else if (o == "-b") bloco = atoi(prox().c_str());
        else if (o == "-s") { semente = (unsigned)strtoul(prox().c_str(), nullptr, 10); temSemente = true; }
        else if (o == "-o") csv = prox();
        else if (o == "-p") imprimir = true;
        else erro("opcao desconhecida " + o);
    }
    if (alphas.empty()) alphas = (algo == "reativo") ? vector<double>{0.1, 0.3, 0.5} : vector<double>{0.3};
    for (double a : alphas) if (a < 0 || a > 1) erro("alpha deve estar em [0,1]");
    if (iter < 0) iter = (algo == "reativo") ? 300 : 30;
    if (iter <= 0 || bloco <= 0) erro("iteracoes e bloco devem ser positivos");

    Grafo g; string msg;
    if (!g.lerArquivo(instancia, msg)) erro(msg);

    // semente gerada UMA unica vez, e impressa para permitir repetir o teste
    if (!temSemente) semente = (unsigned)chrono::system_clock::now().time_since_epoch().count();
    mt19937 rng(semente);
    cout << "Semente: " << semente << "\n";

    auto t0 = chrono::steady_clock::now();
    unique_ptr<Algoritmo> alg;
    if (algo == "guloso") alg.reset(new Guloso(g, tema));
    else if (algo == "grasp") alg.reset(new GulosoRandomizado(g, tema, alphas[0], iter));
    else alg.reset(new GulosoReativo(g, tema, alphas, iter, bloco));
    ResultadoBusca r = alg->executar(rng);
    double tempo = chrono::duration<double>(chrono::steady_clock::now() - t0).count();

    ResultadoVerificacao v = Verificador(g, tema).verificar(r.melhor.arestas, r.melhor.valor);

    cout << "Instancia: " << instancia << " (n=" << g.n() << ", m=" << g.m() << ")\n"
         << "Tema " << temaS << " / " << algo << "\n"
         << "Melhor valor: " << r.melhor.valor << "\n"
         << "Media das iteracoes: " << r.media << "\n"
         << "Alpha vencedor: " << r.alphaVencedor << "\n"
         << "Tempo (s): " << tempo << "\n"
         << "Verificador: " << (v.ok ? "OK" : "FALHOU") << " - " << v.mensagem << "\n";

    if (imprimir) for (const Aresta& e : r.melhor.arestas) cout << e.origem() + 1 << " " << e.destino() + 1 << "\n";

    // linha no CSV
    bool novo = true;
    { ifstream f(csv); if (f && f.peek() != ifstream::traits_type::eof()) novo = false; }
    ofstream out(csv, ios::app);
    if (novo) out << "data_hora,instancia,tema,algoritmo,alpha,iteracoes,bloco,semente,tempo_s,"
                     "melhor_valor,alpha_vencedor,media_iteracoes,verificada\n";
    time_t agora = time(nullptr); char buf[32];
    strftime(buf, sizeof buf, "%Y-%m-%d %H:%M:%S", localtime(&agora));
    string alphaCol;
    if (algo != "guloso") for (size_t i = 0; i < alphas.size(); ++i) alphaCol += (i ? ";" : "") + to_string(alphas[i]).substr(0, 4);
    out << buf << "," << instancia << "," << temaS << "," << algo << "," << alphaCol << ","
        << (algo == "guloso" ? "" : to_string(iter)) << "," << (algo == "reativo" ? to_string(bloco) : "") << ","
        << semente << "," << tempo << "," << r.melhor.valor << ","
        << (algo == "guloso" ? "" : to_string(r.alphaVencedor).substr(0, 4)) << "," << r.media << "," << (v.ok ? 1 : 0) << "\n";

    return v.ok ? 0 : 2;
}
