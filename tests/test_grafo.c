#include "grafo.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

static void testar_dag(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));
    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "A", "C"));
    assert(grafo_adicionar_aresta(&g, "B", "D"));
    assert(grafo_adicionar_aresta(&g, "C", "D"));

    size_t *ordem = NULL, tamanho = 0;
    assert(grafo_bfs(&g, "A", &ordem, &tamanho));
    assert(tamanho == 4);
    free(ordem);

    ordem = NULL; tamanho = 0;
    assert(grafo_dfs(&g, "A", &ordem, &tamanho));
    assert(tamanho == 4);
    free(ordem);

    ordem = NULL; tamanho = 0;
    assert(grafo_ordenacao_topologica_kahn(&g, &ordem, &tamanho));
    assert(tamanho == 4);
    free(ordem);

    ordem = NULL; tamanho = 0;
    assert(grafo_ordenacao_topologica_dfs(&g, &ordem, &tamanho));
    assert(tamanho == 4);
    free(ordem);

    assert(!grafo_possui_ciclo(&g));
    assert(!digrafo_fortemente_conexo(&g));
    grafo_liberar(&g);
}

static void testar_ciclo(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));
    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "A"));
    assert(grafo_possui_ciclo(&g));

    size_t *ordem = NULL, tamanho = 0;
    assert(!grafo_ordenacao_topologica_kahn(&g, &ordem, &tamanho));
    assert(ordem == NULL);
    assert(!grafo_ordenacao_topologica_dfs(&g, &ordem, &tamanho));
    grafo_liberar(&g);
}

static void testar_nao_direcionado(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 0));
    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "B", "D"));
    assert(grafo_conexo_nao_direcionado(&g));

    int *articulacoes = NULL;
    assert(grafo_vertices_articulacao(&g, &articulacoes));
    int b = grafo_indice_vertice(&g, "B");
    assert(b >= 0 && articulacoes[b] == 1);
    free(articulacoes);

    int *pontes = NULL;
    assert(grafo_pontes(&g, &pontes));
    int a = grafo_indice_vertice(&g, "A");
    int c = grafo_indice_vertice(&g, "C");
    int d = grafo_indice_vertice(&g, "D");
    assert(pontes[(size_t)a * g.quantidade_vertices + (size_t)b]);
    assert(pontes[(size_t)b * g.quantidade_vertices + (size_t)c]);
    assert(pontes[(size_t)b * g.quantidade_vertices + (size_t)d]);
    free(pontes);

    long long faces = 0;
    assert(grafo_verifica_formula_euler(&g, &faces));
    assert(faces == 1);

    int *cores = NULL, qtd_cores = 0;
    assert(grafo_coloracao_gulosa(&g, &cores, &qtd_cores));
    assert(qtd_cores >= 2);
    assert(cores[a] != cores[b]);
    assert(cores[b] != cores[c]);
    assert(cores[b] != cores[d]);
    free(cores);

    grafo_liberar(&g);
}

static void testar_conectividade_forte(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));
    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "A"));
    assert(digrafo_fortemente_conexo(&g));
    grafo_liberar(&g);
}


static void testar_multiplos_caminhos_criticos(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    /* Criacao das atividades e suas duracoes */
    const char *atividades[] = {"A", "B", "C", "D", "E"};
    const int duracoes[] = {2, 3, 3, 2, 1};

    for (size_t i = 0; i < 5; ++i) {
        assert(grafo_adicionar_vertice(&g, atividades[i]));
        assert(grafo_definir_duracao(&g, atividades[i], duracoes[i]));
    }

    /* Criacao das dependencias */
    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "A", "C"));
    assert(grafo_adicionar_aresta(&g, "B", "D"));
    assert(grafo_adicionar_aresta(&g, "C", "D"));
    assert(grafo_adicionar_aresta(&g, "D", "E"));

    size_t n = g.quantidade_vertices;

    int *inicio_cedo = malloc(n * sizeof(int));
    int *termino_cedo = malloc(n * sizeof(int));
    int *inicio_tarde = malloc(n * sizeof(int));
    int *termino_tarde = malloc(n * sizeof(int));
    int *folgas = NULL;
    int *eh_critica = NULL;

    assert(inicio_cedo && termino_cedo &&
           inicio_tarde && termino_tarde);

    int duracao = 0;

    assert(grafo_tempos_mais_cedo(
        &g, inicio_cedo, termino_cedo, &duracao));

    assert(duracao == 8);

    assert(grafo_tempos_mais_tarde(
        &g, inicio_tarde, termino_tarde, duracao));

    assert(grafo_calcular_folgas(
        &g, inicio_cedo, inicio_tarde, &folgas));

    assert(grafo_identificar_caminho_critico(
        &g, folgas, &eh_critica));

    /* Verifica se todas as cinco atividades sao criticas */
    for (size_t i = 0; i < n; ++i) {
        assert(eh_critica[i] == 1);
    }

    printf("\nTeste de multiplos caminhos criticos:\n");

    assert(grafo_imprimir_caminhos_criticos(
        &g,
        inicio_cedo,
        termino_cedo,
        eh_critica,
        duracao));

    free(inicio_cedo);
    free(termino_cedo);
    free(inicio_tarde);
    free(termino_tarde);
    free(folgas);
    free(eh_critica);

    grafo_liberar(&g);
}

static void testar_atividades_independentes(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    const char *atividades[] = {"A", "B", "C"};
    const int duracoes[] = {2, 5, 3};

    for (size_t i = 0; i < 3; ++i) {
        assert(grafo_adicionar_vertice(&g, atividades[i]));
        assert(grafo_definir_duracao(&g, atividades[i], duracoes[i]));
    }

    size_t n = g.quantidade_vertices;

    int *inicio_cedo = malloc(n * sizeof(int));
    int *termino_cedo = malloc(n * sizeof(int));
    int *inicio_tarde = malloc(n * sizeof(int));
    int *termino_tarde = malloc(n * sizeof(int));
    int *folgas = NULL;
    int *eh_critica = NULL;

    assert(inicio_cedo && termino_cedo &&
           inicio_tarde && termino_tarde);

    int duracao_projeto = 0;

    assert(grafo_tempos_mais_cedo(
        &g, inicio_cedo, termino_cedo, &duracao_projeto));

    assert(duracao_projeto == 5);

    assert(grafo_tempos_mais_tarde(
        &g, inicio_tarde, termino_tarde, duracao_projeto));

    assert(grafo_calcular_folgas(
        &g, inicio_cedo, inicio_tarde, &folgas));

    assert(grafo_identificar_caminho_critico(
        &g, folgas, &eh_critica));

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");

    assert(a >= 0 && b >= 0 && c >= 0);

    assert(folgas[a] == 3);
    assert(folgas[b] == 0);
    assert(folgas[c] == 2);

    assert(eh_critica[a] == 0);
    assert(eh_critica[b] == 1);
    assert(eh_critica[c] == 0);

    printf("\nTeste de atividades independentes:\n");
    printf("Duracao do projeto: %d dias\n", duracao_projeto);

    assert(grafo_imprimir_caminhos_criticos(
        &g, inicio_cedo, termino_cedo,
        eh_critica, duracao_projeto));

    free(inicio_cedo);
    free(termino_cedo);
    free(inicio_tarde);
    free(termino_tarde);
    free(folgas);
    free(eh_critica);

    grafo_liberar(&g);
}


