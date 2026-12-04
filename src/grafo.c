#include "grafo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>


typedef struct {
    size_t vertice;
    long long distancia;
} ElementoHeap;

typedef struct {
    ElementoHeap *elementos;
    size_t tamanho;
    size_t capacidade;
} MinHeap;

static void min_heap_inicializar(MinHeap *heap) {
    if (!heap) return;

    heap->elementos = NULL;
    heap->tamanho = 0;
    heap->capacidade = 0;
}

static void min_heap_liberar(MinHeap *heap) {
    if (!heap) return;

    free(heap->elementos);

    heap->elementos = NULL;
    heap->tamanho = 0;
    heap->capacidade = 0;
}

static int min_heap_garantir_capacidade(MinHeap *heap) {
    if (!heap) return 0;

    if (heap->tamanho < heap->capacidade)
        return 1;

    size_t nova_capacidade;

    if (heap->capacidade == 0) {
        nova_capacidade = 16;
    } else {
        if (heap->capacidade > SIZE_MAX / 2)
            return 0;

        nova_capacidade = heap->capacidade * 2;
    }

    if (nova_capacidade > SIZE_MAX / sizeof(ElementoHeap))
        return 0;

    ElementoHeap *novo = (ElementoHeap *)realloc(
        heap->elementos,
        nova_capacidade * sizeof(ElementoHeap)
    );

    if (!novo) return 0;

    heap->elementos = novo;
    heap->capacidade = nova_capacidade;

    return 1;
}

static int min_heap_inserir(
    MinHeap *heap,
    size_t vertice,
    long long distancia
) {
    if (!heap) return 0;

    if (!min_heap_garantir_capacidade(heap))
        return 0;

    size_t i = heap->tamanho++;

    /* Sobe o elemento enquanto seu pai tiver distância maior. */
    while (i > 0) {
        size_t pai = (i - 1) / 2;

        if (heap->elementos[pai].distancia <= distancia)
            break;

        heap->elementos[i] = heap->elementos[pai];
        i = pai;
    }

    heap->elementos[i].vertice = vertice;
    heap->elementos[i].distancia = distancia;

    return 1;
}

static int min_heap_remover(
    MinHeap *heap,
    ElementoHeap *resultado
) {
    if (!heap || !resultado || heap->tamanho == 0)
        return 0;

    *resultado = heap->elementos[0];

    ElementoHeap ultimo = heap->elementos[--heap->tamanho];

    if (heap->tamanho == 0)
        return 1;

    heap->elementos[0] = ultimo;

    size_t i = 0;

    /* Desce o último elemento para restaurar o min-heap. */
    while (1) {
        size_t esquerda = 2 * i + 1;
        size_t direita = 2 * i + 2;
        size_t menor = i;

        if (esquerda < heap->tamanho &&
            heap->elementos[esquerda].distancia <
            heap->elementos[menor].distancia) {
            menor = esquerda;
        }

        if (direita < heap->tamanho &&
            heap->elementos[direita].distancia <
            heap->elementos[menor].distancia) {
            menor = direita;
        }

        if (menor == i)
            break;

        heap->elementos[i] = heap->elementos[menor];
        i = menor;
    }

    heap->elementos[i] = ultimo;

    return 1;
}

static int garantir_capacidade_vertices(Grafo *g) {
    if (!g) return 0;

    if (g->quantidade_vertices < g->capacidade_vertices)
        return 1;

    size_t nova_capacidade;

    if (g->capacidade_vertices == 0) {
        nova_capacidade = 16;
    } else {
        /* Evita estouro ao dobrar a capacidade. */
        if (g->capacidade_vertices > SIZE_MAX / 2)
            return 0;

        nova_capacidade = g->capacidade_vertices * 2;
    }

    /* Evita estouro no cálculo dos bytes. */
    if (nova_capacidade > SIZE_MAX / sizeof(Vertice))
        return 0;

    Vertice *novo = (Vertice *)realloc(
        g->vertices,
        nova_capacidade * sizeof(Vertice)
    );

    if (!novo) return 0;

    g->vertices = novo;
    g->capacidade_vertices = nova_capacidade;

    return 1;
}


static int redimensionar_matriz(Grafo *g, size_t novo_n) {
    if (!g || novo_n == 0) return 0;

    /* Evita estouro no cálculo da quantidade de elementos. */
    if (novo_n > SIZE_MAX / novo_n) return 0;

    size_t total = novo_n * novo_n;

    /* Evita estouro no cálculo dos bytes. */
    if (total > SIZE_MAX / sizeof(int)) return 0;

    int *nova = (int *)calloc(total, sizeof(int));
    int *nova_pesos = (int *)calloc(total, sizeof(int));

    if (!nova || !nova_pesos) {
        free(nova);
        free(nova_pesos);
        return 0;
    }

    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        for (size_t j = 0; j < g->quantidade_vertices; ++j) {
            size_t antigo_indice =
                i * g->quantidade_vertices + j;
            size_t novo_indice = i * novo_n + j;

            nova[novo_indice] = g->matriz[antigo_indice];
            nova_pesos[novo_indice] =
                g->matriz_pesos[antigo_indice];
        }
    }

    free(g->matriz);
    free(g->matriz_pesos);

    g->matriz = nova;
    g->matriz_pesos = nova_pesos;

    return 1;
}

static Adjacente *criar_adjacente(size_t destino, int peso) {
    Adjacente *novo = (Adjacente *)malloc(sizeof(Adjacente));
    if (!novo) return NULL;

    novo->destino = destino;
    novo->peso = peso;
    novo->proximo = NULL;

    return novo;
}

static int adicionar_na_lista(Vertice *v, size_t destino, int peso) {
    for (Adjacente *a = v->lista; a; a = a->proximo) {
        if (a->destino == destino) {
            a->peso = peso;
            return 1;
        }
    }

    Adjacente *novo = criar_adjacente(destino, peso);
    if (!novo) return 0;

    novo->proximo = v->lista;
    v->lista = novo;

    return 1;
}

int grafo_inicializar_com_representacao(
    Grafo *g,
    int direcionado,
    GrafoRepresentacao representacao
) {
    if (!g) return 0;

    if (representacao != GRAFO_LISTA &&
        representacao != GRAFO_MATRIZ &&
        representacao != GRAFO_AMBAS) {
        return 0;
    }

    g->vertices = NULL;
    g->quantidade_vertices = 0;
    g->capacidade_vertices = 0;
    g->quantidade_arestas = 0;
    g->direcionado = direcionado ? 1 : 0;
    g->representacao = representacao;
    g->matriz = NULL;
    g->matriz_pesos = NULL;

    return 1;
}

int grafo_inicializar(Grafo *g, int direcionado) {
    return grafo_inicializar_com_representacao(
        g,
        direcionado,
        GRAFO_AMBAS
    );
}

int grafo_indice_vertice(const Grafo *g, const char *rotulo) {
    if (!g || !rotulo) return -1;
    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        if (strcmp(g->vertices[i].rotulo, rotulo) == 0) return (int)i;
    }
    return -1;
}

int grafo_adicionar_vertice(Grafo *g, const char *rotulo) {
    if (!g || !rotulo || rotulo[0] == '\0') return 0;
    if (grafo_indice_vertice(g, rotulo) >= 0) return 1;
    if (strlen(rotulo) > ROTULO_MAX) return 0;
    if (!garantir_capacidade_vertices(g)) return 0;

    size_t antigo_n = g->quantidade_vertices;

    if (g->representacao != GRAFO_LISTA) {
        if (antigo_n == 0) {
            int *nova = (int *)calloc(1, sizeof(int));
            int *nova_pesos = (int *)calloc(1, sizeof(int));

            if (!nova || !nova_pesos) {
                free(nova);
                free(nova_pesos);
                return 0;
            }

            g->matriz = nova;
            g->matriz_pesos = nova_pesos;
        } else {
            if (!redimensionar_matriz(g, antigo_n + 1)) return 0;
        }
    }

    Vertice *v = &g->vertices[antigo_n];
    strncpy(v->rotulo, rotulo, ROTULO_MAX);
    v->rotulo[ROTULO_MAX] = '\0';
    v->duracao = 0;
    v->lista = NULL;
    g->quantidade_vertices++;
    return 1;
}

