
#include <stdio.h>
#include "grafo.h"
#include <time.h>
#include <stdlib.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static double obter_tempo_ms(void) {
    static LARGE_INTEGER frequencia;
    static int inicializada = 0;

    LARGE_INTEGER contador;

    if (!inicializada) {
        QueryPerformanceFrequency(&frequencia);
        inicializada = 1;
    }

    QueryPerformanceCounter(&contador);

    return (double)contador.QuadPart * 1000.0 /
           (double)frequencia.QuadPart;
}

static int medir_algoritmos(
    const Grafo *g,
    FILE *csv,
    const char *representacao,
    size_t memoria
) {
    const int repeticoes = 100;

    double inicio, fim;
    double tempo_total;

    size_t *ordem = NULL;
    size_t tamanho = 0;

    printf("\n--- Medicao de desempenho ---\n");

    /* BFS */
    tempo_total = 0.0;

    for (int i = 0; i < repeticoes; i++) {
        inicio = obter_tempo_ms();

        int sucesso = grafo_bfs(g, "0", &ordem, &tamanho);

        fim = obter_tempo_ms();

        if (!sucesso) {
            free(ordem);
            return 0;
        }

        tempo_total += fim - inicio;

        free(ordem);
        ordem = NULL;
        tamanho = 0;
    }

    printf("BFS: %.3f us (media de %d execucoes)\n",
           (tempo_total / repeticoes) * 1000.0,
           repeticoes);
    fprintf(csv, "%zu;%zu;%s;BFS;%.3f;%zu;%.3f\n",
        g->quantidade_vertices,
        g->quantidade_arestas,
        representacao,
        (tempo_total / repeticoes) * 1000.0,
        memoria,
        (double)memoria / (1024.0 * 1024.0));

    /* DFS */
    tempo_total = 0.0;

    for (int i = 0; i < repeticoes; i++) {
        inicio = obter_tempo_ms();

        int sucesso = grafo_dfs(g, "0", &ordem, &tamanho);

        fim = obter_tempo_ms();

        if (!sucesso) {
            free(ordem);
            return 0;
        }

        tempo_total += fim - inicio;

        free(ordem);
        ordem = NULL;
        tamanho = 0;
    }

    printf("DFS: %.3f us (media de %d execucoes)\n",
           (tempo_total / repeticoes) * 1000.0,
           repeticoes);

        fprintf(csv, "%zu;%zu;%s;DFS;%.3f;%zu;%.3f\n",
        g->quantidade_vertices,
        g->quantidade_arestas,
        representacao,
        (tempo_total / repeticoes) * 1000.0,
        memoria,
        (double)memoria / (1024.0 * 1024.0));

    /* Dijkstra */
    tempo_total = 0.0;

    for (int i = 0; i < repeticoes; i++) {
        long long *distancias = NULL;
        int *predecessores = NULL;

        inicio = obter_tempo_ms();

        int sucesso = grafo_dijkstra(
            g, "0", &distancias, &predecessores
        );

        fim = obter_tempo_ms();

        if (!sucesso) {
            free(distancias);
            free(predecessores);
            return 0;
        }

        tempo_total += fim - inicio;

        free(distancias);
        free(predecessores);
    }

    printf("Dijkstra: %.3f us (media de %d execucoes)\n",
           (tempo_total / repeticoes) * 1000.0,
           repeticoes);

        fprintf(csv, "%zu;%zu;%s;Dijkstra;%.3f;%zu;%.3f\n",
        g->quantidade_vertices,
        g->quantidade_arestas,
        representacao,
        (tempo_total / repeticoes) * 1000.0,
        memoria,
        (double)memoria / (1024.0 * 1024.0));

    return 1;
}


