# Relatório Técnico — Gestão de Projetos Industriais e Análise de Grafos (Fases I e II)

## 1. Introdução

Este projeto aplica conceitos de Teoria dos Grafos ao planejamento de projetos industriais e à análise computacional de redes.

A primeira parte utiliza um Grafo Direcionado Acíclico (DAG) para representar tarefas e suas dependências. A segunda parte implementa o planejamento PERT/CPM, algoritmos de otimização e experimentos para comparar representações de grafos e estratégias de coloração.

O sistema foi desenvolvido em linguagem C, com implementação própria das estruturas e dos algoritmos, utilizando lista e matriz de adjacência.

## 2. Modelagem do projeto industrial

O cenário demonstrativo contém dez tarefas, identificadas de A a J.

### 2.1 Dependências

```text
A -> B
A -> C
B -> D
C -> D
C -> E
D -> F
E -> F
D -> G
F -> H
G -> H
H -> I
I -> J
```

As arestas representam relações de precedência: uma tarefa deve ser concluída antes do início de sua sucessora.

O grafo possui dez vértices e doze arestas e é acíclico.

### 2.2 Duração das tarefas

```text
A=2, B=4, C=3, D=5, E=4,
F=3, G=2, H=2, I=4, J=2
```

As durações são expressas em dias.

## 3. Representações computacionais

Foram implementadas duas representações.

### 3.1 Lista de adjacência

Cada vértice possui uma lista encadeada de vértices adjacentes. A estrutura armazena as relações existentes e é adequada para grafos esparsos.

### 3.2 Matriz de adjacência

Utiliza uma estrutura bidimensional de dimensão V × V. A posição correspondente a dois vértices indica a existência de uma aresta.

A consulta de existência de aresta é direta, mas o consumo de memória cresce quadraticamente com a quantidade de vértices.

## 4. Algoritmos de busca e propriedades estruturais

Foram implementados:

- Busca em largura (BFS), utilizando fila.
- Busca em profundidade (DFS), utilizando recursão.
- Verificação de conectividade em grafos não direcionados.
- Verificação de conectividade forte em dígrafos.
- Ordenação topológica pelos algoritmos de Kahn e DFS.
- Identificação de vértices de articulação e pontes pela técnica de Tarjan.
- Verificação de condições relacionadas à Fórmula de Euler.
- Coloração gulosa de grafos.

A análise de articulações, pontes, Euler e coloração considera o grafo subjacente não direcionado das dependências quando aplicada ao cenário PERT/CPM.

A verificação baseada em Euler não constitui um algoritmo completo de reconhecimento de planaridade.

## 5. Planejamento PERT/CPM

A Fase II utiliza as durações e dependências das tarefas para calcular o cronograma do projeto.

### 5.1 Tempos mais cedo

O cálculo determina o início e o término mais cedo de cada tarefa, respeitando as dependências entre predecessoras e sucessoras.

### 5.2 Tempos mais tarde

O cálculo determina os limites mais tarde para início e término das tarefas sem aumentar a duração total do projeto.

### 5.3 Folgas

A folga representa o tempo pelo qual uma tarefa pode ser atrasada sem comprometer a duração total do projeto.

Tarefas com folga zero são identificadas como críticas.

### 5.4 Caminho crítico

O caminho crítico é formado pelas tarefas críticas conectadas pelas relações de precedência. Seu comprimento determina a duração mínima do projeto conforme as durações adotadas.

Para o cenário demonstrativo, o caminho crítico identificado é:

```text
A -> B -> D -> F -> H -> I -> J
```

A duração total calculada é de **22 dias**.

## 6. Coloração de grafos

Foram implementadas duas estratégias de coloração.

### 6.1 Algoritmo guloso

Percorre os vértices em ordem fixa e atribui a menor cor disponível que não esteja sendo utilizada por um vizinho já colorido.

É uma estratégia heurística: produz uma coloração válida, mas não garante o menor número possível de cores.

### 6.2 Algoritmo exato

Utiliza backtracking para testar atribuições de cores e encontrar o menor número necessário. A implementação utiliza quebra de simetria para evitar testar permutações equivalentes de cores.

O algoritmo garante uma solução ótima quando termina com sucesso, mas possui complexidade exponencial no pior caso.

### 6.3 Comparação experimental

Foram avaliados grafos sintéticos dos seguintes tipos:

- Caminho;
- Ciclo;
- Completo;
- Bipartido;
- Coroa.

As instâncias foram executadas com lista e matriz de adjacência, utilizando os algoritmos guloso e exato.

Foram medidos o número de cores, o tempo médio de execução e a memória estimada.

Um resultado relevante ocorreu no grafo coroa com seis vértices: o algoritmo guloso utilizou três cores, enquanto o algoritmo exato encontrou uma solução com duas cores.

Esse resultado demonstra que a heurística gulosa não garante uma coloração ótima.

## 7. Dataset real: Facebook Combined

Para avaliar o comportamento dos algoritmos em uma rede real, foi utilizado o dataset Facebook Combined, disponibilizado pelo Stanford Network Analysis Project (SNAP).

Fonte: https://snap.stanford.edu/data/ego-Facebook.html

Características da base:

- 4.039 vértices;
- 88.234 arestas;
- Rede não direcionada;
- Vértices representam usuários;
- Arestas representam relações de amizade.