static void remover_da_lista(Vertice *v, size_t destino) {
    Adjacente **atual = &v->lista;

    while (*atual) {
        if ((*atual)->destino == destino) {
            Adjacente *remover = *atual;
            *atual = remover->proximo;
            free(remover);
            return;
        }

        atual = &(*atual)->proximo;
    }
}

int grafo_adicionar_aresta_com_peso(
    Grafo *g,
    const char *origem,
    const char *destino,
    int peso
) {
    if (!g || !origem || !destino) return 0;

    if (!grafo_adicionar_vertice(g, origem)) return 0;
    if (!grafo_adicionar_vertice(g, destino)) return 0;

    int u = grafo_indice_vertice(g, origem);
    int v = grafo_indice_vertice(g, destino);

    if (u < 0 || v < 0) return 0;

    size_t n = g->quantidade_vertices;
    size_t uv = (size_t)u * n + (size_t)v;
    size_t vu = (size_t)v * n + (size_t)u;

    int usa_lista = g->representacao != GRAFO_MATRIZ;
    int usa_matriz = g->representacao != GRAFO_LISTA;

    int existe = 0;

    if (usa_matriz) {
        existe = g->matriz[uv];
    } else {
        for (Adjacente *a = g->vertices[u].lista;
             a;
             a = a->proximo) {
            if (a->destino == (size_t)v) {
                existe = 1;
                break;
            }
        }
    }

    if (existe) {
        if (usa_lista) {
            if (!adicionar_na_lista(&g->vertices[u], (size_t)v, peso))
                return 0;

            if (!g->direcionado && u != v) {
                if (!adicionar_na_lista(
                        &g->vertices[v], (size_t)u, peso)) {
                    return 0;
                }
            }
        }

        if (usa_matriz) {
            g->matriz_pesos[uv] = peso;

            if (!g->direcionado && u != v) {
                g->matriz_pesos[vu] = peso;
            }
        }

        return 1;
    }

    if (usa_lista) {
        if (!adicionar_na_lista(&g->vertices[u], (size_t)v, peso))
            return 0;

        if (!g->direcionado && u != v) {
            if (!adicionar_na_lista(&g->vertices[v], (size_t)u, peso)) {
                remover_da_lista(&g->vertices[u], (size_t)v);
                return 0;
            }
        }
    }

    if (usa_matriz) {
        g->matriz[uv] = 1;
        g->matriz_pesos[uv] = peso;

        if (!g->direcionado && u != v) {
            g->matriz[vu] = 1;
            g->matriz_pesos[vu] = peso;
        }
    }

    g->quantidade_arestas++;

    return 1;
}

/* Mantém compatibilidade com as chamadas antigas. */
int grafo_adicionar_aresta(
    Grafo *g,
    const char *origem,
    const char *destino
) {
    return grafo_adicionar_aresta_com_peso(g, origem, destino, 1);
}

void grafo_liberar(Grafo *g) {
    if (!g) return;

    if (g->vertices) {
        for (size_t i = 0; i < g->quantidade_vertices; ++i) {
            Adjacente *atual = g->vertices[i].lista;

            while (atual) {
                Adjacente *proximo = atual->proximo;
                free(atual);
                atual = proximo;
            }
        }
    }

    free(g->vertices);
    free(g->matriz);
    free(g->matriz_pesos);

    g->vertices = NULL;
    g->quantidade_vertices = 0;
    g->capacidade_vertices = 0;
    g->quantidade_arestas = 0;
    g->matriz = NULL;
    g->matriz_pesos = NULL;
}

int grafo_definir_duracao(Grafo *g, const char *tarefa, int dias) {
    if (!g || !tarefa || dias < 0) return 0;
    if (!grafo_adicionar_vertice(g, tarefa)) return 0;
    int i = grafo_indice_vertice(g, tarefa);
    if (i < 0) return 0;
    g->vertices[i].duracao = dias;
    return 1;
}

void grafo_imprimir_lista(const Grafo *g) {
    if (!g) return;
        if (g->representacao == GRAFO_MATRIZ) {
        printf("\nLista de adjacencia nao disponivel nesta representacao.\n");
        return;
    }
    printf("\nLista de adjacencia:\n");
    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        printf("  %s: ", g->vertices[i].rotulo);
        Adjacente *a = g->vertices[i].lista;
        int primeiro = 1;
        while (a) {
            if (!primeiro) printf(", ");
            printf("%s", g->vertices[a->destino].rotulo);
            primeiro = 0;
            a = a->proximo;
        }
        printf("\n");
    }
}

void grafo_imprimir_matriz(const Grafo *g) {
    if (!g) return;
        if (g->representacao == GRAFO_LISTA) {
        printf("\nMatriz de adjacencia nao disponivel nesta representacao.\n");
        return;
    }
    printf("\nMatriz de adjacencia:\n    ");
    for (size_t i = 0; i < g->quantidade_vertices; ++i) printf("%-4s", g->vertices[i].rotulo);
    printf("\n");
    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        printf("%-4s", g->vertices[i].rotulo);
        for (size_t j = 0; j < g->quantidade_vertices; ++j) {
            printf("%-4d", g->matriz[i * g->quantidade_vertices + j]);
        }
        printf("\n");
    }
}

void grafo_imprimir_matriz_pesos(const Grafo *g) {
    if (!g) return;
        if (g->representacao == GRAFO_LISTA) {
        printf("\nMatriz de pesos nao disponivel nesta representacao.\n");
        return;
    }

    size_t n = g->quantidade_vertices;

    printf("\nMatriz de pesos:\n    ");

    for (size_t i = 0; i < n; ++i) {
        printf("%-6s", g->vertices[i].rotulo);
    }

    printf("\n");

    for (size_t i = 0; i < n; ++i) {
        printf("%-4s", g->vertices[i].rotulo);

        for (size_t j = 0; j < n; ++j) {
            size_t indice = i * n + j;

            if (g->matriz[indice]) {
                printf("%-6d", g->matriz_pesos[indice]);
            } else {
                printf("%-6s", "-");
            }
        }

        printf("\n");
    }
}

static int *alocar_visitados(size_t n) {
    return (int *)calloc(n, sizeof(int));
}

int grafo_bfs(const Grafo *g, const char *inicio, size_t **ordem, size_t *tamanho) {
    if (!g || !inicio || !ordem || !tamanho) return 0;
    *ordem = NULL;
    *tamanho = 0;
    int inicio_i = grafo_indice_vertice(g, inicio);
    if (inicio_i < 0) return 0;

    int *visitado = alocar_visitados(g->quantidade_vertices);
    size_t *fila = (size_t *)malloc(g->quantidade_vertices * sizeof(size_t));
    size_t *saida = (size_t *)malloc(g->quantidade_vertices * sizeof(size_t));
    if ((!visitado && g->quantidade_vertices) || (!fila && g->quantidade_vertices) || (!saida && g->quantidade_vertices)) {
        free(visitado); free(fila); free(saida); return 0;
    }

    size_t ini = 0, fim = 0, qtd = 0;
    fila[fim++] = (size_t)inicio_i;
    visitado[inicio_i] = 1;

    while (ini < fim) {
        size_t u = fila[ini++];
        saida[qtd++] = u;

    if (g->representacao == GRAFO_MATRIZ) {
        size_t n = g->quantidade_vertices;

        for (size_t v = 0; v < n; ++v) {
            if (g->matriz[u * n + v] && !visitado[v]) {
                visitado[v] = 1;
                fila[fim++] = v;
            }
        }
    } else {
        for (Adjacente *a = g->vertices[u].lista;
            a;
            a = a->proximo) {
            if (!visitado[a->destino]) {
                visitado[a->destino] = 1;
                fila[fim++] = a->destino;
                }
            }
        }

    }

    free(visitado); free(fila);
    *ordem = saida; *tamanho = qtd;
    return 1;
}