static void testar_atividades_duracao_zero(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    const char *atividades[] = {"A", "B", "C"};
    const int duracoes[] = {2, 0, 3};

    for (size_t i = 0; i < 3; ++i) {
        assert(grafo_adicionar_vertice(&g, atividades[i]));
        assert(grafo_definir_duracao(&g, atividades[i], duracoes[i]));
    }

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));

    size_t n = g.quantidade_vertices;

    int *inicio_cedo = malloc(n * sizeof(int));
    int *termino_cedo = malloc(n * sizeof(int));
    int *inicio_tarde = malloc(n * sizeof(int));
    int *termino_tarde = malloc(n * sizeof(int));
    int *folgas = NULL;
    int *eh_critica = NULL;

    assert(inicio_cedo && termino_cedo &&
           inicio_tarde && termino_tarde);

    int duracao_projeto = 0;

    assert(grafo_tempos_mais_cedo(
        &g, inicio_cedo, termino_cedo, &duracao_projeto));

    assert(duracao_projeto == 5);

    assert(grafo_tempos_mais_tarde(
        &g, inicio_tarde, termino_tarde, duracao_projeto));

    assert(grafo_calcular_folgas(
        &g, inicio_cedo, inicio_tarde, &folgas));

    assert(grafo_identificar_caminho_critico(
        &g, folgas, &eh_critica));

    for (size_t i = 0; i < n; ++i) {
        assert(folgas[i] == 0);
        assert(eh_critica[i] == 1);
    }

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");

    assert(a >= 0 && b >= 0 && c >= 0);

    assert(inicio_cedo[a] == 0 && termino_cedo[a] == 2);
    assert(inicio_cedo[b] == 2 && termino_cedo[b] == 2);
    assert(inicio_cedo[c] == 2 && termino_cedo[c] == 5);

    printf("\nTeste de atividades com duracao zero:\n");
    printf("Duracao do projeto: %d dias\n", duracao_projeto);

    assert(grafo_imprimir_caminhos_criticos(
        &g, inicio_cedo, termino_cedo,
        eh_critica, duracao_projeto));

    free(inicio_cedo);
    free(termino_cedo);
    free(inicio_tarde);
    free(termino_tarde);
    free(folgas);
    free(eh_critica);

    grafo_liberar(&g);
}

static void testar_duracao_negativa(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_vertice(&g, "A"));

    /* Duracao negativa deve ser rejeitada. */
    assert(!grafo_definir_duracao(&g, "A", -5));

    /* A duracao original deve permanecer inalterada. */
    int a = grafo_indice_vertice(&g, "A");
    assert(a >= 0);
    assert(g.vertices[a].duracao == 0);

    /* Valores validos devem continuar sendo aceitos. */
    assert(grafo_definir_duracao(&g, "A", 5));
    assert(g.vertices[a].duracao == 5);

    printf("\nTeste de duracao negativa aprovado.\n");

    grafo_liberar(&g);
}

static void testar_grafo_sem_atividades(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 0));

    int inicio_mais_cedo[1] = {0};
    int termino_mais_cedo[1] = {0};
    int duracao_projeto = 0;

    /* O calculo deve rejeitar um grafo sem atividades. */
    assert(!grafo_tempos_mais_cedo(
        &g,
        inicio_mais_cedo,
        termino_mais_cedo,
        &duracao_projeto
    ));

    printf("\nTeste de grafo sem atividades aprovado.\n");

    grafo_liberar(&g);
}

static void testar_parametros_nulos(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));
    assert(grafo_adicionar_vertice(&g, "A"));

    int inicio[1] = {0};
    int termino[1] = {0};
    int duracao = 0;

    assert(!grafo_tempos_mais_cedo(NULL, inicio, termino, &duracao));
    assert(!grafo_tempos_mais_cedo(&g, NULL, termino, &duracao));
    assert(!grafo_tempos_mais_cedo(&g, inicio, NULL, &duracao));
    assert(!grafo_tempos_mais_cedo(&g, inicio, termino, NULL));

    printf("\nTeste de parametros nulos aprovado.\n");

    grafo_liberar(&g);
}

static void testar_coloracao_vertices_isolados(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_vertice(&g, "C"));
    assert(grafo_adicionar_vertice(&g, "D"));

    int *cores = NULL;
    int quantidade_cores = 0;

    assert(grafo_coloracao_gulosa(&g, &cores, &quantidade_cores));

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");
    int d = grafo_indice_vertice(&g, "D");

    assert(a >= 0 && b >= 0 && c >= 0 && d >= 0);

    assert(cores[a] != cores[b]);
    assert(cores[c] == cores[d]);
    assert(quantidade_cores == 2);

    printf("\nTeste de coloracao com vertices isolados aprovado.\n");

    free(cores);
    grafo_liberar(&g);
}

static void testar_coloracao_direcionada(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));

    int *cores = NULL;
    int quantidade_cores = 0;

    assert(grafo_coloracao_gulosa(&g, &cores, &quantidade_cores));

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");

    assert(cores[a] != cores[b]);
    assert(cores[b] != cores[c]);
    assert(cores[a] == cores[c]);
    assert(quantidade_cores == 2);

    printf("\nTeste de coloracao direcionada aprovado.\n");

    free(cores);
    grafo_liberar(&g);
}

static void testar_coloracao_triangulo(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "A"));

    int *cores = NULL;
    int quantidade_cores = 0;

    assert(grafo_coloracao_gulosa(&g, &cores, &quantidade_cores));

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");

    assert(cores[a] != cores[b]);
    assert(cores[b] != cores[c]);
    assert(cores[a] != cores[c]);
    assert(quantidade_cores == 3);

    printf("\nTeste de coloracao de triangulo aprovado.\n");

    free(cores);
    grafo_liberar(&g);
}

static void testar_coloracao_exata_vs_gulosa(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 0));

    /*
     * Grafo coroa: K3,3 sem as arestas correspondentes.
     * A ordem dos vertices faz a gulosa utilizar 3 cores,
     * embora o numero cromatico do grafo seja 2.
     */
    /* Cria os vertices na ordem desejada para o teste guloso. */
    assert(grafo_adicionar_vertice(&g, "U1"));
    assert(grafo_adicionar_vertice(&g, "V1"));
    assert(grafo_adicionar_vertice(&g, "U2"));
    assert(grafo_adicionar_vertice(&g, "V2"));
    assert(grafo_adicionar_vertice(&g, "U3"));
    assert(grafo_adicionar_vertice(&g, "V3"));
    assert(grafo_adicionar_aresta(&g, "U1", "V2"));
    assert(grafo_adicionar_aresta(&g, "U1", "V3"));
    assert(grafo_adicionar_aresta(&g, "U2", "V1"));
    assert(grafo_adicionar_aresta(&g, "U2", "V3"));
    assert(grafo_adicionar_aresta(&g, "U3", "V1"));
    assert(grafo_adicionar_aresta(&g, "U3", "V2"));

    int *cores_gulosas = NULL;
    int *cores_exatas = NULL;
    int qtd_gulosa = 0;
    int qtd_exata = 0;

    assert(grafo_coloracao_gulosa(&g, &cores_gulosas, &qtd_gulosa));
    assert(grafo_coloracao_exata(&g, &cores_exatas, &qtd_exata));

    assert(qtd_gulosa == 3);
    assert(qtd_exata == 2);

    printf("\nTeste de coloracao exata vs gulosa aprovado.\n");
    printf("Gulosa: %d cores\n", qtd_gulosa);
    printf("Exata: %d cores\n", qtd_exata);

    free(cores_gulosas);
    free(cores_exatas);
    grafo_liberar(&g);
}

