#ifndef COMPONENTES_FORTEMENTE_CONEXAS_H
#define COMPONENTES_FORTEMENTE_CONEXAS_H

#include "algoritmos_grafos.h"
#include <stdio.h>

/* Constrói o digrafo reverso. */
void obter_matriz_transposta(
    grafo* grafo,
    int numero_vertices,
    int matriz_saida[][numero_vertices]
);

/* Executa Kosaraju-Sharir e retorna o número de componentes. */
int obter_componentes_fortemente_conexas(
    grafo* grafo,
    int componente[]
);

/* Verifica se uma componente possui ciclo dirigido. */
int componente_eh_ciclica(
    grafo* grafo,
    int componente[],
    int id_componente
);

/* Constrói a matriz de adjacência da condensação. */
void obter_matriz_condensacao(
    grafo* grafo,
    int componente[],
    int numero_componentes,
    int matriz_saida[][numero_componentes]
);

void exibir_grafo_condensado(
    grafo* grafo,
    int componente[],
    int numero_componentes
);

void exibir_componentes_fortemente_conexas(
    grafo* grafo,
    int componente[],
    int numero_componentes
);

#endif