static void dfs_rec(const Grafo *g, size_t u, int *visitado, size_t *saida, size_t *qtd) {
    visitado[u] = 1;
    saida[(*qtd)++] = u;

if (g->representacao == GRAFO_MATRIZ) {
    size_t n = g->quantidade_vertices;

    for (size_t v = 0; v < n; ++v) {
        if (g->matriz[u * n + v] && !visitado[v]) {
            dfs_rec(g, v, visitado, saida, qtd);
        }
    }
} else {
    for (Adjacente *a = g->vertices[u].lista;
         a;
         a = a->proximo) {
        if (!visitado[a->destino]) {
            dfs_rec(g, a->destino, visitado, saida, qtd);
        }
    }
}

}

int grafo_dfs(const Grafo *g, const char *inicio, size_t **ordem, size_t *tamanho) {
    if (!g || !inicio || !ordem || !tamanho) return 0;
    *ordem = NULL; *tamanho = 0;
    int inicio_i = grafo_indice_vertice(g, inicio);
    if (inicio_i < 0) return 0;

    int *visitado = alocar_visitados(g->quantidade_vertices);
    size_t *saida = (size_t *)malloc(g->quantidade_vertices * sizeof(size_t));
    if ((!visitado && g->quantidade_vertices) || (!saida && g->quantidade_vertices)) {
        free(visitado); free(saida); return 0;
    }
    size_t qtd = 0;
    dfs_rec(g, (size_t)inicio_i, visitado, saida, &qtd);
    free(visitado);
    *ordem = saida; *tamanho = qtd;
    return 1;
}

int grafo_conexo_nao_direcionado(const Grafo *g) {
    if (!g || g->direcionado) return 0;
    if (g->quantidade_vertices == 0) return 1;
    size_t *ordem = NULL, tamanho = 0;
    int ok = grafo_bfs(g, g->vertices[0].rotulo, &ordem, &tamanho);
    free(ordem);
    return ok && tamanho == g->quantidade_vertices;
}

int grafo_dijkstra(
    const Grafo *g,
    const char *origem,
    long long **distancias,
    int **predecessores
) {
    if (!g || !origem || !distancias || !predecessores)
        return 0;

    *distancias = NULL;
    *predecessores = NULL;

    size_t n = g->quantidade_vertices;

    if (n == 0 || n > (size_t)INT_MAX)
        return 0;

    int indice_origem = grafo_indice_vertice(g, origem);

    if (indice_origem < 0)
        return 0;

       /* Verifica se todas as arestas possuem pesos não negativos. */
    if (g->representacao == GRAFO_MATRIZ) {
        for (size_t u = 0; u < n; ++u) {
            for (size_t v = 0; v < n; ++v) {
                size_t indice = u * n + v;

                if (g->matriz[indice] &&
                    g->matriz_pesos[indice] < 0) {
                    return 0;
                }
            }
        }
    } else {
        for (size_t u = 0; u < n; ++u) {
            for (Adjacente *a = g->vertices[u].lista;
                 a;
                 a = a->proximo) {
                if (a->peso < 0 || a->destino >= n)
                    return 0;
            }
        }
    }

    /* Verifica possíveis estouros nas alocações. */
    if (n > SIZE_MAX / sizeof(long long) ||
        n > SIZE_MAX / sizeof(int)) {
        return 0;
    }

    long long *dist = (long long *)malloc(n * sizeof(long long));
    int *pred = (int *)malloc(n * sizeof(int));

    if (!dist || !pred) {
        free(dist);
        free(pred);
        return 0;
    }

    /* Inicializa as distâncias e os predecessores. */
    for (size_t i = 0; i < n; ++i) {
        dist[i] = LLONG_MAX;
        pred[i] = -1;
    }

    MinHeap heap;
    min_heap_inicializar(&heap);

    dist[indice_origem] = 0;

    if (!min_heap_inserir(&heap, (size_t)indice_origem, 0)) {
        min_heap_liberar(&heap);
        free(dist);
        free(pred);
        return 0;
    }

    /* Executa o algoritmo de Dijkstra. */
    while (heap.tamanho > 0) {
        ElementoHeap atual;

        if (!min_heap_remover(&heap, &atual)) {
            min_heap_liberar(&heap);
            free(dist);
            free(pred);
            return 0;
        }

        size_t u = atual.vertice;

        /* Ignora entradas antigas do heap. */
        if (atual.distancia != dist[u])
            continue;

               if (g->representacao == GRAFO_MATRIZ) {
            for (size_t v = 0; v < n; ++v) {
                size_t indice = u * n + v;

                if (!g->matriz[indice])
                    continue;

                long long peso = g->matriz_pesos[indice];

                if (dist[u] > LLONG_MAX - peso)
                    continue;

                long long nova_distancia = dist[u] + peso;

                if (nova_distancia < dist[v]) {
                    dist[v] = nova_distancia;
                    pred[v] = (int)u;

                    if (!min_heap_inserir(&heap, v, nova_distancia)) {
                        min_heap_liberar(&heap);
                        free(dist);
                        free(pred);
                        return 0;
                    }
                }
            }
        } else {
            for (Adjacente *a = g->vertices[u].lista;
                 a;
                 a = a->proximo) {
                size_t v = a->destino;
                long long peso = a->peso;

                if (dist[u] > LLONG_MAX - peso)
                    continue;

                long long nova_distancia = dist[u] + peso;

                if (nova_distancia < dist[v]) {
                    dist[v] = nova_distancia;
                    pred[v] = (int)u;

                    if (!min_heap_inserir(&heap, v, nova_distancia)) {
                        min_heap_liberar(&heap);
                        free(dist);
                        free(pred);
                        return 0;
                    }
                }
            }
        }
    }

    min_heap_liberar(&heap);

    *distancias = dist;
    *predecessores = pred;

    return 1;
}

static int dfs_matriz(
    const Grafo *g,
    size_t u,
    int *visitado,
    int transposta
) {
    visitado[u] = 1;

    size_t n = g->quantidade_vertices;

    if (g->representacao == GRAFO_MATRIZ) {
        for (size_t v = 0; v < n; ++v) {
            int existe = transposta
                ? g->matriz[v * n + u]
                : g->matriz[u * n + v];

            if (existe && !visitado[v]) {
                dfs_matriz(g, v, visitado, transposta);
            }
        }
    } else {
        for (size_t v = 0; v < n; ++v) {
            int existe = 0;

            if (!transposta) {
                for (Adjacente *a = g->vertices[u].lista;
                     a;
                     a = a->proximo) {
                    if (a->destino == v) {
                        existe = 1;
                        break;
                    }
                }
            } else {
                for (Adjacente *a = g->vertices[v].lista;
                     a;
                     a = a->proximo) {
                    if (a->destino == u) {
                        existe = 1;
                        break;
                    }
                }
            }

            if (existe && !visitado[v]) {
                dfs_matriz(g, v, visitado, transposta);
            }
        }
    }

    return 1;
}

