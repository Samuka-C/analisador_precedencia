#include "componentes_fortemente_conexas.h"

#include <logger.h>
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Constrói o digrafo reverso, invertendo todos os arcos.
 *
 * Se existe um arco u -> v em G, será criado v -> u em G^R.
 */
void obter_matriz_transposta(
    grafo* grafo,
    int numero_vertices,
    int matriz_saida[][numero_vertices]
)
{
    if (grafo == NULL || matriz_saida == NULL)
    {
        log_error("ponteiro nulo ao construir o digrafo reverso!");
        return;
    }

    if (numero_vertices != grafo->numero_vertices)
    {
        log_error("numero de vertices incompatível!");
        return;
    }

    // Inicializar a matriz reversa com zeros.
    for (int i = 0; i < numero_vertices; i++)
    {
        for (int j = 0; j < numero_vertices; j++)
        {
            matriz_saida[i][j] = 0;
        }
    }

    // Inverter todos os arcos do grafo original.
    for (int u = 0; u < numero_vertices; u++)
    {
        for (int v = 0; v < numero_vertices; v++)
        {
            if (grafo->matriz[u][v])
                matriz_saida[v][u] = 1;
        }
    }
}

/**
 * @brief Primeira passagem do Kosaraju-Sharir.
 *
 * Executa DFS no digrafo reverso e registra a ordem
 * de finalização de cada vértice.
 */
static void dfs_post(
    int numero_vertices,
    int matriz[][numero_vertices],
    int vertice,
    int visitado[],
    int post[],
    int* contador_post
)
{
    visitado[vertice] = 1;

    // Percorrer os vértices adjacentes no grafo reverso.
    for (int w = 0; w < numero_vertices; w++)
    {
        if (!matriz[vertice][w])
            continue;

        if (visitado[w])
            continue;

        dfs_post(
            numero_vertices,
            matriz,
            w,
            visitado,
            post,
            contador_post
        );
    }

    // Registrar o vértice somente ao terminar sua DFS.
    post[vertice] = *contador_post;

    (*contador_post)++;
}

/**
 * @brief Segunda passagem do Kosaraju-Sharir.
 *
 * Executa DFS no grafo original, atribuindo o mesmo
 * identificador a todos os vértices da componente.
 */
static void dfs_componente(
    grafo* grafo,
    int vertice,
    int id,
    int componente[]
)
{
    componente[vertice] = id;

    // Percorrer os vértices adjacentes no grafo original.
    for (int w = 0; w < grafo->numero_vertices; w++)
    {
        if (!grafo->matriz[vertice][w])
            continue;

        if (componente[w] != -1)
            continue;

        dfs_componente(grafo, w, id, componente);
    }
}

/**
 * @brief Executa o algoritmo de Kosaraju-Sharir.
 *
 * 1. Constrói o digrafo reverso.
 * 2. Executa DFS no reverso e calcula post[].
 * 3. Constrói vv[] utilizando post[].
 * 4. Percorre vv[] em ordem decrescente.
 * 5. Executa DFS no grafo original para identificar as componentes.
 *
 * @return Número de componentes fortemente conexas.
 */
int obter_componentes_fortemente_conexas(
    grafo* grafo,
    int componente[]
)
{
    if (grafo == NULL || componente == NULL)
    {
        log_error("ponteiro nulo ao executar Kosaraju-Sharir!");
        return -1;
    }

    int numero_vertices = grafo->numero_vertices;

    if (numero_vertices <= 0)
    {
        log_error("grafo sem vertices!");
        return -1;
    }

    // Matriz de adjacência do digrafo reverso.
    int reverso[numero_vertices][numero_vertices];

    // Vetores utilizados pelo algoritmo.
    int visitado[numero_vertices];
    int post[numero_vertices];
    int vv[numero_vertices];

    int contador_post = 0;

    /*
     * ETAPA 1:
     * Construir o digrafo reverso G^R.
     */
    obter_matriz_transposta(
        grafo,
        numero_vertices,
        reverso
    );

    /*
     * ETAPA 2:
     * Inicializar os vetores.
     */
    for (int v = 0; v < numero_vertices; v++)
    {
        visitado[v] = 0;
        componente[v] = -1;
    }

    /*
     * ETAPA 3:
     * Executar DFS no grafo reverso.
     * Registrar post[v] quando a DFS de v terminar.
     */
    for (int v = 0; v < numero_vertices; v++)
    {
        if (visitado[v])
            continue;

        dfs_post(
            numero_vertices,
            reverso,
            v,
            visitado,
            post,
            &contador_post
        );
    }

    /*
     * ETAPA 4:
     * Construir vv[].
     *
     * vv[post[v]] = v
     *
     * Assim, vv[] contém os vértices
     * organizados pela ordem de finalização.
     */
    for (int v = 0; v < numero_vertices; v++)
    {
        vv[post[v]] = v;
    }

    /*
     * ETAPA 5:
     * Percorrer vv[] em ordem decrescente.
     * Executar DFS no grafo original para identificar
     * cada componente fortemente conexa.
     */
    int id = 0;

    for (int i = numero_vertices - 1; i >= 0; i--)
    {
        int v = vv[i];

        if (componente[v] != -1)
            continue;

        dfs_componente(
            grafo,
            v,
            id,
            componente
        );

        id++;
    }

    return id;
}

