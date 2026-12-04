# Projeto de Teoria dos Grafos — PERT/CPM

Projeto acadêmico desenvolvido em C11 para aplicação de algoritmos de Teoria dos Grafos ao planejamento de projetos industriais, análise de redes e comparação experimental de estruturas de dados.

## 1. Objetivos

- Implementar manualmente estruturas de representação de grafos.
- Desenvolver algoritmos clássicos de Teoria dos Grafos.
- Aplicar grafos direcionados acíclicos ao planejamento de projetos.
- Calcular cronogramas utilizando PERT/CPM.
- Comparar desempenho e consumo de memória entre lista e matriz de adjacência.

## 2. Funcionalidades implementadas

### Representação de grafos
- Lista de adjacência.
- Matriz de adjacência.
- Suporte a grafos direcionados e não direcionados.
- Arestas ponderadas.
- Carregamento de grafos a partir de arquivos.

### Algoritmos de Teoria dos Grafos
- Busca em largura (BFS).
- Busca em profundidade (DFS).
- Verificação de conectividade.
- Conectividade forte de dígrafos.
- Detecção de ciclos.
- Ordenação topológica pelos algoritmos de Kahn e DFS.
- Identificação de pontes e vértices de articulação utilizando Tarjan.
- Verificação de condições relacionadas à Fórmula de Euler.
- Coloração gulosa.
- Coloração exata por retrocesso (backtracking).
- Algoritmo de Dijkstra para caminhos mínimos em grafos ponderados.

### PERT/CPM
- Cálculo dos tempos mais cedo.
- Cálculo dos tempos mais tarde.
- Cálculo das folgas das atividades.
- Identificação e impressão dos caminhos críticos.
- Determinação da duração total do projeto.

**Importante sobre a planaridade:** a Fórmula de Euler e as desigualdades derivadas são condições necessárias em determinados casos, mas não constituem, isoladamente, um algoritmo completo de reconhecimento de planaridade.

## 3. Tecnologias

- Linguagem C11.
- GCC.
- Estruturas de dados implementadas manualmente.
- Testes automatizados em C.
- Arquivos CSV para armazenamento dos resultados experimentais.

Não foram utilizadas bibliotecas prontas de grafos.

## 4. Estrutura do projeto

```text
include/
  grafo.h

src/
  grafo.c
  main.c

tests/
  test_grafo.c
  test_coloracao.c
  test_dataset_facebook.c

data/
  projeto_exemplo.txt
  grafo_ponderado.txt
  facebook_combined.txt
  README_DATASET.md

resultados_rf03.csv
resultados_coloracao.csv

Makefile
build.bat
.gitignore
README.md
ENTREGA.md

docs/
  Artigo_SBC_PERT_CPM.pdf
  Artigo_SBC_PERT_CPM.docx
```

## 5. Compilação e execução

### Windows

Na raiz do projeto, execute:

```powershell
.\build.bat
```

O script compila o programa principal e os três executáveis de testes.

Para executar o programa:

```powershell
.\programa.exe
```

Para executar os testes gerais:

```powershell
.\testes.exe
```

Para executar os testes de coloração:

```powershell
.\teste_coloracao.exe
```

Para executar os experimentos com o dataset Facebook:

```powershell
.\teste_facebook.exe
```

### Makefile

Em ambientes com GNU Make, também é possível utilizar:

```bash
make
```

Executar os testes:

```bash
make testar
```

Executar os experimentos:

```bash
make experimentos
```

## 6. Datasets utilizados

### Dataset demonstrativo

O arquivo `data/projeto_exemplo.txt` contém um exemplo de projeto com 10 atividades e suas dependências. É utilizado para demonstrar e validar os cálculos PERT/CPM.

### Dataset ponderado

O arquivo `data/grafo_ponderado.txt` permite testar o carregamento de grafos com pesos nas arestas e a execução de algoritmos de caminhos mínimos.

### Dataset real — Facebook