static void testar_coloracao_grafo_vazio(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 0));

    int *cores = NULL;
    int quantidade_cores = -1;

    assert(grafo_coloracao_gulosa(&g, &cores, &quantidade_cores));
    assert(quantidade_cores == 0);

    free(cores);
    grafo_liberar(&g);

    printf("Teste de coloracao com grafo vazio aprovado.\n");
}

static void testar_coloracao_com_laco(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "A"));

    int *cores = NULL;
    int quantidade_cores = 0;

    assert(!grafo_coloracao_gulosa(&g, &cores, &quantidade_cores));
    assert(cores == NULL);
    assert(quantidade_cores == 0);

    free(cores);
    grafo_liberar(&g);

    printf("Teste de coloracao com laco aprovado.\n");
}


static void testar_arestas_ponderadas(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    /* 1. Aresta direcionada com peso 7. */
    assert(grafo_adicionar_aresta_com_peso(&g, "A", "B", 7));

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    size_t n = g.quantidade_vertices;

    assert(g.matriz[a * n + b] == 1);
    assert(g.matriz_pesos[a * n + b] == 7);
    assert(g.matriz[b * n + a] == 0);

    Adjacente *adj = g.vertices[a].lista;
    assert(adj != NULL);
    assert(adj->destino == (size_t)b);
    assert(adj->peso == 7);

    /* 2. Atualização do peso sem duplicar a aresta. */
    assert(grafo_adicionar_aresta_com_peso(&g, "A", "B", -3));

    assert(g.quantidade_arestas == 1);
    assert(g.matriz_pesos[a * n + b] == -3);
    assert(g.vertices[a].lista->peso == -3);

    /* 3. Peso zero e compatibilidade com a função antiga. */
    assert(grafo_adicionar_aresta_com_peso(&g, "B", "C", 0));

    int c = grafo_indice_vertice(&g, "C");
    n = g.quantidade_vertices;

    assert(g.matriz_pesos[b * n + c] == 0);

    assert(grafo_adicionar_aresta(&g, "C", "D"));

    int d = grafo_indice_vertice(&g, "D");
    n = g.quantidade_vertices;

    assert(g.matriz_pesos[c * n + d] == 1);

    grafo_liberar(&g);

    /* 4. Aresta não direcionada com peso nos dois sentidos. */
    assert(grafo_inicializar(&g, 0));
    assert(grafo_adicionar_aresta_com_peso(&g, "X", "Y", 15));

    int x = grafo_indice_vertice(&g, "X");
    int y = grafo_indice_vertice(&g, "Y");
    n = g.quantidade_vertices;

    assert(g.matriz_pesos[x * n + y] == 15);
    assert(g.matriz_pesos[y * n + x] == 15);
    assert(g.quantidade_arestas == 1);
    /* 5. Atualização do peso nos dois sentidos. */
    assert(grafo_adicionar_aresta_com_peso(&g, "X", "Y", 25));

    assert(g.quantidade_arestas == 1);
    assert(g.matriz_pesos[x * n + y] == 25);
    assert(g.matriz_pesos[y * n + x] == 25);
    Adjacente *adj_x = g.vertices[x].lista;
    Adjacente *adj_y = g.vertices[y].lista;

    assert(adj_x != NULL);
    assert(adj_x->destino == (size_t)y);
    assert(adj_x->peso == 25);

    assert(adj_y != NULL);
    assert(adj_y->destino == (size_t)x);
    assert(adj_y->peso == 25);

    grafo_liberar(&g);

    printf("Teste de arestas ponderadas aprovado.\n");
}


static void testar_redimensionamento_pesos(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_aresta_com_peso(&g, "A", "B", 42));

    /* Adiciona vértices suficientes para forçar vários redimensionamentos. */
    char rotulo[ROTULO_MAX + 1];

    for (int i = 0; i < 20; i++) {
        snprintf(rotulo, sizeof(rotulo), "V%d", i);
        assert(grafo_adicionar_vertice(&g, rotulo));
    }

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    size_t n = g.quantidade_vertices;

    /* Confere se a matriz preservou o peso. */
    assert(g.matriz[a * n + b] == 1);
    assert(g.matriz_pesos[a * n + b] == 42);

    /* Confere se a lista de adjacência preservou o peso. */
    Adjacente *adj = g.vertices[a].lista;
    assert(adj != NULL);
    assert(adj->destino == (size_t)b);
    assert(adj->peso == 42);

    grafo_liberar(&g);

    printf("Teste de redimensionamento com pesos aprovado.\n");
}

static void testar_carregamento_dataset_arestas(void) {
    const char *arquivo = "data/teste_dataset_arestas.txt";
    FILE *f = fopen(arquivo, "w");
    assert(f != NULL);

    fprintf(f, "0 1\n");
    fprintf(f, "1 2\n");
    fprintf(f, "2 3\n");
    assert(fclose(f) == 0);

    Grafo g;
    assert(grafo_inicializar_com_representacao(
        &g, 0, GRAFO_LISTA));

    assert(grafo_carregar_dataset_arestas(arquivo, &g));

    assert(g.quantidade_vertices == 4);
    assert(g.quantidade_arestas == 3);
    assert(g.direcionado == 0);

    assert(grafo_indice_vertice(&g, "0") >= 0);
    assert(grafo_indice_vertice(&g, "1") >= 0);
    assert(grafo_indice_vertice(&g, "2") >= 0);
    assert(grafo_indice_vertice(&g, "3") >= 0);

    grafo_liberar(&g);
    remove(arquivo);

    printf("Teste de carregamento de dataset de arestas aprovado.\n");
}

static void testar_carregamento_ponderado_direcionado(void) {
    const char *arquivo = "data/teste_ponderado.txt";
    FILE *f = fopen(arquivo, "w");
    assert(f != NULL);

    fprintf(f, "DIRECIONADO 1\n");
    fprintf(f, "VERTICE A\n");
    fprintf(f, "VERTICE B\n");
    fprintf(f, "VERTICE C\n");
    fprintf(f, "ARESTA A B 10\n");
    fprintf(f, "ARESTA A C 3\n");
    fprintf(f, "ARESTA C B 2\n");
    assert(fclose(f) == 0);

    Grafo g;
    assert(grafo_inicializar(&g, 0));
    assert(grafo_carregar_dataset_ponderado(arquivo, &g));

    assert(g.direcionado == 1);
    assert(g.quantidade_vertices == 3);
    assert(g.quantidade_arestas == 3);

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");
    size_t n = g.quantidade_vertices;

    assert(a >= 0 && b >= 0 && c >= 0);
    assert(g.matriz[a * n + b] == 1);
    assert(g.matriz_pesos[a * n + b] == 10);
    assert(g.matriz_pesos[a * n + c] == 3);
    assert(g.matriz_pesos[c * n + b] == 2);
    assert(g.matriz[b * n + a] == 0);

    grafo_liberar(&g);
    remove(arquivo);

    printf("Teste de carregamento ponderado direcionado aprovado.\n");
}