static int carregar_dataset_limitado(
    const char *caminho,
    Grafo *g,
    size_t limite_vertices
) {
    if (!caminho || !g || limite_vertices == 0) {
        return 0;
    }

    FILE *arquivo = fopen(caminho, "r");
    if (!arquivo) {
        return 0;
    }

    /* Cria os vértices de 0 até limite_vertices - 1. */
    for (size_t i = 0; i < limite_vertices; i++) {
        char rotulo[ROTULO_MAX + 1];
        snprintf(rotulo, sizeof(rotulo), "%zu", i);

        if (!grafo_adicionar_vertice(g, rotulo)) {
            fclose(arquivo);
            return 0;
        }
    }

    /* Carrega somente as arestas entre os vértices selecionados. */
    size_t origem, destino;
    int resultado;

    while ((resultado = fscanf(
                arquivo, "%zu %zu", &origem, &destino
            )) == 2) {

        if (origem < limite_vertices &&
            destino < limite_vertices) {

            char rotulo_origem[ROTULO_MAX + 1];
            char rotulo_destino[ROTULO_MAX + 1];

            snprintf(rotulo_origem, sizeof(rotulo_origem),
                     "%zu", origem);
            snprintf(rotulo_destino, sizeof(rotulo_destino),
                     "%zu", destino);

            if (!grafo_adicionar_aresta_com_peso(
                    g, rotulo_origem, rotulo_destino, 1)) {
                fclose(arquivo);
                return 0;
            }
        }
    }

    fclose(arquivo);
    return resultado == EOF;
}

static int testar_representacao(
    GrafoRepresentacao representacao,
    const char *nome,
    size_t limite_vertices,
    FILE *csv
) {
    Grafo g;

    if (!grafo_inicializar_com_representacao(
            &g, 0, representacao)) {
        printf("Erro ao inicializar: %s\n", nome);
        return 0;
    }

    printf("\n====================================\n");
    printf("Representacao: %s\n", nome);
    printf("Limite de vertices: %zu\n", limite_vertices);
    printf("====================================\n");

    if (!carregar_dataset_limitado(
            "data/facebook_combined.txt",
            &g,
            limite_vertices)) {
        printf("Erro ao carregar dataset.\n");
        grafo_liberar(&g);
        return 0;
    }

    printf("Vertices: %zu\n", g.quantidade_vertices);
    printf("Arestas: %zu\n", g.quantidade_arestas);

    size_t memoria = grafo_estimar_memoria(&g);

    printf("Memoria estimada: %zu bytes\n", memoria);
    printf("Memoria estimada: %.2f MiB\n",
           (double)memoria / (1024.0 * 1024.0));

    int sucesso =
        g.quantidade_vertices == limite_vertices;

    if (limite_vertices == 4039 &&
        g.quantidade_arestas != 88234) {
        sucesso = 0;
    }
    if (sucesso && !medir_algoritmos(&g, csv, nome, memoria)) {
        printf("Erro ao executar os algoritmos.\n");
        sucesso = 0;
    }

    grafo_liberar(&g);

    if (!sucesso) {
        printf("Teste reprovado: %s\n", nome);
        return 0;
    }

    printf("Teste aprovado: %s\n", nome);
    return 1;

}


int main(void) {
    FILE *csv = fopen("resultados_rf03.csv", "w");

    if (!csv) {
        printf("Erro ao criar arquivo CSV.\n");
        return 1;
    }

    fprintf(csv,
        "vertices;arestas;representacao;algoritmo;"
        "tempo_medio_us;memoria_bytes;memoria_mib\n");

    const size_t tamanhos[] = {
        100, 500, 1000, 4039
    };

    size_t quantidade_tamanhos =
        sizeof(tamanhos) / sizeof(tamanhos[0]);

    for (size_t i = 0; i < quantidade_tamanhos; i++) {
        size_t limite = tamanhos[i];

        printf("\n\n########## EXPERIMENTO: %zu VERTICES ##########\n",
               limite);

        if (!testar_representacao(
                GRAFO_LISTA,
                "Lista de adjacencia",
                limite,
                csv)) {
            fclose(csv);
            return 1;
        }

        if (!testar_representacao(
                GRAFO_MATRIZ,
                "Matriz de adjacencia",
                limite,
                csv)) {
            fclose(csv);
            return 1;
        }
    }

    fclose(csv);

    printf("\nTodos os experimentos foram concluidos!\n");
    printf("Resultados salvos em resultados_rf03.csv\n");

    return 0;
}