static int todos_visitados(const int *visitado, size_t n) {
    for (size_t i = 0; i < n; ++i) if (!visitado[i]) return 0;
    return 1;
}

int grafo_reconstruir_caminho(
    const Grafo *g,
    const int *predecessores,
    const char *origem,
    const char *destino,
    size_t **caminho,
    size_t *tamanho
) {
    if (!g || !predecessores || !origem || !destino ||
        !caminho || !tamanho) {
        return 0;
    }

    *caminho = NULL;
    *tamanho = 0;

    size_t n = g->quantidade_vertices;

    if (n == 0 || n > SIZE_MAX / sizeof(size_t))
        return 0;

    int indice_origem = grafo_indice_vertice(g, origem);
    int indice_destino = grafo_indice_vertice(g, destino);

    if (indice_origem < 0 || indice_destino < 0)
        return 0;

    size_t *resultado = (size_t *)malloc(n * sizeof(size_t));

    if (!resultado)
        return 0;

    size_t quantidade = 0;
    size_t atual = (size_t)indice_destino;

    /* Percorre os predecessores do destino até a origem. */
    while (1) {
        if (quantidade >= n) {
            free(resultado);
            return 0;
        }

        resultado[quantidade++] = atual;

        if (atual == (size_t)indice_origem)
            break;

        int anterior = predecessores[atual];

        /* Não existe caminho ou o predecessor é inválido. */
        if (anterior < 0 || (size_t)anterior >= n) {
            free(resultado);
            return 0;
        }

        atual = (size_t)anterior;
    }

    /* Inverte o vetor para colocar origem antes do destino. */
    for (size_t i = 0; i < quantidade / 2; ++i) {
        size_t temporario = resultado[i];

        resultado[i] = resultado[quantidade - 1 - i];
        resultado[quantidade - 1 - i] = temporario;
    }

    *caminho = resultado;
    *tamanho = quantidade;

    return 1;
}

int digrafo_fortemente_conexo(const Grafo *g) {
    if (!g || !g->direcionado) return 0;
    if (g->quantidade_vertices == 0) return 1;

    int *visitado = alocar_visitados(g->quantidade_vertices);
    if (!visitado) return 0;
    dfs_matriz(g, 0, visitado, 0);
    int ida = todos_visitados(visitado, g->quantidade_vertices);
    memset(visitado, 0, g->quantidade_vertices * sizeof(int));
    dfs_matriz(g, 0, visitado, 1);
    int volta = todos_visitados(visitado, g->quantidade_vertices);
    free(visitado);
    return ida && volta;
}

int grafo_ordenacao_topologica_kahn(
    const Grafo *g,
    size_t **ordem,
    size_t *tamanho
) {
    if (!g || !ordem || !tamanho) return 0;

    *ordem = NULL;
    *tamanho = 0;

    if (!g->direcionado) return 0;

    size_t n = g->quantidade_vertices;

    int *grau = (int *)calloc(n, sizeof(int));
    size_t *fila = (size_t *)malloc(n * sizeof(size_t));
    size_t *saida = (size_t *)malloc(n * sizeof(size_t));

    if ((!grau && n) || (!fila && n) || (!saida && n)) {
        free(grau);
        free(fila);
        free(saida);
        return 0;
    }

    /* Calcula os graus de entrada. */
    if (g->representacao == GRAFO_MATRIZ) {
        for (size_t u = 0; u < n; ++u) {
            for (size_t v = 0; v < n; ++v) {
                if (g->matriz[u * n + v])
                    grau[v]++;
            }
        }
    } else {
        for (size_t u = 0; u < n; ++u) {
            for (Adjacente *a = g->vertices[u].lista;
                 a;
                 a = a->proximo) {
                grau[a->destino]++;
            }
        }
    }

    size_t ini = 0;
    size_t fim = 0;
    size_t qtd = 0;

    for (size_t i = 0; i < n; ++i) {
        if (grau[i] == 0)
            fila[fim++] = i;
    }

    /* Processa os vertices com grau de entrada zero. */
    while (ini < fim) {
        size_t u = fila[ini++];
        saida[qtd++] = u;

        if (g->representacao == GRAFO_MATRIZ) {
            for (size_t v = 0; v < n; ++v) {
                if (g->matriz[u * n + v]) {
                    if (--grau[v] == 0)
                        fila[fim++] = v;
                }
            }
        } else {
            for (Adjacente *a = g->vertices[u].lista;
                 a;
                 a = a->proximo) {
                if (--grau[a->destino] == 0)
                    fila[fim++] = a->destino;
            }
        }
    }

    free(grau);
    free(fila);

    if (qtd != n) {
        free(saida);
        return 0;
    }

    *ordem = saida;
    *tamanho = qtd;

    return 1;
}

static int dfs_topo(
    const Grafo *g,
    size_t u,
    int *estado,
    size_t *saida,
    size_t *qtd
) {
    estado[u] = 1;

    size_t n = g->quantidade_vertices;

    if (g->representacao == GRAFO_MATRIZ) {
        for (size_t v = 0; v < n; ++v) {
            if (!g->matriz[u * n + v])
                continue;

            if (estado[v] == 1)
                return 0;

            if (estado[v] == 0 &&
                !dfs_topo(g, v, estado, saida, qtd))
                return 0;
        }
    } else {
        for (Adjacente *a = g->vertices[u].lista;
             a;
             a = a->proximo) {
            size_t v = a->destino;

            if (estado[v] == 1)
                return 0;

            if (estado[v] == 0 &&
                !dfs_topo(g, v, estado, saida, qtd))
                return 0;
        }
    }

    estado[u] = 2;
    saida[(*qtd)++] = u;

    return 1;
}

int grafo_tempos_mais_cedo(
    const Grafo *g,
    int *inicio_mais_cedo,
    int *termino_mais_cedo,
    int *duracao_projeto
) {
    if (!g || !inicio_mais_cedo || !termino_mais_cedo || !duracao_projeto) return 0;
    if (!g->direcionado || g->quantidade_vertices == 0) return 0;

    size_t *ordem = NULL;
    size_t tamanho = 0;

    /* A ordenacao topologica tambem confirma que o grafo nao tem ciclos. */
    if (!grafo_ordenacao_topologica_kahn(g, &ordem, &tamanho)) return 0;

    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        if (g->vertices[i].duracao < 0) {
            free(ordem);
            return 0;
        }
        inicio_mais_cedo[i] = 0;
        termino_mais_cedo[i] = 0;
    }

    int maior_termino = 0;

    for (size_t i = 0; i < tamanho; ++i) {
        size_t u = ordem[i];
        int duracao = g->vertices[u].duracao;

        if (duracao > INT_MAX - inicio_mais_cedo[u]) {
            free(ordem);
            return 0;
        }

        termino_mais_cedo[u] = inicio_mais_cedo[u] + duracao;
        if (termino_mais_cedo[u] > maior_termino) {
            maior_termino = termino_mais_cedo[u];
        }

                if (g->representacao == GRAFO_MATRIZ) {
            size_t n = g->quantidade_vertices;

            for (size_t v = 0; v < n; ++v) {
                if (g->matriz[u * n + v] &&
                    termino_mais_cedo[u] > inicio_mais_cedo[v]) {
                    inicio_mais_cedo[v] = termino_mais_cedo[u];
                }
            }
        } else {
            for (Adjacente *a = g->vertices[u].lista;
                 a;
                 a = a->proximo) {
                size_t v = a->destino;

                if (termino_mais_cedo[u] > inicio_mais_cedo[v]) {
                    inicio_mais_cedo[v] = termino_mais_cedo[u];
                }
            }
        }
    }

    free(ordem);
    *duracao_projeto = maior_termino;
    return 1;
}