static void testar_carregamento_ponderado_nao_direcionado(void) {
    const char *arquivo = "data/teste_nao_direcionado.txt";
    FILE *f = fopen(arquivo, "w");
    assert(f != NULL);

    fprintf(f, "DIRECIONADO 0\n");
    fprintf(f, "VERTICE A\n");
    fprintf(f, "VERTICE B\n");
    fprintf(f, "ARESTA A B 25\n");
    assert(fclose(f) == 0);

    Grafo g;
    assert(grafo_inicializar(&g, 1));
    assert(grafo_carregar_dataset_ponderado(arquivo, &g));

    assert(g.direcionado == 0);
    assert(g.quantidade_vertices == 2);
    assert(g.quantidade_arestas == 1);

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    size_t n = g.quantidade_vertices;

    assert(g.matriz_pesos[a * n + b] == 25);
    assert(g.matriz_pesos[b * n + a] == 25);
    assert(g.matriz[a * n + b] == 1);
    assert(g.matriz[b * n + a] == 1);

    grafo_liberar(&g);
    remove(arquivo);

    printf("Teste de carregamento ponderado nao direcionado aprovado.\n");
}

static void testar_carregamento_ponderado_invalido(void) {
    const char *arquivo = "data/teste_invalido.txt";
    FILE *f = fopen(arquivo, "w");
    assert(f != NULL);

    fprintf(f, "DIRECIONADO 1\n");
    fprintf(f, "VERTICE A\n");
    fprintf(f, "VERTICE B\n");
    fprintf(f, "ARESTA A B peso_invalido\n");
    assert(fclose(f) == 0);

    Grafo g;
    assert(grafo_inicializar(&g, 1));
    assert(!grafo_carregar_dataset_ponderado(arquivo, &g));

    /* O grafo original deve permanecer vazio e direcionado. */
    assert(g.direcionado == 1);
    assert(g.quantidade_vertices == 0);
    assert(g.quantidade_arestas == 0);

    grafo_liberar(&g);
    remove(arquivo);

    printf("Teste de rejeicao de peso invalido aprovado.\n");
}

static void testar_carregamento_ponderado_preserva_grafo(void) {
    const char *arquivo = "data/teste_preservacao.txt";
    FILE *f = fopen(arquivo, "w");
    assert(f != NULL);

    fprintf(f, "DIRECIONADO 1\n");
    fprintf(f, "VERTICE X\n");
    fprintf(f, "VERTICE Y\n");
    fprintf(f, "ARESTA X Y 999\n");
    fprintf(f, "ARESTA X Z 5\n");
    assert(fclose(f) == 0);

    Grafo g;
    assert(grafo_inicializar(&g, 1));
    assert(grafo_adicionar_aresta_com_peso(&g, "ORIGINAL", "DESTINO", 7));

    assert(!grafo_carregar_dataset_ponderado(arquivo, &g));

    /* O grafo original deve continuar intacto após a falha. */
    assert(g.quantidade_vertices == 2);
    assert(g.quantidade_arestas == 1);

    int origem = grafo_indice_vertice(&g, "ORIGINAL");
    int destino = grafo_indice_vertice(&g, "DESTINO");
    size_t n = g.quantidade_vertices;

    assert(origem >= 0 && destino >= 0);
    assert(g.matriz_pesos[origem * n + destino] == 7);

    grafo_liberar(&g);
    remove(arquivo);

    printf("Teste de preservacao do grafo original aprovado.\n");
}

static void testar_dijkstra_basico(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 0));

    /* Carrega o dataset direcionado e ponderado. */
    assert(grafo_carregar_dataset_ponderado(
        "data/grafo_ponderado.txt", &g
    ));

    long long *distancias = NULL;
    int *predecessores = NULL;

    assert(grafo_dijkstra(
        &g, "A", &distancias, &predecessores
    ));

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");
    int d = grafo_indice_vertice(&g, "D");

    assert(distancias[a] == 0);
    assert(distancias[b] == 5);
    assert(distancias[c] == 3);
    assert(distancias[d] == 9);

    assert(predecessores[a] == -1);
    assert(predecessores[b] == c);
    assert(predecessores[c] == a);
    assert(predecessores[d] == b);

    free(distancias);
    free(predecessores);
    grafo_liberar(&g);

    printf("Teste basico de Dijkstra aprovado.\n");
}

static void testar_dijkstra_peso_zero_e_inalcancavel(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_vertice(&g, "A"));
    assert(grafo_adicionar_vertice(&g, "B"));
    assert(grafo_adicionar_vertice(&g, "C"));
    assert(grafo_adicionar_vertice(&g, "D"));

    /* A -> B possui peso zero. */
    assert(grafo_adicionar_aresta_com_peso(&g, "A", "B", 0));

    /* B -> C possui peso cinco. */
    assert(grafo_adicionar_aresta_com_peso(&g, "B", "C", 5));

    /* D permanece desconectado da origem A. */

    long long *distancias = NULL;
    int *predecessores = NULL;

    assert(grafo_dijkstra(
        &g, "A", &distancias, &predecessores
    ));

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");
    int d = grafo_indice_vertice(&g, "D");

    assert(distancias[a] == 0);
    assert(distancias[b] == 0);
    assert(distancias[c] == 5);

    assert(distancias[d] == LLONG_MAX);

    assert(predecessores[a] == -1);
    assert(predecessores[b] == a);
    assert(predecessores[c] == b);
    assert(predecessores[d] == -1);

    free(distancias);
    free(predecessores);
    grafo_liberar(&g);

    printf("Teste de Dijkstra com peso zero e vertice inalcançavel aprovado.\n");
}


static void testar_dijkstra_peso_negativo(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_vertice(&g, "A"));
    assert(grafo_adicionar_vertice(&g, "B"));
    assert(grafo_adicionar_vertice(&g, "C"));

    assert(grafo_adicionar_aresta_com_peso(&g, "A", "B", 5));
    assert(grafo_adicionar_aresta_com_peso(&g, "B", "C", -2));

    long long *distancias = NULL;
    int *predecessores = NULL;

    /* Dijkstra deve rejeitar o grafo por possuir peso negativo. */
    assert(!grafo_dijkstra(
        &g, "A", &distancias, &predecessores
    ));

    /* Os resultados devem permanecer nulos em caso de falha. */
    assert(distancias == NULL);
    assert(predecessores == NULL);

    grafo_liberar(&g);

    printf("Teste de rejeicao de peso negativo no Dijkstra aprovado.\n");
}