O dataset original foi utilizado para gerar instâncias menores com 100, 500 e 1.000 vértices.

Essas instâncias foram construídas considerando os identificadores de vértices de 0 até V−1 e mantendo somente as arestas cujas duas extremidades pertencem ao intervalo selecionado. Portanto, são subgrafos por prefixo de identificadores, e não amostras aleatórias.

## 8. Metodologia dos experimentos

Foram comparadas as representações por lista e matriz de adjacência.

### 8.1 Algoritmos avaliados

- BFS;
- DFS;
- Dijkstra.

O algoritmo de Dijkstra utiliza um min-heap binário e rejeita arestas com pesos negativos.

### 8.2 Medição de desempenho

Os tempos foram medidos com `QueryPerformanceCounter`, utilizando a média de 100 execuções para cada combinação de tamanho, representação e algoritmo.

Os resultados foram convertidos para microssegundos.

A memória foi estimada pela função `grafo_estimar_memoria()`. Essa medida representa a estimativa da estrutura do grafo, não o consumo total de RAM do processo.

Os resultados foram exportados para `resultados_rf03.csv`.

### 8.3 Experimentos de coloração

Os experimentos de coloração utilizaram 1.000 repetições para cada configuração, registrando tempo médio, quantidade de cores e memória estimada.

Os resultados foram exportados para `resultados_coloracao.csv`.

## 9. Análise de complexidade

Considerando V como a quantidade de vértices e E como a quantidade de arestas:

| Algoritmo | Lista de adjacência | Matriz de adjacência |
|---|---|---|
| BFS | O(V + E) | O(V²) |
| DFS | O(V + E) | O(V²) |
| Dijkstra com min-heap | O((V + E) log E) | O(V² + E log E) |

O custo do Dijkstra considera que o heap pode armazenar entradas repetidas, pois a implementação não utiliza a operação decrease-key.

A coloração gulosa possui custo dependente da representação e da implementação das buscas de adjacência. O algoritmo exato utiliza backtracking e apresenta crescimento exponencial no pior caso.

## 10. Resultados experimentais: Facebook Combined

Para a instância completa, com 4.039 vértices e 88.234 arestas, foram obtidos os seguintes resultados:

| Métrica | Lista | Matriz |
|---|---:|---:|
| Memória estimada | 4,352 MiB | 124,775 MiB |
| BFS | 1.537,149 µs | 9.642,834 µs |
| DFS | 1.549,498 µs | 10.812,866 µs |
| Dijkstra | 9.884,374 µs | 80.936,317 µs |

A lista de adjacência utilizou aproximadamente 28,7 vezes menos memória que a matriz.

Também apresentou menor tempo médio nos três algoritmos avaliados.

Os resultados evidenciam a vantagem da lista de adjacência para a rede esparsa utilizada no experimento.

Essa conclusão está relacionada às características do dataset e à implementação avaliada, não significando que a lista seja superior em qualquer tipo de grafo ou operação.

## 11. Testes e validação

Foram desenvolvidos testes automatizados para validar as operações e os algoritmos implementados.

Entre os testes estão:

- Busca em largura e profundidade;
- Ordenação topológica;
- Detecção de ciclos;
- Conectividade;
- Articulações e pontes;
- Condições baseadas na Fórmula de Euler;
- Cálculos PERT/CPM;
- Coloração gulosa e exata;
- Algoritmos de caminhos mínimos;
- Carregamento de datasets.

Os programas de testes e experimentos são compilados pelo script `build.bat`.

Na execução validada durante o desenvolvimento, todos os testes automatizados passaram.

## 12. Limitações e considerações

Os experimentos foram executados em um ambiente específico, de modo que os tempos medidos podem variar conforme hardware, sistema operacional, compilador e condições de execução.

Os subconjuntos do Facebook Combined foram gerados por prefixo de identificadores, não por amostragem aleatória.

A memória registrada é uma estimativa das estruturas de dados utilizadas pelo grafo, não uma medição do consumo total do processo.

A coloração exata é adequada às instâncias pequenas avaliadas, mas o crescimento exponencial limita sua aplicação a grafos maiores.

A verificação baseada na Fórmula de Euler não comprova isoladamente a planaridade de um grafo.

## 13. Conclusão

O projeto implementou estruturas e algoritmos fundamentais de Teoria dos Grafos e aplicou esses conceitos ao planejamento de projetos industriais e à análise de redes.

Na aplicação PERT/CPM, foram calculados os tempos mais cedo e mais tarde, as folgas e o caminho crítico, permitindo determinar a duração do projeto demonstrativo.

Nos experimentos com o Facebook Combined, a lista de adjacência apresentou vantagens de memória e desempenho para a rede esparsa analisada.

Na coloração, a comparação entre os métodos guloso e exato demonstrou a diferença entre uma solução heurística e uma solução ótima.

Os resultados mostram a importância de selecionar estruturas de dados e algoritmos considerando as características do problema, o tamanho da entrada e o compromisso entre desempenho e qualidade da solução.

## 14. Referências

STANFORD NETWORK ANALYSIS PROJECT (SNAP). **Social Circles: Facebook**. Disponível em: https://snap.stanford.edu/data/ego-Facebook.html. Acesso em: 03 dez. 2026.

CORMEN, Thomas H. et al. **Introduction to Algorithms**. 3. ed. MIT Press, 2009.
