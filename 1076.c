/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1076>>
Data        : 07/12/2026
Objetivo    : Desenhar um labirinto e encontrar sua solução
Dificuldade : <<<Eu tive dificuldade em implementar a busca>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da lógica>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int movimentos;

void dfs(int u, int v, bool **adj, bool *visitado) {
    visitado[u] = true;

    for (int i = 0; i < v; i++) {
        if (adj[u][i] && !visitado[i]) {
            movimentos += 2;
            dfs(i, v, adj, visitado);
        }
    }
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    while (t--) {
        int inicio, v, a;
        scanf("%d", &inicio);
        scanf("%d %d", &v, &a);

        
        bool *visitado = (bool *)calloc(v, sizeof(bool));

        
        bool **adj = (bool **)malloc(v * sizeof(bool *));
        for (int i = 0; i < v; i++) {
            adj[i] = (bool *)calloc(v, sizeof(bool));
        }

       
        for (int i = 0; i < a; i++) {
            int orig, dest;
            scanf("%d %d", &orig, &dest);
            adj[orig][dest] = true;
            adj[dest][orig] = true;
        }

        movimentos = 0;
        dfs(inicio, v, adj, visitado);

        printf("%d\n", movimentos);

        
        for (int i = 0; i < v; i++) {
            free(adj[i]);
        }
        free(adj);
        free(visitado);
    }

    return 0;
}