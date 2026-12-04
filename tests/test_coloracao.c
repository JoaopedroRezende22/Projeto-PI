
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "grafo.h"

static double obter_tempo_us(void) {
    static LARGE_INTEGER frequencia;
    static int inicializada = 0;
    LARGE_INTEGER contador;

    if (!inicializada) {
        QueryPerformanceFrequency(&frequencia);
        inicializada = 1;
    }

    QueryPerformanceCounter(&contador);

    return (double)contador.QuadPart * 1000000.0 /
           (double)frequencia.QuadPart;
}

static int adicionar_aresta_indice(Grafo *g, int a, int b) {
    char origem[ROTULO_MAX + 1];
    char destino[ROTULO_MAX + 1];

    snprintf(origem, sizeof(origem), "V%d", a);
    snprintf(destino, sizeof(destino), "V%d", b);

    return grafo_adicionar_aresta(g, origem, destino);
}

static int criar_grafo(
    Grafo *g,
    int n,
    const char *tipo,
    GrafoRepresentacao representacao
) {
    if (!grafo_inicializar_com_representacao(
            g, 0, representacao
        ))
        return 0;

    char rotulo[ROTULO_MAX + 1];

    for (int i = 0; i < n; i++) {
        snprintf(rotulo, sizeof(rotulo), "V%d", i);

        if (!grafo_adicionar_vertice(g, rotulo))
            goto falha;
    }

    if (strcmp(tipo, "Caminho") == 0 ||
        strcmp(tipo, "Ciclo") == 0) {

        for (int i = 0; i < n - 1; i++) {
            if (!adicionar_aresta_indice(g, i, i + 1))
                goto falha;
        }

        if (strcmp(tipo, "Ciclo") == 0) {
            if (!adicionar_aresta_indice(g, n - 1, 0))
                goto falha;
        }

    } else if (strcmp(tipo, "Completo") == 0) {

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (!adicionar_aresta_indice(g, i, j))
                    goto falha;
            }
        }

        } else if (strcmp(tipo, "Bipartido") == 0) {

        for (int i = 0; i < n / 2; i++) {
            for (int j = n / 2; j < n; j++) {
                if (!adicionar_aresta_indice(g, i, j))
                    goto falha;
            }
        }

    } else if (strcmp(tipo, "Coroa") == 0 && n == 6) {

        /*
         * Grafo coroa:
         * U1, V1, U2, V2, U3, V3
         *
         * Arestas:
         * U1-V2, U1-V3
         * U2-V1, U2-V3
         * U3-V1, U3-V2
         */

        if (!adicionar_aresta_indice(g, 0, 3)) goto falha;
        if (!adicionar_aresta_indice(g, 0, 5)) goto falha;
        if (!adicionar_aresta_indice(g, 2, 1)) goto falha;
        if (!adicionar_aresta_indice(g, 2, 5)) goto falha;
        if (!adicionar_aresta_indice(g, 4, 1)) goto falha;
        if (!adicionar_aresta_indice(g, 4, 3)) goto falha;

    } else {
        goto falha;
    }

    return 1;

falha:
    grafo_liberar(g);
    return 0;
}


static int medir_coloracao(
    const Grafo *g,
    FILE *csv,
    const char *tipo,
    const char *representacao
) {
    const int repeticoes = 1000;

    double inicio, fim;
    int *cores = NULL;
    int quantidade_cores = 0;

    size_t memoria = grafo_estimar_memoria(g);

    /* Medicao do algoritmo guloso. */
    inicio = obter_tempo_us();

    for (int i = 0; i < repeticoes; i++) {
        int sucesso = grafo_coloracao_gulosa(
            g, &cores, &quantidade_cores
        );

        if (!sucesso) {
            free(cores);
            return 0;
        }

        free(cores);
        cores = NULL;
    }

    fim = obter_tempo_us();

    double media_gulosa = (fim - inicio) / repeticoes;
    int cores_gulosas = quantidade_cores;

    printf("Gulosa: %d cores | %.3f us\n",
           cores_gulosas, media_gulosa);

    fprintf(csv,
        "%zu;%zu;%s;%s;Gulosa;%d;%.3f;%zu;%.3f\n",
        g->quantidade_vertices,
        g->quantidade_arestas,
        tipo,
        representacao,
        cores_gulosas,
        media_gulosa,
        memoria,
        (double)memoria / (1024.0 * 1024.0)
    );

    /* Medicao do algoritmo exato. */
    inicio = obter_tempo_us();

    for (int i = 0; i < repeticoes; i++) {
        int sucesso = grafo_coloracao_exata(
            g, &cores, &quantidade_cores
        );

        if (!sucesso) {
            free(cores);
            return 0;
        }

        free(cores);
        cores = NULL;
    }

    fim = obter_tempo_us();

    double media_exata = (fim - inicio) / repeticoes;
    int cores_exatas = quantidade_cores;

    printf("Exata:  %d cores | %.3f us\n",
           cores_exatas, media_exata);

    fprintf(csv,
        "%zu;%zu;%s;%s;Exata;%d;%.3f;%zu;%.3f\n",
        g->quantidade_vertices,
        g->quantidade_arestas,
        tipo,
        representacao,
        cores_exatas,
        media_exata,
        memoria,
        (double)memoria / (1024.0 * 1024.0)
    );

    return 1;
}

int main(void) {
    const char *tipos[] = {
        "Caminho",
        "Ciclo",
        "Completo",
        "Bipartido",
        "Coroa"
    };

    const int tamanhos[] = {6, 8, 10, 12};

    const GrafoRepresentacao representacoes[] = {
        GRAFO_LISTA,
        GRAFO_MATRIZ
    };

    const char *nomes_representacoes[] = {
        "Lista",
        "Matriz"
    };

    FILE *csv = fopen("resultados_coloracao.csv", "w");

    if (!csv) {
        printf("Erro ao criar CSV.\n");
        return 1;
    }

    fprintf(csv,
        "vertices;arestas;tipo_grafo;representacao;"
        "algoritmo;quantidade_cores;tempo_medio_us;"
        "memoria_bytes;memoria_mib\n"
    );

    printf("=== Comparacao de coloracao ===\n\n");

    for (int r = 0; r < 2; r++) {
            for (int t = 0; t < 5; t++) {
            for (int s = 0; s < (t == 4 ? 1 : 4); s++) {
                Grafo g;

                int n = tamanhos[s];

                if (!criar_grafo(
                        &g, n, tipos[t], representacoes[r]
                    )) {
                    printf("Erro ao criar grafo %s com %d vertices.\n",
                           tipos[t], n);
                    fclose(csv);
                    return 1;
                }

                printf("--- %s | %s | %d vertices ---\n",
                       tipos[t], nomes_representacoes[r], n);

                printf("Arestas: %zu\n", g.quantidade_arestas);

                if (!medir_coloracao(
                        &g,
                        csv,
                        tipos[t],
                        nomes_representacoes[r]
                    )) {
                    printf("Erro durante a medicao.\n");
                    grafo_liberar(&g);
                    fclose(csv);
                    return 1;
                }

                printf("\n");

                grafo_liberar(&g);
            }
        }
    }

    fclose(csv);

    printf("Resultados salvos em resultados_coloracao.csv\n");

    return 0;
}