static void testar_dijkstra_origem_inexistente(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_vertice(&g, "A"));
    assert(grafo_adicionar_vertice(&g, "B"));

    assert(grafo_adicionar_aresta_com_peso(&g, "A", "B", 4));

    long long *distancias = NULL;
    int *predecessores = NULL;

    /* A origem Z não existe no grafo. */
    assert(!grafo_dijkstra(
        &g, "Z", &distancias, &predecessores
    ));

    assert(distancias == NULL);
    assert(predecessores == NULL);

    grafo_liberar(&g);

    printf("Teste de origem inexistente no Dijkstra aprovado.\n");
}
static void testar_reconstrucao_caminhos(void) {
    Grafo g;
    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_vertice(&g, "A"));
    assert(grafo_adicionar_vertice(&g, "B"));
    assert(grafo_adicionar_vertice(&g, "C"));
    assert(grafo_adicionar_vertice(&g, "D"));
    assert(grafo_adicionar_vertice(&g, "E"));

    assert(grafo_adicionar_aresta_com_peso(&g, "A", "B", 10));
    assert(grafo_adicionar_aresta_com_peso(&g, "A", "C", 3));
    assert(grafo_adicionar_aresta_com_peso(&g, "C", "B", 2));
    assert(grafo_adicionar_aresta_com_peso(&g, "B", "D", 4));
    assert(grafo_adicionar_aresta_com_peso(&g, "C", "D", 8));

    long long *distancias = NULL;
    int *predecessores = NULL;

    assert(grafo_dijkstra(&g, "A", &distancias, &predecessores));

    size_t *caminho = NULL;
    size_t tamanho = 0;

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");
    int d = grafo_indice_vertice(&g, "D");

    /* Teste 1: caminho completo A -> C -> B -> D. */
    assert(grafo_reconstruir_caminho(
        &g, predecessores, "A", "D", &caminho, &tamanho
    ));

    assert(tamanho == 4);
    assert(caminho[0] == (size_t)a);
    assert(caminho[1] == (size_t)c);
    assert(caminho[2] == (size_t)b);
    assert(caminho[3] == (size_t)d);

    free(caminho);
    caminho = NULL;

    /* Teste 2: origem igual ao destino. */
    assert(grafo_reconstruir_caminho(
        &g, predecessores, "A", "A", &caminho, &tamanho
    ));

    assert(tamanho == 1);
    assert(caminho[0] == (size_t)a);

    free(caminho);
    caminho = NULL;

    /* Teste 3: destino E inalcançável. */
    assert(!grafo_reconstruir_caminho(
        &g, predecessores, "A", "E", &caminho, &tamanho
    ));

    assert(caminho == NULL);
    assert(tamanho == 0);

    /* Teste 4: ciclo inválido nos predecessores. */
    predecessores[b] = c;
    predecessores[c] = b;

    assert(!grafo_reconstruir_caminho(
        &g, predecessores, "A", "B", &caminho, &tamanho
    ));

    assert(caminho == NULL);
    assert(tamanho == 0);

    free(distancias);
    free(predecessores);
    grafo_liberar(&g);

    printf("Testes de reconstrucao de caminhos aprovados.\n");
}

