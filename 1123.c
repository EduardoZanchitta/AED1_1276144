/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1123>>
Data        : 07/12/2026
Objetivo    : ligar as rotas entre as cidades
Dificuldade : <<<Eu tive dificuldade em implementar o grafo>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da lógica>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdbool.h>

#define MAX 255
#define INF 1000000000

int grafo[MAX][MAX];
int dist[MAX];
bool visitado[MAX];

int dijkstra(int n, int origem, int destino) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visitado[i] = false;
    }

    dist[origem] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;
        int menor_dist = INF;

        
        for (int j = 0; j < n; j++) {
            if (!visitado[j] && dist[j] < menor_dist) {
                menor_dist = dist[j];
                u = j;
            }
        }

        if (u == -1 || u == destino) break;
        visitado[u] = true;

        
        for (int v = 0; v < n; v++) {
            if (!visitado[v] && grafo[u][v] != INF) {
                if (dist[u] + grafo[u][v] < dist[v]) {
                    dist[v] = dist[u] + grafo[u][v];
                }
            }
        }
    }

    return dist[destino];
}

int main() {
    int n, m, c, k;

    while (scanf("%d %d %d %d", &n, &m, &c, &k) && (n || m || c || k)) {
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                grafo[i][j] = INF;
            }
        }

        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

           
            if (u < c && v < c) {
                if (u + 1 == v) grafo[u][v] = p;
                else if (v + 1 == u) grafo[v][u] = p;
            }
            
            else if (u < c && v >= c) {
                grafo[v][u] = p;
            }
            
            else if (v < c && u >= c) {
                grafo[u][v] = p;
            }
            
            else {
                grafo[u][v] = p;
                grafo[v][u] = p;
            }
        }

        printf("%d\n", dijkstra(n, k, c - 1));
    }

    return 0;
}