Foi utilizado o dataset Facebook Combined, disponibilizado pelo Stanford Network Analysis Project (SNAP).

Fonte: https://snap.stanford.edu/data/ego-Facebook.html

Características:
- 4.039 vértices.
- 88.234 arestas.
- Representação de uma rede social, em que os vértices representam usuários e as arestas representam relações de amizade.

## 7. Resultados experimentais

### Comparação de memória

No dataset Facebook completo, a comparação entre as estruturas apresentou os seguintes resultados:

| Representação | Memória utilizada |
|---|---:|
| Lista de adjacência | 4,35 MiB |
| Matriz de adjacência | 124,77 MiB |

A lista de adjacência apresentou consumo de memória aproximadamente 28,7 vezes menor que a matriz nesse dataset.

### Comparação de tempo de execução

Tempos médios de 100 execuções no dataset completo (4.039 vértices), registrados em `resultados_rf03.csv`:

| Algoritmo | Lista de adjacência (ms) | Matriz de adjacência (ms) |
|---|---:|---:|
| BFS | 1,537 | 9,643 |
| DFS | 1,549 | 10,813 |
| Dijkstra | 9,884 | 80,936 |

O CSV também traz os resultados para 100, 500 e 1.000 vértices.

Os tempos podem variar conforme o ambiente de execução e as condições do sistema.

### Comparação de coloração

Nos experimentos de coloração, foram avaliados os algoritmos guloso e exato, utilizando diferentes tipos de grafos e representações.

Um dos resultados observados foi o grafo coroa com 6 vértices:

| Algoritmo | Número de cores |
|---|---:|
| Guloso | 3 |
| Exato | 2 |

Esse resultado demonstra que a coloração gulosa nem sempre encontra a quantidade mínima de cores.

Os resultados dos experimentos estão registrados nos arquivos `resultados_rf03.csv` e `resultados_coloracao.csv`.

## 8. Cenário PERT/CPM

O projeto demonstrativo possui:

- 10 atividades.
- 12 dependências.
- Duração total de 22 dias.
- Caminho crítico: A → B → D → F → H → I → J.

O caminho crítico representa a sequência de atividades que determina a duração mínima do projeto, considerando as dependências e durações definidas no exemplo.

## 9. Testes

O projeto possui três conjuntos de testes:

- `test_grafo.c`: testes gerais das estruturas e dos algoritmos de grafos, incluindo PERT/CPM e Dijkstra.
- `test_coloracao.c`: testes dos algoritmos de coloração gulosa e exata.
- `test_dataset_facebook.c`: experimentos com o dataset real e comparação de representações.

Os testes gerais foram executados com sucesso. Os experimentos de coloração e do dataset também foram executados, com seus resultados registrados em arquivos CSV.

## 10. Artigo científico

O artigo no padrão SBC (6 páginas), com metodologia, modelagem e discussão dos resultados, está em [`docs/Artigo_SBC_PERT_CPM.pdf`](docs/Artigo_SBC_PERT_CPM.pdf) (versão editável em `docs/Artigo_SBC_PERT_CPM.docx`).

## 11. Organização do desenvolvimento

- Uma branch `feature/*` por funcionalidade, integrada à `develop` por pull request.
- Issues ligadas aos pull requests que as resolvem.
- Quadro Kanban no GitHub Projects acompanhando o andamento das tarefas.

## 12. Conclusão

O projeto contempla a implementação de estruturas e algoritmos fundamentais de Teoria dos Grafos, além de sua aplicação ao planejamento de projetos industriais por meio do PERT/CPM.

Os experimentos demonstram diferenças relevantes entre lista e matriz de adjacência em consumo de memória e tempo de execução. Também permitem comparar a coloração gulosa com a coloração exata, evidenciando diferenças entre soluções aproximadas e ótimas.

O desenvolvimento integra implementação, testes automatizados e análise experimental, aplicando os conceitos estudados na disciplina.