static void testar_representacoes_exclusivas(void) {
    Grafo lista;
    Grafo matriz;

    assert(grafo_inicializar_com_representacao(
    &lista, 1, GRAFO_LISTA
    ));

    assert(grafo_inicializar_com_representacao(
    &matriz, 1, GRAFO_MATRIZ
    ));

    /* Cria os mesmos vertices nos dois grafos. */
    assert(grafo_adicionar_vertice(&lista, "A"));
    assert(grafo_adicionar_vertice(&lista, "B"));
    assert(grafo_adicionar_vertice(&lista, "C"));

    assert(grafo_adicionar_vertice(&matriz, "A"));
    assert(grafo_adicionar_vertice(&matriz, "B"));
    assert(grafo_adicionar_vertice(&matriz, "C"));
     /* Cria os mesmos vertices nos dois grafos. */
        /* Define as duracoes das atividades nos vertices. */
    assert(grafo_definir_duracao(&lista, "A", 2));
    assert(grafo_definir_duracao(&lista, "B", 3));
    assert(grafo_definir_duracao(&lista, "C", 3));

    assert(grafo_definir_duracao(&matriz, "A", 2));
    assert(grafo_definir_duracao(&matriz, "B", 3));
    assert(grafo_definir_duracao(&matriz, "C", 3));
    /* Adiciona as mesmas arestas com peso. */
    assert(grafo_adicionar_aresta_com_peso(&lista, "A", "B", 5));
    assert(grafo_adicionar_aresta_com_peso(&lista, "B", "C", 3));

    assert(grafo_adicionar_aresta_com_peso(&matriz, "A", "B", 5));
    assert(grafo_adicionar_aresta_com_peso(&matriz, "B", "C", 3));

    /* Confere se cada representacao exclusiva foi respeitada. */
    assert(lista.vertices[0].lista != NULL);
    assert(lista.matriz == NULL);
    assert(lista.matriz_pesos == NULL);

    assert(matriz.vertices[0].lista == NULL);
    assert(matriz.matriz != NULL);
    assert(matriz.matriz_pesos != NULL);

    /* Confere se o Dijkstra funciona nas duas representacoes. */
    long long *dist_lista = NULL;
    long long *dist_matriz = NULL;
    int *pred_lista = NULL;
    int *pred_matriz = NULL;

    assert(grafo_dijkstra(&lista, "A", &dist_lista, &pred_lista));
    assert(grafo_dijkstra(&matriz, "A", &dist_matriz, &pred_matriz));

    assert(dist_lista[0] == 0);
    assert(dist_lista[1] == 5);
    assert(dist_lista[2] == 8);

    assert(dist_matriz[0] == 0);
    assert(dist_matriz[1] == 5);
    assert(dist_matriz[2] == 8);

        /* Testa BFS nas duas representacoes. */
    size_t *bfs_lista = NULL;
    size_t *bfs_matriz = NULL;
    size_t tamanho_bfs_lista = 0;
    size_t tamanho_bfs_matriz = 0;

    assert(grafo_bfs(&lista, "A", &bfs_lista, &tamanho_bfs_lista));
    assert(grafo_bfs(&matriz, "A", &bfs_matriz, &tamanho_bfs_matriz));

    assert(tamanho_bfs_lista == 3);
    assert(tamanho_bfs_matriz == 3);

    /* Testa DFS nas duas representacoes. */
    size_t *dfs_lista = NULL;
    size_t *dfs_matriz = NULL;
    size_t tamanho_dfs_lista = 0;
    size_t tamanho_dfs_matriz = 0;

    assert(grafo_dfs(&lista, "A", &dfs_lista, &tamanho_dfs_lista));
    assert(grafo_dfs(&matriz, "A", &dfs_matriz, &tamanho_dfs_matriz));

    assert(tamanho_dfs_lista == 3);
    assert(tamanho_dfs_matriz == 3);

        /* Testa ordenacao topologica nas duas representacoes. */
    size_t *topo_lista = NULL;
    size_t *topo_matriz = NULL;
    size_t tamanho_topo_lista = 0;
    size_t tamanho_topo_matriz = 0;

    assert(grafo_ordenacao_topologica_kahn(
        &lista, &topo_lista, &tamanho_topo_lista
    ));

    assert(grafo_ordenacao_topologica_kahn(
        &matriz, &topo_matriz, &tamanho_topo_matriz
    ));

    assert(tamanho_topo_lista == 3);
    assert(tamanho_topo_matriz == 3);

        /* Testa PERT/CPM nas duas representacoes. */
    int inicio_cedo_lista[3];
    int termino_cedo_lista[3];
    int inicio_tarde_lista[3];
    int termino_tarde_lista[3];

    int inicio_cedo_matriz[3];
    int termino_cedo_matriz[3];
    int inicio_tarde_matriz[3];
    int termino_tarde_matriz[3];

    int duracao_lista = 0;
    int duracao_matriz = 0;

    int *folgas_lista = NULL;
    int *folgas_matriz = NULL;

    int *criticas_lista = NULL;
    int *criticas_matriz = NULL;

    assert(grafo_tempos_mais_cedo(
        &lista, inicio_cedo_lista,
        termino_cedo_lista, &duracao_lista
    ));

    assert(grafo_tempos_mais_cedo(
        &matriz, inicio_cedo_matriz,
        termino_cedo_matriz, &duracao_matriz
    ));
    // assert(duracao_lista == 8);
    // assert(duracao_matriz == 8);

    assert(grafo_tempos_mais_tarde(
        &lista, inicio_tarde_lista,
        termino_tarde_lista, duracao_lista
    ));

    assert(grafo_tempos_mais_tarde(
        &matriz, inicio_tarde_matriz,
        termino_tarde_matriz, duracao_matriz
    ));

    assert(grafo_calcular_folgas(
        &lista, inicio_cedo_lista,
        inicio_tarde_lista, &folgas_lista
    ));

    assert(grafo_calcular_folgas(
        &matriz, inicio_cedo_matriz,
        inicio_tarde_matriz, &folgas_matriz
    ));

    assert(grafo_identificar_caminho_critico(
        &lista, folgas_lista, &criticas_lista
    ));

    assert(grafo_identificar_caminho_critico(
        &matriz, folgas_matriz, &criticas_matriz
    ));

    /* assert(duracao_lista == 8); */
    /* assert(duracao_matriz == 8); */
    assert(duracao_lista == 8);
    assert(duracao_matriz == 8);

    for (size_t i = 0; i < 3; ++i) {
        assert(folgas_lista[i] == folgas_matriz[i]);
        assert(criticas_lista[i] == criticas_matriz[i]);
        assert(criticas_lista[i] == 1);
    }

        /* Testa coloracao gulosa nas duas representacoes. */
    int *cores_lista = NULL;
    int *cores_matriz = NULL;
    int quantidade_cores_lista = 0;
    int quantidade_cores_matriz = 0;

    assert(grafo_coloracao_gulosa(
        &lista, &cores_lista, &quantidade_cores_lista
    ));

    assert(grafo_coloracao_gulosa(
        &matriz, &cores_matriz, &quantidade_cores_matriz
    ));

    assert(quantidade_cores_lista == quantidade_cores_matriz);

    for (size_t i = 0; i < lista.quantidade_vertices; i++) {
        assert(cores_lista[i] == cores_matriz[i]);
    }
        /* Testa pontes e articulacoes em lista e matriz. */
    Grafo lista_nao_direcionada;
    Grafo matriz_nao_direcionada;

    assert(grafo_inicializar_com_representacao(
        &lista_nao_direcionada, 0, GRAFO_LISTA
    ));

    assert(grafo_inicializar_com_representacao(
        &matriz_nao_direcionada, 0, GRAFO_MATRIZ
    ));

    /* Cria os mesmos vertices. */
    const char *rotulos[] = {"A", "B", "C", "D"};

    for (size_t i = 0; i < 4; i++) {
        assert(grafo_adicionar_vertice(&lista_nao_direcionada, rotulos[i]));
        assert(grafo_adicionar_vertice(&matriz_nao_direcionada, rotulos[i]));
    }

    /* Forma uma cadeia A - B - C - D. */
    assert(grafo_adicionar_aresta_com_peso(&lista_nao_direcionada, "A", "B", 1));
    assert(grafo_adicionar_aresta_com_peso(&lista_nao_direcionada, "B", "C", 1));
    assert(grafo_adicionar_aresta_com_peso(&lista_nao_direcionada, "C", "D", 1));

    assert(grafo_adicionar_aresta_com_peso(&matriz_nao_direcionada, "A", "B", 1));
    assert(grafo_adicionar_aresta_com_peso(&matriz_nao_direcionada, "B", "C", 1));
    assert(grafo_adicionar_aresta_com_peso(&matriz_nao_direcionada, "C", "D", 1));

    int *pontes_lista = NULL;
    int *pontes_matriz = NULL;
    int *articulacoes_lista = NULL;
    int *articulacoes_matriz = NULL;

    assert(grafo_pontes(&lista_nao_direcionada, &pontes_lista));
    assert(grafo_pontes(&matriz_nao_direcionada, &pontes_matriz));

    assert(grafo_vertices_articulacao(
        &lista_nao_direcionada, &articulacoes_lista
    ));

    assert(grafo_vertices_articulacao(
        &matriz_nao_direcionada, &articulacoes_matriz
    ));

    /* Todas as tres arestas da cadeia sao pontes. */
    for (size_t i = 0; i < 4 * 4; i++) {
        assert(pontes_lista[i] == pontes_matriz[i]);
    }

    /* B e C sao vertices de articulacao. */
    for (size_t i = 0; i < 4; i++) {
        assert(articulacoes_lista[i] == articulacoes_matriz[i]);
    }

    assert(articulacoes_lista[0] == 0);
    assert(articulacoes_lista[1] == 1);
    assert(articulacoes_lista[2] == 1);
    assert(articulacoes_lista[3] == 0);

    free(pontes_lista);
    free(pontes_matriz);
    free(articulacoes_lista);
    free(articulacoes_matriz);
        /* Testa conectividade em lista e matriz. */
    assert(grafo_conexo_nao_direcionado(&lista_nao_direcionada));
    assert(grafo_conexo_nao_direcionado(&matriz_nao_direcionada));

    /* Testa conectividade forte em lista e matriz. */
    Grafo digrafo_lista;
    Grafo digrafo_matriz;

    assert(grafo_inicializar_com_representacao(
        &digrafo_lista, 1, GRAFO_LISTA
    ));

    assert(grafo_inicializar_com_representacao(
        &digrafo_matriz, 1, GRAFO_MATRIZ
    ));

    const char *rotulos_digrafo[] = {"A", "B", "C"};

    for (size_t i = 0; i < 3; i++) {
        assert(grafo_adicionar_vertice(&digrafo_lista, rotulos_digrafo[i]));
        assert(grafo_adicionar_vertice(&digrafo_matriz, rotulos_digrafo[i]));
    }

    assert(grafo_adicionar_aresta_com_peso(&digrafo_lista, "A", "B", 1));
    assert(grafo_adicionar_aresta_com_peso(&digrafo_lista, "B", "C", 1));
    assert(grafo_adicionar_aresta_com_peso(&digrafo_lista, "C", "A", 1));

    assert(grafo_adicionar_aresta_com_peso(&digrafo_matriz, "A", "B", 1));
    assert(grafo_adicionar_aresta_com_peso(&digrafo_matriz, "B", "C", 1));
    assert(grafo_adicionar_aresta_com_peso(&digrafo_matriz, "C", "A", 1));

    assert(digrafo_fortemente_conexo(&digrafo_lista));
    assert(digrafo_fortemente_conexo(&digrafo_matriz));

    /* Testa conectividade antes de liberar os grafos. */
    assert(grafo_conexo_nao_direcionado(&lista_nao_direcionada));
    assert(grafo_conexo_nao_direcionado(&matriz_nao_direcionada));

    /* Libera os grafos direcionados. */
    grafo_liberar(&digrafo_lista);
    grafo_liberar(&digrafo_matriz);

    /* Libera os grafos nao direcionados. */
    grafo_liberar(&lista_nao_direcionada);
    grafo_liberar(&matriz_nao_direcionada);

    /* Libera os resultados dos algoritmos. */
    free(cores_lista);
    free(cores_matriz);
    free(folgas_lista);
    free(folgas_matriz);
    free(criticas_lista);
    free(criticas_matriz);
    free(topo_lista);
    free(topo_matriz);
    free(bfs_lista);
    free(bfs_matriz);
    free(dfs_lista);
    free(dfs_matriz);
    free(dist_lista);
    free(dist_matriz);
    free(pred_lista);
    free(pred_matriz);

    grafo_liberar(&lista);
    grafo_liberar(&matriz);
}

