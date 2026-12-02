#ifndef COMPONENTES_FORTEMENTE_CONEXAS_H
#define COMPONENTES_FORTEMENTE_CONEXAS_H

#include "algoritmos_grafos.h"
#include <stdio.h>

/**
 * @brief constrói o digrafo transposto, invertendo a direção de todos os arcos do grafo original.
 *
 * @param grafo o grafo original a ser transposto
 * @param numero_vertices número de vértices do grafo
 * @param matriz_saida matriz de adjacência onde será armazenado o grafo transposto
 */
void obter_matriz_transposta(
    grafo* grafo,
    int numero_vertices,
    int matriz_saida[][numero_vertices]
);

/**
 * @brief identifica as componentes fortemente conexas utilizando o algoritmo de Kosaraju-Sharir.
 *
 * @param grafo o grafo a ser analisado
 * @param componente vetor que armazenará o identificador da componente de cada vértice
 *
 * @return número de componentes fortemente conexas encontradas
 */
int obter_componentes_fortemente_conexas(
    grafo* grafo,
    int componente[]
);

/**
 * @brief verifica se uma componente fortemente conexa possui pelo menos um ciclo dirigido.
 *
 * @param grafo o grafo a ser analisado
 * @param componente vetor contendo o identificador da componente de cada vértice
 * @param id_componente identificador da componente a ser verificada
 *
 * @return 1 se a componente possuir ciclo dirigido, 0 caso contrário
 */
int componente_eh_ciclica(
    grafo* grafo,
    int componente[],
    int id_componente
);

/**
 * @brief constrói a matriz de adjacência do digrafo condensado, representando cada componente fortemente conexa como um único vértice.
 *
 * @param grafo o grafo original
 * @param componente vetor contendo o identificador da componente de cada vértice
 * @param numero_componentes quantidade de componentes fortemente conexas
 * @param matriz_saida matriz de adjacência da condensação
 */
void obter_matriz_condensacao(
    grafo* grafo,
    int componente[],
    int numero_componentes,
    int matriz_saida[][numero_componentes]
);

/**
 * @brief exibe as conexões entre as componentes fortemente conexas por meio do digrafo condensado.
 *
 * @param grafo o grafo original
 * @param componente vetor contendo o identificador da componente de cada vértice
 * @param numero_componentes quantidade de componentes fortemente conexas
 */
void exibir_grafo_condensado(
    grafo* grafo,
    int componente[],
    int numero_componentes
);

/**
 * @brief exibe as componentes fortemente conexas encontradas, listando os vértices pertencentes a cada uma.
 *
 * @param grafo o grafo original
 * @param componente vetor contendo o identificador da componente de cada vértice
 * @param numero_componentes quantidade de componentes fortemente conexas
 */
void exibir_componentes_fortemente_conexas(
    grafo* grafo,
    int componente[],
    int numero_componentes
);

#endif