# Entrega — Fases I e II

## Tema

Gestão de Projetos Industriais (PERT/CPM): o cronograma de uma linha de montagem é modelado como um grafo direcionado acíclico (DAG), em que vértices são tarefas e arestas são dependências.

## Fase I — Topologia e conectividade

- [x] Representação por lista de adjacência
- [x] Representação por matriz de adjacência
- [x] BFS e DFS
- [x] Conectividade de grafo não direcionado e conectividade forte de dígrafo
- [x] Vértices de articulação e pontes (Tarjan)
- [x] Verificação das condições baseadas na Fórmula de Euler
- [x] Detecção de ciclos
- [x] Ordenação topológica por Kahn e por DFS
- [x] Testes automatizados

## Fase II — Otimização e complexidade

- [x] Tempo de cada tarefa modelado como peso
- [x] PERT/CPM: tempos mais cedo e mais tarde, folgas e caminhos críticos (longest path em DAG)
- [x] Duração total do projeto: 22 dias; caminho crítico A → B → D → F → H → I → J
- [x] Dijkstra com min-heap para caminhos mínimos em grafos ponderados
- [x] Coloração gulosa e coloração exata por backtracking
- [x] Testes automatizados das funcionalidades da Fase II

## Experimentos

- [x] Dataset real com pelo menos 1.000 vértices: Facebook Combined (SNAP), 4.039 vértices e 88.234 arestas
- [x] Experimentos com 100, 500, 1.000 e 4.039 vértices (`resultados_rf03.csv`)
- [x] Comparação de tempo e memória entre lista e matriz
- [x] Comparação entre coloração gulosa e exata (`resultados_coloracao.csv`)

## Artigo

- [x] Artigo científico de 6 páginas no padrão SBC: `docs/Artigo_SBC_PERT_CPM.pdf`

## Pendências

Nenhuma pendência obrigatória. Como trabalho futuro, o artigo propõe construir o grafo de conflitos a partir da sobreposição temporal das atividades, para uma alocação de equipes compatível com o cronograma.