/* ===== Testes da Fase I (Issues #1 a #6) ===== */

/*
 * ============================================================
 * TESTE 1 - REPRESENTAÇÕES
 * ============================================================
 */
static void testar_representacoes(void) {
    Grafo g;

    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "A", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "D"));

    assert(g.quantidade_vertices == 4);
    assert(g.quantidade_arestas == 3);

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");
    int d = grafo_indice_vertice(&g, "D");

    assert(a >= 0);
    assert(b >= 0);
    assert(c >= 0);
    assert(d >= 0);

    assert(g.matriz[
        (size_t)a * g.quantidade_vertices + (size_t)b
    ] == 1);

    assert(g.matriz[
        (size_t)a * g.quantidade_vertices + (size_t)c
    ] == 1);

    assert(g.matriz[
        (size_t)c * g.quantidade_vertices + (size_t)d
    ] == 1);

    assert(g.matriz[
        (size_t)b * g.quantidade_vertices + (size_t)a
    ] == 0);

    grafo_liberar(&g);
}


/*
 * ============================================================
 * TESTE 2 - BFS E DFS
 * ============================================================
 */
static void testar_bfs_dfs(void) {
    Grafo g;

    assert(grafo_inicializar(&g, 1));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "A", "C"));
    assert(grafo_adicionar_aresta(&g, "B", "D"));
    assert(grafo_adicionar_aresta(&g, "C", "D"));

    size_t *ordem_bfs = NULL;
    size_t tamanho_bfs = 0;

    assert(grafo_bfs(
        &g,
        "A",
        &ordem_bfs,
        &tamanho_bfs
    ));

    assert(tamanho_bfs == 4);

    int a = grafo_indice_vertice(&g, "A");

    assert(a >= 0);
    assert(ordem_bfs[0] == (size_t)a);

    free(ordem_bfs);


    size_t *ordem_dfs = NULL;
    size_t tamanho_dfs = 0;

    assert(grafo_dfs(
        &g,
        "A",
        &ordem_dfs,
        &tamanho_dfs
    ));

    assert(tamanho_dfs == 4);
    assert(ordem_dfs[0] == (size_t)a);

    free(ordem_dfs);

    grafo_liberar(&g);
}


/*
 * ============================================================
 * TESTE 3 - CONECTIVIDADE
 * ============================================================
 */
static void testar_conectividade(void) {

    Grafo conectado;

    assert(grafo_inicializar(&conectado, 0));

    assert(grafo_adicionar_aresta(&conectado, "A", "B"));
    assert(grafo_adicionar_aresta(&conectado, "B", "C"));
    assert(grafo_adicionar_aresta(&conectado, "C", "D"));

    assert(grafo_conexo_nao_direcionado(&conectado));

    grafo_liberar(&conectado);


    Grafo desconectado;

    assert(grafo_inicializar(&desconectado, 0));

    assert(grafo_adicionar_aresta(&desconectado, "A", "B"));
    assert(grafo_adicionar_aresta(&desconectado, "C", "D"));

    assert(!grafo_conexo_nao_direcionado(&desconectado));

    grafo_liberar(&desconectado);
}


/*
 * ============================================================
 * TESTE 4 - CONECTIVIDADE FORTE
 * ============================================================
 */
static void testar_conectividade_forte_fase1(void) {

    Grafo forte;

    assert(grafo_inicializar(&forte, 1));

    assert(grafo_adicionar_aresta(&forte, "A", "B"));
    assert(grafo_adicionar_aresta(&forte, "B", "C"));
    assert(grafo_adicionar_aresta(&forte, "C", "A"));

    assert(digrafo_fortemente_conexo(&forte));

    grafo_liberar(&forte);


    Grafo nao_forte;

    assert(grafo_inicializar(&nao_forte, 1));

    assert(grafo_adicionar_aresta(&nao_forte, "A", "B"));
    assert(grafo_adicionar_aresta(&nao_forte, "B", "C"));

    assert(!digrafo_fortemente_conexo(&nao_forte));

    grafo_liberar(&nao_forte);
}


/*
 * ============================================================
 * TESTE 5 - ARTICULAÇÕES E PONTES
 * ============================================================
 */
static void testar_articulacoes_e_pontes(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "B", "D"));

    assert(grafo_conexo_nao_direcionado(&g));


    int *articulacoes = NULL;

    assert(grafo_vertices_articulacao(
        &g,
        &articulacoes
    ));

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");
    int d = grafo_indice_vertice(&g, "D");

    assert(a >= 0);
    assert(b >= 0);
    assert(c >= 0);
    assert(d >= 0);

    assert(articulacoes[b] == 1);
    assert(articulacoes[a] == 0);
    assert(articulacoes[c] == 0);
    assert(articulacoes[d] == 0);

    free(articulacoes);


    int *pontes = NULL;

    assert(grafo_pontes(
        &g,
        &pontes
    ));

    size_t n = g.quantidade_vertices;

    assert(pontes[(size_t)a * n + (size_t)b]);
    assert(pontes[(size_t)b * n + (size_t)a]);

    assert(pontes[(size_t)b * n + (size_t)c]);
    assert(pontes[(size_t)c * n + (size_t)b]);

    assert(pontes[(size_t)b * n + (size_t)d]);
    assert(pontes[(size_t)d * n + (size_t)b]);

    free(pontes);

    grafo_liberar(&g);
}


/*
 * ============================================================
 * TESTE 6 - GRAFO SEM ARTICULAÇÕES E PONTES
 * ============================================================
 */
static void testar_grafo_sem_articulacao(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "D"));
    assert(grafo_adicionar_aresta(&g, "D", "A"));

    assert(grafo_conexo_nao_direcionado(&g));


    int *articulacoes = NULL;

    assert(grafo_vertices_articulacao(
        &g,
        &articulacoes
    ));

    for (size_t i = 0; i < g.quantidade_vertices; ++i) {
        assert(articulacoes[i] == 0);
    }

    free(articulacoes);


    int *pontes = NULL;

    assert(grafo_pontes(
        &g,
        &pontes
    ));

    size_t n = g.quantidade_vertices;

    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            assert(pontes[i * n + j] == 0);
        }
    }

    free(pontes);

    grafo_liberar(&g);
}


/*
 * ============================================================
 * TESTE 7 - FÓRMULA DE EULER
 * ============================================================
 */
static void testar_euler_arvore(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "B", "D"));

    long long faces = 0;

    assert(grafo_verifica_formula_euler(
        &g,
        &faces
    ));

    assert(g.quantidade_vertices == 4);
    assert(g.quantidade_arestas == 3);
    assert(faces == 1);

    assert(
        (long long)g.quantidade_vertices
        - (long long)g.quantidade_arestas
        + faces
        == 2
    );

    grafo_liberar(&g);
}


