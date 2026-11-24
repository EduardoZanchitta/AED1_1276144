/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1082>>
Data        : 24/11/2026
Objetivo    : Conexo e desconexo, fazer os grupamentos e retornar a ordem que as letras estão ordenadas
Dificuldade : <<<Eu tive dificuldade em implementar a ideia de posfixo, e a implementação de arvores>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da lógica>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <string.h>

typedef struct {
    int v;               /* quantidade de vértices */
    int adj[26][26];     /* adj[u][w] = 1 se existe aresta entre u e w */
    int comp[26];        /* comp[u] = número do componente de u, ou -1 */
} Grafo;

void inicializar(Grafo *g, int v) {
    g->v = v;
    memset(g->adj, 0, sizeof(g->adj));
    for (int i = 0; i < v; i++)
        g->comp[i] = -1;
}

void adicionarAresta(Grafo *g, int a, int b) {
    g->adj[a][b] = 1;
    g->adj[b][a] = 1;
}

/* marca com o número k todos os vértices alcançáveis a partir de u */
void dfs(Grafo *g, int u, int k) {
    g->comp[u] = k;
    for (int w = 0; w < g->v; w++)
        if (g->adj[u][w] && g->comp[w] == -1)
            dfs(g, w, k);
}

/* imprime os componentes e devolve quantos são */
int listarComponentes(Grafo *g) {
    int total = 0;
    for (int i = 0; i < g->v; i++) {
        if (g->comp[i] != -1) continue;   /* já pertence a um componente */

        dfs(g, i, total);

        for (int j = 0; j < g->v; j++)
            if (g->comp[j] == total)
                printf("%c,", 'a' + j);
        printf("\n");

        total++;
    }
    return total;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int caso = 1; caso <= n; caso++) {
        int v, e;
        if (scanf("%d %d", &v, &e) != 2) return 0;

        Grafo g;
        inicializar(&g, v);

        for (int i = 0; i < e; i++) {
            char a, b;
            if (scanf(" %c %c", &a, &b) != 2) return 0;
            adicionarAresta(&g, a - 'a', b - 'a');
        }

        printf("Case #%d:\n", caso);
        int total = listarComponentes(&g);
        printf("%d connected components\n\n", total);
    }

    return 0;
}