# Projeto de Teoria dos Grafos — PERT/CPM

Projeto acadêmico desenvolvido em C11 para aplicar algoritmos e estruturas de dados de Teoria dos Grafos ao planejamento de projetos industriais e à análise experimental de grafos.

**Instituição:** Centro Universitário IESB — Brasília, DF, Brasil.

**Integrantes:**
- Natã Rodrigues Barbosa
- Daniel Delgado Trindade dos Santos
- João Pedro de Souza Rezende

## 1. Objetivos

O projeto utiliza grafos para representar dependências entre atividades e estudar diferentes problemas computacionais.

No modelo PERT/CPM:
- Cada vértice representa uma atividade.
- Cada atividade possui uma duração.
- Cada aresta direcionada `u -> v` representa uma dependência.
- A atividade `v` só pode começar após a conclusão de `u`.

Além do planejamento de projetos, o sistema permite analisar conectividade, caminhos, coloração e desempenho de diferentes representações de grafos.

## 2. Funcionalidades implementadas

### Representação e estruturas
- Lista de adjacência implementada manualmente em C.
- Matriz de adjacência implementada manualmente em C.
- Suporte a grafos direcionados e não direcionados.
- Suporte a arestas ponderadas.

### Algoritmos de grafos
- Busca em largura (BFS).
- Busca em profundidade (DFS).
- Conectividade de grafos não direcionados.
- Conectividade forte de dígrafos.
- Detecção de ciclos.
- Ordenação topológica pelo algoritmo de Kahn.
- Ordenação topológica por DFS.
- Vértices de articulação pelo algoritmo de Tarjan.
- Pontes pelo algoritmo de Tarjan.
- Algoritmo de Dijkstra para caminhos mínimos.
- Coloração gulosa.
- Coloração exata por backtracking.

### Planejamento PERT/CPM
- Cálculo dos tempos mais cedo e mais tarde.
- Cálculo dos inícios e términos das atividades.
- Cálculo das folgas.
- Identificação das atividades críticas.
- Identificação do caminho crítico.
- Cálculo da duração total do projeto.

### Análise estrutural
- Verificação de propriedades relacionadas à Fórmula de Euler.
- Análise de pontes e vértices de articulação.
- Análise de ciclos e conectividade.

**Observação sobre planaridade:** a Fórmula de Euler e as desigualdades derivadas são condições necessárias em determinados casos, mas não constituem, isoladamente, um algoritmo completo de reconhecimento de planaridade.

## 3. Linguagem e tecnologias

- Linguagem C11.
- Compilador GCC.
- Git e GitHub para controle de versão.
- Testes automatizados em C.

Os algoritmos de grafos são implementados manualmente, sem utilização de bibliotecas prontas de grafos.

## 4. Estrutura do projeto

```text
Projeto-PI/
├── data/
│   ├── projeto_exemplo.txt
│   ├── grafo_ponderado.txt
│   ├── facebook_combined.txt
│   └── README_DATASET.md
├── diagramas/
├── docs/
├── include/
│   └── grafo.h
├── results/
├── src/
│   ├── grafo.c
│   └── main.c
├── tests/
│   ├── test_grafo.c
│   ├── test_coloracao.c
│   └── test_dataset_facebook.c
├── resultados_rf03.csv
├── resultados_coloracao.csv
├── Makefile
├── build.bat
└── README.md
```

## 5. Compilação e execução

É necessário ter o GCC instalado e disponível no terminal.

### Programa principal

Na pasta raiz do projeto:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude src/main.c src/grafo.c -o programa.exe
```

Executar no PowerShell:

```powershell
.\programa.exe
```

### Testes principais

Compilar:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude tests/test_grafo.c src/grafo.c -o testes.exe
```

Executar:

```powershell
.\testes.exe
```

### Testes de coloração

Compilar:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude tests/test_coloracao.c src/grafo.c -o coloracao.exe
```

Executar:

```powershell
.\coloracao.exe
```

O teste compara a coloração gulosa e a coloração exata em diferentes tipos de grafos e representações.

### Experimentos com o dataset Facebook

Compilar:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude tests/test_dataset_facebook.c src/grafo.c -o teste_facebook.exe
```

Executar:

```powershell
.\teste_facebook.exe
```

Os experimentos geram resultados em `resultados_rf03.csv`.

## 6. Datasets utilizados

### Projeto demonstrativo

Arquivo: `data/projeto_exemplo.txt`

Contém 10 atividades e 12 dependências, utilizado para validar o modelo PERT/CPM.

Resultados conhecidos:
- Duração total: 22 dias.
- Caminho crítico: A-B-D-F-H-I-J.

### Dataset real — Facebook

Arquivo: `data/facebook_combined.txt`

Base pública disponibilizada pelo Stanford Network Analysis Project (SNAP), referente à rede social Facebook.

- 4.039 vértices.
- 88.234 arestas.

Fonte: https://snap.stanford.edu/data/ego-Facebook.html

Foram realizados experimentos com diferentes tamanhos de grafos, incluindo 100, 500, 1.000 e 4.039 vértices, para comparar as representações por lista e matriz de adjacência.

Os grafos menores são subgrafos induzidos pelos primeiros identificadores do dataset.

## 7. Resultados experimentais

### Comparação de representações

Foram avaliados:
- Consumo estimado de memória das estruturas.
- Tempo de execução de BFS.
- Tempo de execução de DFS.
- Tempo de execução de Dijkstra.

No dataset completo, com 4.039 vértices e 88.234 arestas, uma das execuções registradas apresentou:

| Métrica | Lista de adjacência | Matriz de adjacência |
|---|---:|---:|
| Memória estimada | 4,35 MiB | 124,77 MiB |
| BFS | 2.081,797 µs | 9.394,809 µs |
| DFS | 2.090,364 µs | 10.687,150 µs |
| Dijkstra | 12.506,193 µs | 82.424,025 µs |

Os valores são resultados de uma execução experimental e podem variar conforme o ambiente. A memória apresentada corresponde à estimativa das estruturas do grafo, não ao consumo total do processo.

Resultados completos: `resultados_rf03.csv`.

### Comparação de coloração

Foram comparados dois métodos:
- Algoritmo guloso.
- Algoritmo exato por backtracking.

Os testes contemplam grafos caminho, ciclo, completo, bipartido e coroa, utilizando lista e matriz de adjacência.

No grafo coroa, o algoritmo guloso utilizou 3 cores, enquanto o algoritmo exato encontrou uma solução com 2 cores.

Resultados completos: `resultados_coloracao.csv`.

## 8. Testes e validação

O projeto possui testes automatizados para verificar:
- Criação e liberação de grafos.
- Inserção de vértices e arestas.
- Representações por lista e matriz.
- Algoritmos de busca e caminhos mínimos.
- Arestas ponderadas.
- Cálculo PERT/CPM.
- Caminhos críticos e folgas.
- Coloração gulosa e exata.
- Casos especiais e entradas inválidas.

Os testes principais e os experimentos específicos foram compilados e executados durante o desenvolvimento.

## 9. Considerações finais

O projeto reúne estruturas de representação de grafos, algoritmos clássicos, planejamento PERT/CPM e experimentos de desempenho.

Os resultados permitem observar diferenças entre lista e matriz de adjacência e comparar abordagens gulosa e exata para o problema de coloração de grafos.