int grafo_tempos_mais_tarde(
    const Grafo *g,
    int *inicio_mais_tarde,
    int *termino_mais_tarde,
    int duracao_projeto
) {
    if (!g || !inicio_mais_tarde || !termino_mais_tarde) return 0;
    if (!g->direcionado || g->quantidade_vertices == 0) return 0;
    if (duracao_projeto < 0) return 0;

    size_t *ordem = NULL;
    size_t tamanho = 0;

    /* A ordenacao topologica valida que o grafo nao possui ciclos. */
    if (!grafo_ordenacao_topologica_kahn(g, &ordem, &tamanho)) {
        return 0;
    }

    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        if (g->vertices[i].duracao < 0) {
            free(ordem);
            return 0;
        }

        inicio_mais_tarde[i] = 0;
        termino_mais_tarde[i] = 0;
    }

    /* Inicialmente, todas as tarefas podem terminar no fim do projeto. */
    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        termino_mais_tarde[i] = duracao_projeto;
        inicio_mais_tarde[i] =
            termino_mais_tarde[i] - g->vertices[i].duracao;
    }

    /* Percorre as tarefas na ordem topologica inversa. */
    for (size_t i = tamanho; i > 0; --i) {
        size_t u = ordem[i - 1];
        int menor_inicio_sucessoras = duracao_projeto;
        int possui_sucessora = 0;

               if (g->representacao == GRAFO_MATRIZ) {
            size_t n = g->quantidade_vertices;

            for (size_t v = 0; v < n; ++v) {
                if (g->matriz[u * n + v]) {
                    possui_sucessora = 1;

                    if (inicio_mais_tarde[v] < menor_inicio_sucessoras) {
                        menor_inicio_sucessoras = inicio_mais_tarde[v];
                    }
                }
            }
        } else {
            for (Adjacente *a = g->vertices[u].lista;
                 a;
                 a = a->proximo) {
                size_t v = a->destino;
                possui_sucessora = 1;

                if (inicio_mais_tarde[v] < menor_inicio_sucessoras) {
                    menor_inicio_sucessoras = inicio_mais_tarde[v];
                }
            }
        }

        if (possui_sucessora) {
            termino_mais_tarde[u] = menor_inicio_sucessoras;
            inicio_mais_tarde[u] =
                termino_mais_tarde[u] - g->vertices[u].duracao;
        }
    }

    free(ordem);
    return 1;
}


int grafo_calcular_folgas(
    const Grafo *g,
    const int *inicio_mais_cedo,
    const int *inicio_mais_tarde,
    int **folgas
) {
    if (!g || !inicio_mais_cedo || !inicio_mais_tarde || !folgas) {
        return 0;
    }

    if (g->quantidade_vertices == 0) {
        return 0;
    }

    size_t n = g->quantidade_vertices;
    int *resultado = malloc(n * sizeof(int));

    if (!resultado) {
        return 0;
    }

    for (size_t i = 0; i < n; ++i) {
        resultado[i] = inicio_mais_tarde[i] - inicio_mais_cedo[i];

        if (resultado[i] < 0) {
            free(resultado);
            return 0;
        }
    }

    *folgas = resultado;
    return 1;
}

int grafo_identificar_caminho_critico(
    const Grafo *g,
    const int *folgas,
    int **eh_critica
) {
    if (!g || !folgas || !eh_critica) {
        return 0;
    }

    if (g->quantidade_vertices == 0) {
        return 0;
    }

    size_t n = g->quantidade_vertices;

    int *resultado = malloc(n * sizeof(int));

    if (!resultado) {
        return 0;
    }

    for (size_t i = 0; i < n; ++i) {
        if (folgas[i] < 0) {
            free(resultado);
            return 0;
        }

        resultado[i] = (folgas[i] == 0) ? 1 : 0;
    }

    *eh_critica = resultado;

    return 1;
}

static void reconstruir_caminhos_criticos(
    const Grafo *g,
    size_t atual,
    const int *inicio_mais_cedo,
    const int *termino_mais_cedo,
    const int *eh_critica,
    int duracao_projeto,
    size_t *caminho,
    size_t profundidade,
    size_t *quantidade_caminhos
) {
    caminho[profundidade] = atual;

    int possui_sucessora_critica = 0;

        size_t n = g->quantidade_vertices;

    for (size_t sucessora = 0; sucessora < n; ++sucessora) {
        int adjacente = 0;

        if (g->representacao == GRAFO_MATRIZ) {
            adjacente = g->matriz[atual * n + sucessora];
        } else {
            for (Adjacente *a = g->vertices[atual].lista;
                 a;
                 a = a->proximo) {
                if (a->destino == sucessora) {
                    adjacente = 1;
                    break;
                }
            }
        }

        if (adjacente &&
            eh_critica[sucessora] &&
            inicio_mais_cedo[sucessora] == termino_mais_cedo[atual]) {

            possui_sucessora_critica = 1;

            reconstruir_caminhos_criticos(
                g,
                sucessora,
                inicio_mais_cedo,
                termino_mais_cedo,
                eh_critica,
                duracao_projeto,
                caminho,
                profundidade + 1,
                quantidade_caminhos
            );
        }
    }

    if (!possui_sucessora_critica &&
        termino_mais_cedo[atual] == duracao_projeto) {

        printf("Caminho critico %zu: ", *quantidade_caminhos + 1);

        for (size_t i = 0; i <= profundidade; ++i) {
            printf("%s", g->vertices[caminho[i]].rotulo);

            if (i < profundidade) {
                printf(" -> ");
            }
        }

        printf("\n");
        (*quantidade_caminhos)++;
    }
}


int grafo_imprimir_caminhos_criticos(
    const Grafo *g,
    const int *inicio_mais_cedo,
    const int *termino_mais_cedo,
    const int *eh_critica,
    int duracao_projeto
) {
    if (!g || !inicio_mais_cedo || !termino_mais_cedo ||
        !eh_critica || !g->direcionado ||
        g->quantidade_vertices == 0 || duracao_projeto < 0) {
        return 0;
    }

    size_t n = g->quantidade_vertices;
    size_t *caminho = malloc(n * sizeof(size_t));

    if (!caminho) {
        return 0;
    }

    size_t quantidade_caminhos = 0;

    for (size_t i = 0; i < n; ++i) {
        if (!eh_critica[i] || inicio_mais_cedo[i] != 0) {
            continue;
        }

        int possui_predecessora_critica = 0;

        for (size_t u = 0; u < n; ++u) {
            int adjacente = 0;

            if (g->representacao == GRAFO_MATRIZ) {
                adjacente = g->matriz[u * n + i];
            } else {
                for (Adjacente *a = g->vertices[u].lista;
                     a;
                     a = a->proximo) {
                    if (a->destino == i) {
                        adjacente = 1;
                        break;
                    }
                }
            }

            if (adjacente &&
                eh_critica[u] &&
                termino_mais_cedo[u] == inicio_mais_cedo[i]) {
                possui_predecessora_critica = 1;
                break;
            }
        }
        if (!possui_predecessora_critica) {
            reconstruir_caminhos_criticos(
                g,
                i,
                inicio_mais_cedo,
                termino_mais_cedo,
                eh_critica,
                duracao_projeto,
                caminho,
                0,
                &quantidade_caminhos
            );
        }
    }

    free(caminho);

    if (quantidade_caminhos == 0) {
        printf("Nenhum caminho critico completo foi encontrado.\n");
        return 0;
    }

    return 1;
}