/**
 * @brief Verifica se uma componente fortemente conexa
 * possui pelo menos um ciclo dirigido.
 *
 * Uma componente com dois ou mais vértices é cíclica.
 * Uma componente com apenas um vértice só é cíclica
 * quando possui um arco para si mesma.
 */
int componente_eh_ciclica(
    grafo* grafo,
    int componente[],
    int id_componente
)
{
    if (grafo == NULL || componente == NULL)
        return 0;

    int quantidade_vertices = 0;
    int vertice_unico = -1;

    for (int v = 0; v < grafo->numero_vertices; v++)
    {
        if (componente[v] != id_componente)
            continue;

        quantidade_vertices++;
        vertice_unico = v;
    }

    if (quantidade_vertices > 1)
        return 1;

    if (quantidade_vertices == 1)
    {
        if (grafo->matriz[vertice_unico][vertice_unico])
            return 1;
    }

    return 0;
}

/**
 * @brief Constrói o grafo condensado.
 *
 * Cada vértice da condensação representa uma componente.
 * Os arcos internos das componentes são descartados.
 * Arcos entre componentes diferentes são preservados.
 */
void obter_matriz_condensacao(
    grafo* grafo,
    int componente[],
    int numero_componentes,
    int matriz_saida[][numero_componentes]
) {
    if (grafo == NULL || componente == NULL || matriz_saida == NULL)
    {
        log_error("ponteiro nulo ao construir a condensacao!");
        return;
    }

    if (numero_componentes <= 0)
    {
        log_error("numero de componentes invalido!");
        return;
    }

    // Inicializar a matriz condensada com zeros.
    for (int i = 0; i < numero_componentes; i++)
    {
        for (int j = 0; j < numero_componentes; j++)
        {
            matriz_saida[i][j] = 0;
        }
    }

    // Examinar os arcos do grafo original.
    for (int u = 0; u < grafo->numero_vertices; u++)
    {
        for (int v = 0; v < grafo->numero_vertices; v++)
        {
            if (!grafo->matriz[u][v])
                continue;

            int origem = componente[u];
            int destino = componente[v];

            // Ignorar arcos internos à mesma componente.
            if (origem == destino)
                continue;

            // Criar arco entre as componentes.
            // Arcos repetidos são representados por um único 1.
            matriz_saida[origem][destino] = 1;
        }
    }
}


void exibir_componentes_fortemente_conexas(
    grafo* grafo,
    int componente[],
    int numero_componentes
) {
    for (int id = 0; id < numero_componentes; id++)
    {
        printf("Componente %d: { ", id);

        int primeiro = 1;

        for (int vertice = 0; vertice < grafo->numero_vertices; vertice++)
        {
            if (componente[vertice] == id)
            {
                if (!primeiro)
                    printf(", ");

                printf("%s", grafo->nomes[vertice]);
                primeiro = 0;
            }
        }

        printf(" }\n");

        if (componente_eh_ciclica(grafo, componente, id))
            printf("Componente ciclica\n");
        else
            printf("Componente nao ciclica\n");
    }
}

void exibir_grafo_condensado(
    grafo* grafo,
    int componente[],
    int numero_componentes
) {
    int matriz_condensada[numero_componentes][numero_componentes];

    obter_matriz_condensacao(
        grafo,
        componente,
        numero_componentes,
        matriz_condensada
    );

    printf("\nGrafo condensado:\n");

    for (int i = 0; i < numero_componentes; i++)
    {
        for (int j = 0; j < numero_componentes; j++)
        {
            if (matriz_condensada[i][j])
                printf("C%d -> C%d\n", i, j);
        }
    }
}