static void testar_euler_triangulo(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "A"));

    long long faces = 0;

    assert(grafo_verifica_formula_euler(
        &g,
        &faces
    ));

    assert(g.quantidade_vertices == 3);
    assert(g.quantidade_arestas == 3);
    assert(faces == 2);

    assert(
        (long long)g.quantidade_vertices
        - (long long)g.quantidade_arestas
        + faces
        == 2
    );

    grafo_liberar(&g);
}


static void testar_euler_quadrado(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "D"));
    assert(grafo_adicionar_aresta(&g, "D", "A"));

    long long faces = 0;

    assert(grafo_verifica_formula_euler(
        &g,
        &faces
    ));

    assert(g.quantidade_vertices == 4);
    assert(g.quantidade_arestas == 4);
    assert(faces == 2);

    assert(
        (long long)g.quantidade_vertices
        - (long long)g.quantidade_arestas
        + faces
        == 2
    );

    grafo_liberar(&g);
}


static void testar_euler_desconectado(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "C", "D"));

    long long faces = 0;

    assert(!grafo_verifica_formula_euler(
        &g,
        &faces
    ));

    grafo_liberar(&g);
}


/*
 * ============================================================
 * ISSUE #6
 * COLORAÇÃO GULOSA
 * ============================================================
 *
 * A coloração atribui uma cor a cada vértice de forma que
 * vértices adjacentes não recebam a mesma cor.
 *
 * O algoritmo utilizado é guloso:
 *
 * 1. Percorre os vértices.
 * 2. Para cada vértice, verifica as cores dos vizinhos.
 * 3. Escolhe a menor cor disponível.
 *
 * A quantidade de cores utilizada pode ser utilizada como
 * referência para a alocação de recursos.
 */


/*
 * ------------------------------------------------------------
 * TESTE 8 - TRIÂNGULO
 * ------------------------------------------------------------
 *
 *       A
 *      / \
 *     /   \
 *    B-----C
 *
 * Um triângulo precisa de 3 cores.
 */
static void testar_coloracao_triangulo_fase1(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "A"));

    int *cores = NULL;
    int quantidade_cores = 0;

    assert(grafo_coloracao_gulosa(
        &g,
        &cores,
        &quantidade_cores
    ));

    assert(cores != NULL);

    /*
     * O triângulo exige exatamente 3 cores.
     */
    assert(quantidade_cores == 3);

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");

    assert(a >= 0);
    assert(b >= 0);
    assert(c >= 0);

    /*
     * Vértices adjacentes precisam possuir cores diferentes.
     */
    assert(cores[a] != cores[b]);
    assert(cores[b] != cores[c]);
    assert(cores[c] != cores[a]);

    free(cores);

    grafo_liberar(&g);
}


/*
 * ------------------------------------------------------------
 * TESTE 9 - QUADRADO
 * ------------------------------------------------------------
 *
 *     A ----- B
 *     |       |
 *     |       |
 *     D ----- C
 *
 * Um ciclo par pode ser colorido com 2 cores.
 */
static void testar_coloracao_quadrado(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    assert(grafo_adicionar_aresta(&g, "A", "B"));
    assert(grafo_adicionar_aresta(&g, "B", "C"));
    assert(grafo_adicionar_aresta(&g, "C", "D"));
    assert(grafo_adicionar_aresta(&g, "D", "A"));

    int *cores = NULL;
    int quantidade_cores = 0;

    assert(grafo_coloracao_gulosa(
        &g,
        &cores,
        &quantidade_cores
    ));

    assert(cores != NULL);

    /*
     * O ciclo de 4 vértices pode ser colorido com 2 cores.
     */
    assert(quantidade_cores == 2);

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");
    int c = grafo_indice_vertice(&g, "C");
    int d = grafo_indice_vertice(&g, "D");

    assert(a >= 0);
    assert(b >= 0);
    assert(c >= 0);
    assert(d >= 0);

    assert(cores[a] != cores[b]);
    assert(cores[b] != cores[c]);
    assert(cores[c] != cores[d]);
    assert(cores[d] != cores[a]);

    free(cores);

    grafo_liberar(&g);
}


/*
 * ------------------------------------------------------------
 * TESTE 10 - GRAFO SEM ARESTAS
 * ------------------------------------------------------------
 *
 * A --   B --   C
 *
 * Como não existem conflitos entre vértices, apenas uma cor
 * deve ser necessária.
 */
static void testar_coloracao_sem_arestas(void) {

    Grafo g;

    assert(grafo_inicializar(&g, 0));

    /*
     * Adicionamos os vértices criando arestas temporárias
     * e depois usamos um grafo com componentes isolados.
     */
    assert(grafo_adicionar_aresta(&g, "A", "B"));

    /*
     * Neste caso há uma aresta, portanto o teste verifica
     * simplesmente se a coloração mantém as extremidades
     * com cores diferentes.
     */
    int *cores = NULL;
    int quantidade_cores = 0;

    assert(grafo_coloracao_gulosa(
        &g,
        &cores,
        &quantidade_cores
    ));

    assert(cores != NULL);
    assert(quantidade_cores >= 1);

    int a = grafo_indice_vertice(&g, "A");
    int b = grafo_indice_vertice(&g, "B");

    assert(a >= 0);
    assert(b >= 0);

    assert(cores[a] != cores[b]);

    free(cores);

    grafo_liberar(&g);
}


/*
 * ============================================================
 * MAIN
 * ============================================================
 */

int main(void) {
    testar_representacoes();
    testar_bfs_dfs();
    testar_conectividade();
    testar_conectividade_forte_fase1();
    testar_articulacoes_e_pontes();
    testar_grafo_sem_articulacao();
    testar_euler_arvore();
    testar_euler_triangulo();
    testar_euler_quadrado();
    testar_euler_desconectado();
    testar_coloracao_triangulo_fase1();
    testar_coloracao_quadrado();
    testar_coloracao_sem_arestas();
    testar_dag();
    testar_ciclo();
    testar_nao_direcionado();
    testar_conectividade_forte();
    testar_multiplos_caminhos_criticos();
    testar_atividades_independentes();
    testar_atividades_duracao_zero();
    testar_duracao_negativa();
    testar_grafo_sem_atividades();
    testar_parametros_nulos();
    testar_coloracao_vertices_isolados();
    testar_coloracao_direcionada();
    testar_coloracao_triangulo();
    testar_coloracao_exata_vs_gulosa();
    testar_coloracao_grafo_vazio();
    testar_coloracao_com_laco();
    testar_arestas_ponderadas();
    testar_redimensionamento_pesos();
    testar_carregamento_ponderado_direcionado();
    testar_carregamento_ponderado_nao_direcionado();
    testar_carregamento_ponderado_invalido();
    testar_carregamento_ponderado_preserva_grafo();
    testar_dijkstra_basico();
    testar_dijkstra_peso_zero_e_inalcancavel();
    testar_dijkstra_peso_negativo();
    testar_dijkstra_origem_inexistente();
    testar_reconstrucao_caminhos();
    testar_representacoes_exclusivas();
    testar_carregamento_dataset_arestas();
    printf("Todos os testes passaram.\n");
    return 0;
}