int grafo_ordenacao_topologica_dfs(const Grafo *g, size_t **ordem, size_t *tamanho) {
    if (!g || !ordem || !tamanho) return 0;
    *ordem = NULL; *tamanho = 0;
    if (!g->direcionado) return 0;

    int *estado = (int *)calloc(g->quantidade_vertices, sizeof(int));
    size_t *saida = (size_t *)malloc(g->quantidade_vertices * sizeof(size_t));
    if ((!estado && g->quantidade_vertices) || (!saida && g->quantidade_vertices)) {
        free(estado); free(saida); return 0;
    }

    size_t qtd = 0;
    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        if (estado[i] == 0 && !dfs_topo(g, i, estado, saida, &qtd)) {
            free(estado); free(saida); return 0;
        }
    }
    for (size_t i = 0; i < qtd / 2; ++i) {
        size_t tmp = saida[i]; saida[i] = saida[qtd - 1 - i]; saida[qtd - 1 - i] = tmp;
    }
    free(estado);
    *ordem = saida; *tamanho = qtd;
    return 1;
}

int grafo_possui_ciclo(const Grafo *g) {
    if (!g || !g->direcionado) return 0;
    size_t *ordem = NULL, tamanho = 0;
    int ok = grafo_ordenacao_topologica_kahn(g, &ordem, &tamanho);
    free(ordem);
    return !ok;
}

static void tarjan_ap(
    const Grafo *g,
    size_t u,
    int *visitado,
    int *disc,
    int *low,
    int *pai,
    int *eh_ap,
    int *tempo
) {
    size_t n = g->quantidade_vertices;

    visitado[u] = 1;
    disc[u] = low[u] = ++(*tempo);

    int filhos = 0;

    for (size_t v = 0; v < n; ++v) {
        int adjacente = 0;

        if (g->representacao == GRAFO_MATRIZ) {
            adjacente = g->matriz[u * n + v];
        } else {
            for (Adjacente *a = g->vertices[u].lista;
                 a;
                 a = a->proximo) {
                if (a->destino == v) {
                    adjacente = 1;
                    break;
                }
            }
        }

        if (!adjacente) {
            continue;
        }

        if (!visitado[v]) {
            pai[v] = (int)u;
            filhos++;

            tarjan_ap(
                g, v, visitado, disc, low,
                pai, eh_ap, tempo
            );

            if (low[v] < low[u]) {
                low[u] = low[v];
            }

            if (pai[u] == -1 && filhos > 1) {
                eh_ap[u] = 1;
            }

            if (pai[u] != -1 && low[v] >= disc[u]) {
                eh_ap[u] = 1;
            }
        } else if ((int)v != pai[u] && disc[v] < low[u]) {
            low[u] = disc[v];
        }
    }
}

int grafo_vertices_articulacao(const Grafo *g, int **eh_articulacao) {
    if (!g || !eh_articulacao || g->direcionado) return 0;
    *eh_articulacao = (int *)calloc(g->quantidade_vertices, sizeof(int));
    if (!*eh_articulacao && g->quantidade_vertices) return 0;

    int *visitado = (int *)calloc(g->quantidade_vertices, sizeof(int));
    int *disc = (int *)calloc(g->quantidade_vertices, sizeof(int));
    int *low = (int *)calloc(g->quantidade_vertices, sizeof(int));
    int *pai = (int *)malloc(g->quantidade_vertices * sizeof(int));
    if ((!visitado && g->quantidade_vertices) || (!disc && g->quantidade_vertices) || (!low && g->quantidade_vertices) || (!pai && g->quantidade_vertices)) {
        free(*eh_articulacao); free(visitado); free(disc); free(low); free(pai); *eh_articulacao = NULL; return 0;
    }
    for (size_t i = 0; i < g->quantidade_vertices; ++i) pai[i] = -1;
    int tempo = 0;
    for (size_t i = 0; i < g->quantidade_vertices; ++i) if (!visitado[i]) tarjan_ap(g, i, visitado, disc, low, pai, *eh_articulacao, &tempo);
    free(visitado); free(disc); free(low); free(pai);
    return 1;
}

static void tarjan_bridge(
    const Grafo *g,
    size_t u,
    int *visitado,
    int *disc,
    int *low,
    int *pai,
    int *eh_ponte,
    int *tempo
) {
    size_t n = g->quantidade_vertices;

    visitado[u] = 1;
    disc[u] = low[u] = ++(*tempo);

    for (size_t v = 0; v < n; ++v) {
        int adjacente = 0;

        if (g->representacao == GRAFO_MATRIZ) {
            adjacente = g->matriz[u * n + v];
        } else {
            for (Adjacente *a = g->vertices[u].lista;
                 a;
                 a = a->proximo) {
                if (a->destino == v) {
                    adjacente = 1;
                    break;
                }
            }
        }

        if (!adjacente) {
            continue;
        }

        if (!visitado[v]) {
            pai[v] = (int)u;

            tarjan_bridge(
                g, v, visitado, disc, low,
                pai, eh_ponte, tempo
            );

            if (low[v] < low[u]) {
                low[u] = low[v];
            }

            if (low[v] > disc[u]) {
                eh_ponte[u * n + v] = 1;
                eh_ponte[v * n + u] = 1;
            }
        } else if ((int)v != pai[u] && disc[v] < low[u]) {
            low[u] = disc[v];
        }
    }
}

int grafo_pontes(const Grafo *g, int **eh_ponte) {
    if (!g || !eh_ponte || g->direcionado) return 0;
    size_t n = g->quantidade_vertices;
    *eh_ponte = (int *)calloc(n * n, sizeof(int));
    if (!*eh_ponte && n) return 0;
    int *visitado = (int *)calloc(n, sizeof(int));
    int *disc = (int *)calloc(n, sizeof(int));
    int *low = (int *)calloc(n, sizeof(int));
    int *pai = (int *)malloc(n * sizeof(int));
    if ((!visitado && n) || (!disc && n) || (!low && n) || (!pai && n)) {
        free(*eh_ponte); free(visitado); free(disc); free(low); free(pai); *eh_ponte = NULL; return 0;
    }
    for (size_t i = 0; i < n; ++i) pai[i] = -1;
    int tempo = 0;
    for (size_t i = 0; i < n; ++i) if (!visitado[i]) tarjan_bridge(g, i, visitado, disc, low, pai, *eh_ponte, &tempo);
    free(visitado); free(disc); free(low); free(pai);
    return 1;
}

int grafo_verifica_formula_euler(const Grafo *g, long long *faces) {
    if (!g || !faces || g->direcionado || g->quantidade_vertices == 0) return 0;
    if (!grafo_conexo_nao_direcionado(g)) return 0;

    long long v = (long long)g->quantidade_vertices;
    long long e = (long long)g->quantidade_arestas;
    *faces = e - v + 2;

    /* Para grafos simples planares conexos com V >= 3, E <= 3V-6 e F >= 1
       sao condicoes necessarias. Elas nao constituem um algoritmo completo
       de reconhecimento de planaridade. */
    if (v >= 3 && e > 3 * v - 6) return 0;
    return *faces >= 1;
}

