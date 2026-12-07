# Árvore Geradora com Máximo de Folhas (Tema A)

Trabalho 2 de **DCC059 – Teoria dos Grafos** (UFJF).
Heurísticas construtivas em C++ para o problema da árvore geradora com máximo de folhas.

> Grupo: _(nomes e matrículas)_

## O problema

Dado um grafo `G = (V, E)` **conexo e não ponderado**, encontrar uma árvore geradora `T` de `G` que maximize o número de folhas, isto é, de vértices de grau 1 em `T`:

```
max |{ v ∈ V : grau_T(v) = 1 }|
```

É um problema NP-difícil. Maximizar folhas equivale a minimizar os vértices internos, que formam um conjunto dominante conexo de `G`.

**Aplicação:** redes de sensores (por exemplo, detecção de incêndios florestais). Os vértices internos formam a espinha dorsal da rede.

## Algoritmos implementados

Todos usam o mesmo construtivo, descrito a seguir.

### Construtivo guloso

1. Escolhe a raiz: o vértice de maior grau em `G`.
2. Insere a raiz e todos os seus vizinhos na árvore (os vizinhos viram folhas).
3. Enquanto houver vértice fora da árvore:
   - para cada vértice `f` da árvore ainda não expandido, calcula o ganho `g(f)`, que é o número de vizinhos de `f` fora da árvore;
   - escolhe o `f` de maior ganho e o **expande**, ligando a ele todos os seus vizinhos fora da árvore.
4. Se o grafo é conexo, o processo termina com uma árvore geradora.

### Guloso randomizado (GRASP)

Mesmo construtivo, com **lista restrita de candidatos** (LCR). A cada passo, sorteia-se um vértice cujo ganho satisfaz:

```
g(f) ≥ g_max − α · (g_max − g_min)
```

- `α = 0` reproduz o guloso puro. `α = 1` é totalmente aleatório.
- Parâmetros: **α** e **número de iterações**.
- Retorna a melhor solução entre todas as iterações.

### Guloso randomizado reativo

Variante do GRASP em que o α é escolhido de um conjunto, com probabilidades atualizadas ao longo da execução.

- Parâmetros: **conjunto de α**, **número de iterações** e **tamanho do bloco**.
- Probabilidades iniciais iguais.
- A cada bloco de iterações, para cada α_i com média `A_i` e melhor valor global `melhor`:
  - `q_i = A_i / melhor` (maximização);
  - `p_i = q_i / Σ q_j`, com piso de 0,02 para nenhum α sumir.

### Verificador

Classe `Verificador`, independente dos algoritmos (`src/Verificador.cpp`). Recebe o grafo e a solução e confere:

- o número de arestas é `|V| − 1`;
- todas as arestas pertencem ao grafo e não há repetição;
- não há ciclo e a solução é conexa (Union-Find);
- recalcula o número de folhas do zero e compara com o valor reportado.

## Estrutura do repositório

```
src/
  no.h/.cpp             classe No (vértice: id e lista de vizinhos)
  aresta.h/.cpp         classe Aresta (extremidades e peso)
  Tipos.h               tema (A ou B) e solução
  Grafo.h/.cpp          classe Grafo (objetos No e Aresta) e leitura de arquivo
  Construtivo.h/.cpp    classe Construtivo: construtivo guloso com LCR (temas A e B)
  Algoritmo.h           interface comum dos algoritmos e resultado da busca
  Guloso.h/.cpp         classe Guloso
  GulosoRandomizado.h/.cpp   classe GulosoRandomizado (GRASP)
  GulosoReativo.h/.cpp  classe GulosoReativo (GRASP reativo)
  Verificador.h/.cpp    classe Verificador, independente dos algoritmos
  main.cpp              linha de comando, semente, CSV
instancias/             instâncias do experimento
rodar_experimentos.sh
Makefile
LEIAME.txt              resumo de execução
```

## Compilação

Ambiente Linux, g++ com suporte a C++14 (versão 5 ou superior):

```bash
make
```

Gera o executável `./trabalho`. Sem o `make`, compile direto:

```bash
g++ -O2 -std=c++14 -o trabalho src/*.cpp
```

## Execução

```
./trabalho <instancia> A <guloso|grasp|reativo> [opções]
```

| Opção | Descrição |
|-------|-----------|
| `-a`  | α. No `grasp`, um valor. No `reativo`, lista separada por vírgula (padrão `0.1,0.3,0.5`) |
| `-i`  | Número de iterações (padrão: `grasp` 30, `reativo` 300) |
| `-b`  | Tamanho do bloco do reativo (padrão 30) |
| `-s`  | Semente de randomização (padrão: data/hora) |
| `-o`  | Arquivo CSV de resultados (padrão `resultados.csv`) |
| `-p`  | Imprime as arestas da solução (`u v`) |

Exemplos:

```bash
./trabalho instancias/aleatoria100.txt A guloso
./trabalho instancias/aleatoria100.txt A grasp -a 0.3 -i 100
./trabalho instancias/aleatoria100.txt A reativo -a 0.1,0.3,0.5 -i 300 -b 30
./trabalho instancias/estrela5.txt A guloso -p   # imprime a árvore
```

A semente usada é sempre impressa. Para repetir um teste: `-s <semente>`.
As arestas impressas com `-p` podem ser coladas em <http://csacademy.com/app/graph_editor/>.

## Formato da instância

O leitor aceita dois formatos (linhas vazias, títulos e quebras de linha do Windows são tolerados):

**1. Formato do benchmark do tema A** (Mendeley Data)

```
V: 30
E: 44
Edge_Id Vi Vj
e1      1  2
e2      2  3
...
```

**2. Formato simples:** primeira linha `n m`, depois uma linha `u v` por aresta.

```
5 4
1 2
1 3
1 4
1 5
```

Os vértices podem ser numerados de 1 a `n` (usual) ou de 0 a `n-1`. Laços e arestas repetidas são ignorados.

## Resultados (CSV)

Cada execução acrescenta uma linha em `resultados.csv`, com as colunas:

`data_hora, instancia, tema, algoritmo, alpha, iteracoes, bloco, semente, tempo_s, melhor_valor, alpha_vencedor, media_iteracoes, verificada`

A coluna `verificada` vale 1 quando o verificador aprovou a solução.

## Experimentos

```bash
./rodar_experimentos.sh A "0.1 0.3 0.5"
```

Para cada instância em `instancias/`:

- 1 execução do guloso;
- 10 execuções do GRASP por valor de α (100 iterações);
- 10 execuções do reativo (300 iterações, blocos de 30).

Cada execução usa uma semente diferente. Os valores de α são exemplos e devem ser ajustados pelo grupo.

## Testes de verificação

Instâncias pequenas com ótimo conhecido à mão (em `instancias/`):

| Instância | Ótimo (folhas) |
|-----------|----------------|
| `estrela5.txt` (K₁,₄) | 4 |
| `ciclo5.txt` (C₅) | 2 |
| `k4.txt` (K₄) | 3 |
| `aranha3.txt` (aranha com 3 pernas) | 3 |

Os três algoritmos encontram o ótimo nessas instâncias, e todas as soluções passam pelo verificador.

## Uso de IA

_(Descrever aqui como a IA foi utilizada no projeto, ou declarar que não foi.)_
