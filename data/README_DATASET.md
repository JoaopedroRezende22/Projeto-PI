# Datasets utilizados

O projeto utiliza três datasets com finalidades diferentes: validação funcional, teste de caminhos mínimos e experimentos de desempenho com uma base real.

## 1. Dataset Facebook

- **Arquivo:** `facebook_combined.txt`
- **Fonte:** Stanford Network Analysis Project (SNAP).
- **URL:** https://snap.stanford.edu/data/ego-Facebook.html
- **Data de acesso:** não registrada.
- **Significado dos vértices:** usuários da rede social Facebook.
- **Significado das arestas:** relações de amizade entre usuários.
- **Tipo de grafo:** não direcionado.
- **Quantidade de vértices:** 4.039.
- **Quantidade de arestas:** 88.234.

Essa base real é utilizada nos experimentos de desempenho e na comparação entre as representações por lista e matriz de adjacência. São considerados subconjuntos de 100, 500, 1.000 e 4.039 vértices, utilizando somente as arestas cujas duas extremidades pertencem ao subconjunto.

## 2. Dataset demonstrativo do projeto

- **Arquivo:** `projeto_exemplo.txt`
- **Finalidade:** validar o funcionamento dos algoritmos e demonstrar a aplicação PERT/CPM.
- **Características:** contém 10 atividades e suas respectivas dependências.

É um dataset pequeno e controlado, utilizado nos testes funcionais e na demonstração do planejamento de projetos industriais.

## 3. Dataset ponderado

- **Arquivo:** `grafo_ponderado.txt`
- **Finalidade:** testar o carregamento de grafos ponderados e o algoritmo de Dijkstra.
- **Quantidade de vértices:** 4.
- **Vértices:** A, B, C e D.
- **Tipo de grafo:** direcionado.
- **Arestas e pesos:**
  - A → B: 10
  - A → C: 3
  - C → B: 2
  - B → D: 4
  - C → D: 8

## Observações

Os datasets possuem finalidades distintas:

- O Facebook Combined é utilizado nos experimentos com dados reais.
- O dataset demonstrativo é utilizado na validação e demonstração do PERT/CPM.
- O dataset ponderado é utilizado nos testes de Dijkstra.

Os resultados experimentais são armazenados nos arquivos CSV disponíveis na raiz do projeto.