int grafo_coloracao_gulosa(
    const Grafo *g,
    int **cores,
    int *quantidade_cores
) {
    if (!g || !cores || !quantidade_cores) return 0;

    *cores = NULL;
    *quantidade_cores = 0;

    size_t n = g->quantidade_vertices;

    /* Rejeita grafos com laco. */
    for (size_t i = 0; i < n; ++i) {
        int tem_laco = 0;

        if (g->representacao == GRAFO_MATRIZ) {
            tem_laco = g->matriz[i * n + i];
        } else {
            for (Adjacente *a = g->vertices[i].lista;
                 a;
                 a = a->proximo) {
                if (a->destino == i) {
                    tem_laco = 1;
                    break;
                }
            }
        }

        if (tem_laco) return 0;
    }

    *cores = (int *)malloc(n * sizeof(int));
    if (!*cores && n) return 0;

    for (size_t i = 0; i < n; ++i)
        (*cores)[i] = -1;

    int maior = -1;

    for (size_t u = 0; u < n; ++u) {
        int *usada = (int *)calloc(n + 1, sizeof(int));

        if (!usada) {
            free(*cores);
            *cores = NULL;
            return 0;
        }

        if (g->representacao == GRAFO_MATRIZ) {
            for (size_t v = 0; v < n; ++v) {
                int adjacente =
                    g->matriz[u * n + v] ||
                    g->matriz[v * n + u];

                if (adjacente && (*cores)[v] >= 0)
                    usada[(*cores)[v]] = 1;
            }
        } else {
            for (size_t v = 0; v < n; ++v) {
                int adjacente = 0;

                for (Adjacente *a = g->vertices[u].lista;
                     a;
                     a = a->proximo) {
                    if (a->destino == v) {
                        adjacente = 1;
                        break;
                    }
                }

                if (!adjacente) {
                    for (Adjacente *a = g->vertices[v].lista;
                         a;
                         a = a->proximo) {
                        if (a->destino == u) {
                            adjacente = 1;
                            break;
                        }
                    }
                }

                if (adjacente && (*cores)[v] >= 0)
                    usada[(*cores)[v]] = 1;
            }
        }

        int cor = 0;

        while (cor <= (int)n && usada[cor])
            ++cor;

        (*cores)[u] = cor;

        if (cor > maior)
            maior = cor;

        free(usada);
    }

    *quantidade_cores = maior + 1;

    return 1;
}


/* Verifica se uma cor pode ser atribuida ao vertice. */
static int cor_valida(
    const Grafo *g,
    const int *cores,
    size_t vertice,
    int cor
) {
    size_t n = g->quantidade_vertices;

    for (size_t v = 0; v < n; ++v) {
        int adjacente;

        if (g->representacao == GRAFO_MATRIZ) {
            adjacente =
                g->matriz[vertice * n + v] ||
                g->matriz[v * n + vertice];
        } else {
            adjacente = 0;

            for (Adjacente *a = g->vertices[vertice].lista;
                 a;
                 a = a->proximo) {
                if (a->destino == v) {
                    adjacente = 1;
                    break;
                }
            }

            if (!adjacente) {
                for (Adjacente *a = g->vertices[v].lista;
                     a;
                     a = a->proximo) {
                    if (a->destino == vertice) {
                        adjacente = 1;
                        break;
                    }
                }
            }
        }

        if (adjacente && cores[v] == cor)
            return 0;
    }

    return 1;
}

/* Backtracking com quebra de simetria de cores. */
static int colorir_backtracking(
    const Grafo *g,
    int *cores,
    size_t vertice,
    int k
) {
    size_t n = g->quantidade_vertices;

    if (vertice == n)
        return 1;

    /*
     * So permite utilizar uma cor nova por vez.
     * Isso evita testar permutacoes equivalentes.
     */
    int maior_cor = -1;

    for (size_t i = 0; i < vertice; ++i) {
        if (cores[i] > maior_cor)
            maior_cor = cores[i];
    }

    int limite = maior_cor + 1;

    if (limite >= k)
        limite = k - 1;

    for (int cor = 0; cor <= limite; ++cor) {
        if (cor_valida(g, cores, vertice, cor)) {
            cores[vertice] = cor;

            if (colorir_backtracking(g, cores, vertice + 1, k))
                return 1;

            cores[vertice] = -1;
        }
    }

    return 0;
}

/* Encontra o menor numero de cores por backtracking. */
int grafo_coloracao_exata(
    const Grafo *g,
    int **cores,
    int *quantidade_cores
) {
    if (!g || !cores || !quantidade_cores)
        return 0;

    *cores = NULL;
    *quantidade_cores = 0;

    size_t n = g->quantidade_vertices;

    if (n == 0)
        return 1;

    int *resultado = malloc(n * sizeof(int));

    if (!resultado)
        return 0;

    for (size_t i = 0; i < n; ++i)
        resultado[i] = -1;

    for (int k = 1; k <= (int)n; ++k) {
        for (size_t i = 0; i < n; ++i)
            resultado[i] = -1;

        if (colorir_backtracking(g, resultado, 0, k)) {
            *cores = resultado;
            *quantidade_cores = k;
            return 1;
        }
    }

    free(resultado);
    return 0;
}

int grafo_carregar_dataset(const char *caminho, Grafo *g) {
    if (!caminho || !g) return 0;
    FILE *arquivo = fopen(caminho, "r");
    if (!arquivo) return 0;

    char linha[256];
    int sucesso = 1;
    while (fgets(linha, sizeof(linha), arquivo)) {
        if (linha[0] == '#' || linha[0] == '\n' || linha[0] == '\r') continue;
        char tipo[16], a[ROTULO_MAX + 1], b[ROTULO_MAX + 1];
        int duracao = 0;
        int lidos = sscanf(linha, "%15s %63s %63s %d", tipo, a, b, &duracao);
        if (lidos < 2) continue;

        if (strcmp(tipo, "TAREFA") == 0 && lidos >= 3) {
            if (!grafo_definir_duracao(g, a, atoi(b))) sucesso = 0;
        } else if (strcmp(tipo, "ARESTA") == 0 && lidos >= 3) {
            if (!grafo_adicionar_aresta(g, a, b)) sucesso = 0;
        } else {
            sucesso = 0;
        }
    }
    fclose(arquivo);
    return sucesso;
}

