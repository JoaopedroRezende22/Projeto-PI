# Datasets utilizados

O projeto utiliza três datasets com finalidades diferentes.

## 1. Dataset Facebook

Arquivo: `facebook_combined.txt`

Base real disponibilizada pelo Stanford Network Analysis Project (SNAP).

- **Fonte:** Stanford Network Analysis Project (SNAP).
- **URL:** https://snap.stanford.edu/data/ego-Facebook.html
- **Data de acesso:** não registrada.
- **Significado dos vértices:** usuários da rede social Facebook.
- **Significado das arestas:** relações de amizade entre usuários.
- **Tipo de grafo:** não direcionado.
- **Quantidade de vértices:** 4.039.
- **Quantidade de arestas:** 88.234.

Essa base é utilizada nos experimentos de desempenho e comparação entre as representações por lista e matriz de adjacência.

## 2. Dataset de exemplo do projeto

Arquivo: `projeto_exemplo.txt`

Dataset pequeno e controlado, utilizado para validar o funcionamento dos algoritmos e demonstrar a análise PERT/CPM.

## 3. Dataset ponderado

Arquivo: `grafo_ponderado.txt`

Dataset de exemplo utilizado para testar o algoritmo de Dijkstra.

Contém quatro vértices (A, B, C e D), com arestas direcionadas e pesos definidos para permitir a validação dos caminhos mínimos.

## Observações

Os datasets possuem finalidades distintas: a base Facebook é utilizada nos experimentos com dados reais, enquanto os arquivos de exemplo são utilizados nos testes funcionais e demonstrações.