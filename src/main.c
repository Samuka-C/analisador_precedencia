#include <logger.h>
#include <grafos.h>
#include <leitor_grafo.h>
#include <algoritmos_grafos.h>
#include <componentes_fortemente_conexas.h>

#include <stdio.h>
#include <dirent.h>
#include <string.h>

#define NUMERO_PROCESSADORES_TESTE 4

void escrever_ordem_topologica(grafo* grafo, int ordem_topologica[])
{
    for (int index = 0; index < grafo->numero_vertices; index++)
    {
        printf("%d | %s\n", index, grafo->nomes[ordem_topologica[index]]);
    }
}

void escrever_matriz_topologica(grafo* grafo, int numero_colunas, int matriz_topologica[][numero_colunas])
{
    for (int linha = 0; linha < grafo->numero_vertices; linha++)
    {
        if (matriz_topologica[linha][0] == -1)
            return;

        printf("%d | ", linha);

        for (int coluna = 0; coluna < numero_colunas; coluna++)
        {
            int vertice = matriz_topologica[linha][coluna];

            if (vertice == -1)
                break;

            if (coluna != 0)
                printf(", ");

            printf("%s", grafo->nomes[vertice]);
        }

        printf("\n");
    }
}

void analisar_grafo(grafo* grafo)
{
    int ciclo = detectar_ciclo(grafo);

    printf("grafo de tarefas:\n");
    printar_grafo(grafo);

    printf("\n");

    /*
     * Identificar componentes fortemente conexas.
     */
    int componente[grafo->numero_vertices];

    int numero_componentes =
        obter_componentes_fortemente_conexas(grafo, componente);

    if (numero_componentes < 0)
    {
        log_error("erro ao identificar componentes fortemente conexas");
        return;
    }

    printf("componentes fortemente conexas:\n");

    exibir_componentes_fortemente_conexas(
        grafo,
        componente,
        numero_componentes
    );

    /*
     * Construir e exibir a condensação.
     */
    exibir_grafo_condensado(
        grafo,
        componente,
        numero_componentes
    );

    printf("\n");

    if (ciclo)
    {
        printf("CICLO: existe\n");
        printf("nao eh possivel encontrar uma ordem topologica\n\n");
        return;
    }

    printf("CICLO: nao existe\n\n");

    int vertices_ordenados[grafo->numero_vertices];
    int vertices_ordenados_matriz[grafo->numero_vertices][NUMERO_PROCESSADORES_TESTE];

    obter_ordem_topologica(grafo, vertices_ordenados);
    obter_matriz_topologica(grafo, NUMERO_PROCESSADORES_TESTE, vertices_ordenados_matriz);

    printf("ordem topologica:\n");
    escrever_ordem_topologica(grafo, vertices_ordenados);

    printf("\n");

    printf("ordem de processamento para tempo minimo com %d processadores:\n", NUMERO_PROCESSADORES_TESTE);
    escrever_matriz_topologica(grafo, NUMERO_PROCESSADORES_TESTE, vertices_ordenados_matriz);

    printf("\n");
}

int main()
{
    DIR* dir = opendir("grafos_teste");

    struct dirent* entrada;

    while ((entrada = readdir(dir)) != NULL)
    {
        const char* nome = entrada->d_name;
        char* extensao = strrchr(nome, '.');

        if (extensao == NULL || strcmp(extensao, ".txt") != 0)
            continue;

        *extensao = '\0';
        
        grafo* grafo = ler_grafo(nome);

        printf("%s:\n", nome);
        analisar_grafo(grafo);
    }

    return 0;
}