int grafo_carregar_dataset_ponderado(const char *caminho, Grafo *g) {
    if (!caminho || !g) return 0;

    FILE *arquivo = fopen(caminho, "r");
    if (!arquivo) return 0;

    Grafo temporario;

    if (!grafo_inicializar(&temporario, 0)) {
        fclose(arquivo);
        return 0;
    }

    char linha[512];
    int sucesso = 1;
    int direcionamento_lido = 0;

    while (fgets(linha, sizeof(linha), arquivo)) {
        size_t tamanho = strlen(linha);

        /* Rejeita linhas que ultrapassam o limite do buffer. */
        if (tamanho == sizeof(linha) - 1 &&
            linha[tamanho - 1] != '\n') {
            sucesso = 0;
            break;
        }

        /* Remove comentarios, inclusive no final da linha. */
        char *comentario = strchr(linha, '#');
        if (comentario) *comentario = '\0';

        char *tokens[5];
        int quantidade = 0;

        char *token = strtok(linha, " \t\r\n");

        while (token && quantidade < 5) {
            tokens[quantidade++] = token;
            token = strtok(NULL, " \t\r\n");
        }

        /* Ignora linhas vazias ou somente com comentarios. */
        if (quantidade == 0) continue;

        /* Qualquer registro precisa ter a direcao declarada antes. */
        if (!direcionamento_lido) {
            if (quantidade != 2 ||
                strcmp(tokens[0], "DIRECIONADO") != 0) {
                sucesso = 0;
                break;
            }

            errno = 0;
            char *fim;
            long valor = strtol(tokens[1], &fim, 10);

            if (errno == ERANGE || fim == tokens[1] ||
                *fim != '\0' || (valor != 0 && valor != 1)) {
                sucesso = 0;
                break;
            }

            temporario.direcionado = (int)valor;
            direcionamento_lido = 1;
            continue;
        }

        if (strcmp(tokens[0], "DIRECIONADO") == 0) {
            /* A direcao deve ser declarada somente uma vez. */
            sucesso = 0;
            break;
        }

        if (strcmp(tokens[0], "VERTICE") == 0) {
            if (quantidade != 2 ||
                strlen(tokens[1]) > ROTULO_MAX ||
                grafo_indice_vertice(&temporario, tokens[1]) >= 0 ||
                !grafo_adicionar_vertice(&temporario, tokens[1])) {
                sucesso = 0;
                break;
            }
        } else if (strcmp(tokens[0], "ARESTA") == 0) {
            if (quantidade != 4) {
                sucesso = 0;
                break;
            }

            int u = grafo_indice_vertice(&temporario, tokens[1]);
            int v = grafo_indice_vertice(&temporario, tokens[2]);

            /* As extremidades precisam ter sido declaradas. */
            if (u < 0 || v < 0) {
                sucesso = 0;
                break;
            }

            errno = 0;
            char *fim;
            long peso = strtol(tokens[3], &fim, 10);

            if (errno == ERANGE || fim == tokens[3] ||
                *fim != '\0' || peso < INT_MIN || peso > INT_MAX) {
                sucesso = 0;
                break;
            }

            size_t n = temporario.quantidade_vertices;
            size_t uv = (size_t)u * n + (size_t)v;
            size_t vu = (size_t)v * n + (size_t)u;

            /* Não permite declarar a mesma aresta duas vezes. */
            if (temporario.matriz[uv] ||
                (!temporario.direcionado && temporario.matriz[vu])) {
                sucesso = 0;
                break;
            }

            if (!grafo_adicionar_aresta_com_peso(
                    &temporario,
                    tokens[1],
                    tokens[2],
                    (int)peso)) {
                sucesso = 0;
                break;
            }
        } else {
            /* Tipo de registro desconhecido. */
            sucesso = 0;
            break;
        }
    }

    if (ferror(arquivo)) sucesso = 0;

    if (fclose(arquivo) != 0) sucesso = 0;

    /* Um arquivo válido precisa declarar a direcao e vertices. */
    if (!direcionamento_lido ||
        temporario.quantidade_vertices == 0) {
        sucesso = 0;
    }

    if (!sucesso) {
        grafo_liberar(&temporario);
        return 0;
    }

    /* Substitui o grafo original somente após validar tudo. */
    grafo_liberar(g);
    *g = temporario;

    return 1;
}

void grafo_imprimir_ordem(const Grafo *g, const size_t *ordem, size_t tamanho) {
    if (!g || !ordem) return;
    for (size_t i = 0; i < tamanho; ++i) {
        if (i) printf(" -> ");
        printf("%s", g->vertices[ordem[i]].rotulo);
    }
    printf("\n");
}

void grafo_imprimir_cores(const Grafo *g, const int *cores) {
    if (!g || !cores) return;
    for (size_t i = 0; i < g->quantidade_vertices; ++i) {
        printf("  %s -> cor %d\n", g->vertices[i].rotulo, cores[i] + 1);
    }
}

static int ler_id_dataset(FILE *arquivo, size_t *id) {
   char token[65];
    if (!arquivo || !id) {
        return -1;
    }

    int resultado = fscanf(arquivo, "%64s", token);

    if (resultado == EOF) {
        return ferror(arquivo) ? -1 : 0;
    }

    if (resultado != 1) {
        return -1;
    }

    if (strlen(token) > 63) {
    return -1;
}

    /* Identificadores devem conter somente digitos. */
    for (size_t i = 0; token[i] != '\0'; ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return -1;
        }
    }

    errno = 0;
    char *fim;
    unsigned long long valor = strtoull(token, &fim, 10);

    if (errno == ERANGE || *fim != '\0' ||
        valor > SIZE_MAX) {
        return -1;
    }

    *id = (size_t)valor;
    return 1;
}

int grafo_carregar_dataset_arestas(const char *caminho, Grafo *g) {
    if (!caminho || !g ||
        g->direcionado ||
        g->quantidade_vertices != 0 ||
        g->quantidade_arestas != 0) {
        return 0;
    }

    FILE *arquivo = fopen(caminho, "r");
    if (!arquivo) {
        return 0;
    }

    size_t origem, destino;
    size_t maior_id = 0;
    int encontrou_aresta = 0;

    while (1) {
        int leitura_origem = ler_id_dataset(arquivo, &origem);

        if (leitura_origem == 0) {
            break;
        }

        if (leitura_origem < 0) {
            fclose(arquivo);
            return 0;
        }

        int leitura_destino = ler_id_dataset(arquivo, &destino);

        if (leitura_destino != 1) {
            fclose(arquivo);
            return 0;
        }

        if (origem > maior_id) maior_id = origem;
        if (destino > maior_id) maior_id = destino;

        encontrou_aresta = 1;
    }

    if (!encontrou_aresta ||
        maior_id == SIZE_MAX ||
        maior_id >= (size_t)1000000) {
        fclose(arquivo);
        return 0;
    }

    if (fseek(arquivo, 0, SEEK_SET) != 0) {
        fclose(arquivo);
        return 0;
    }

    Grafo temporario;

    if (!grafo_inicializar_com_representacao(
            &temporario, 0, g->representacao)) {
        fclose(arquivo);
        return 0;
    }

    size_t quantidade = maior_id + 1;

    if (g->representacao != GRAFO_LISTA &&
        quantidade > 4096) {
        grafo_liberar(&temporario);
        fclose(arquivo);
        return 0;
}

    for (size_t i = 0; i < quantidade; i++) {
        char rotulo[ROTULO_MAX + 1];
        snprintf(rotulo, sizeof(rotulo), "%zu", i);

        if (!grafo_adicionar_vertice(&temporario, rotulo)) {
            grafo_liberar(&temporario);
            fclose(arquivo);
            return 0;
        }
    }

    while (1) {
        int leitura_origem = ler_id_dataset(arquivo, &origem);

        if (leitura_origem == 0) {
            break;
        }

        if (leitura_origem < 0 ||
            ler_id_dataset(arquivo, &destino) != 1) {
            grafo_liberar(&temporario);
            fclose(arquivo);
            return 0;
        }

        char rotulo_origem[ROTULO_MAX + 1];
        char rotulo_destino[ROTULO_MAX + 1];

        snprintf(rotulo_origem, sizeof(rotulo_origem),
                 "%zu", origem);
        snprintf(rotulo_destino, sizeof(rotulo_destino),
                 "%zu", destino);

        if (!grafo_adicionar_aresta_com_peso(
                &temporario, rotulo_origem, rotulo_destino, 1)) {
            grafo_liberar(&temporario);
            fclose(arquivo);
            return 0;
        }
    }

    if (fclose(arquivo) != 0) {
        grafo_liberar(&temporario);
        return 0;
    }

    grafo_liberar(g);
    *g = temporario;

    return 1;
}

size_t grafo_estimar_memoria(const Grafo *g) {
    if (!g) {
        return 0;
    }

    size_t memoria = sizeof(Grafo);

    memoria += g->capacidade_vertices * sizeof(Vertice);

    if (g->representacao != GRAFO_MATRIZ) {
        for (size_t i = 0; i < g->quantidade_vertices; i++) {
            Adjacente *atual = g->vertices[i].lista;

            while (atual) {
                memoria += sizeof(Adjacente);
                atual = atual->proximo;
            }
        }
    }

    if (g->representacao != GRAFO_LISTA &&
        g->matriz && g->matriz_pesos) {

        if (g->quantidade_vertices > 0 &&
            g->quantidade_vertices >
            (size_t)-1 / g->quantidade_vertices) {
            return 0;
        }

        size_t posicoes =
            g->quantidade_vertices * g->quantidade_vertices;

        if (posicoes > (size_t)-1 / (2 * sizeof(int))) {
            return 0;
        }

        memoria += 2 * posicoes * sizeof(int);
    }

    return memoria;
}
