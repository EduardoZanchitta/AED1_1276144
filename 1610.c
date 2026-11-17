/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1610>>
Data        : 17/11/2026
Objetivo    : Transforma uma expressão infixa em pósfixa
Dificuldade : <<<Eu tive muita dificuldade na lógica do problema em si, alem da implementação do algoritmo>>>
Uso de IA   : <<<Sim, usei bastante IA, ela me ajudou na lógica do problema, na sintaxe e no algoritmo>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    while (t--) {
        int n, m;
        if (scanf("%d %d", &n, &m) != 2) return 0;

        int *cabeca  = (int*) malloc((n + 1) * sizeof(int));
        int *grau    = (int*) calloc(n + 1, sizeof(int));  
        int *fila    = (int*) malloc((n + 1) * sizeof(int));
        int *prox    = (int*) malloc((m + 1) * sizeof(int));
        int *destino = (int*) malloc((m + 1) * sizeof(int));
        if (!cabeca || !grau || !fila || !prox || !destino) {
            fprintf(stderr, "Erro de alocacao\n");
            exit(1);
        }

        for (int i = 1; i <= n; i++)
            cabeca[i] = -1;

        for (int e = 0; e < m; e++) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) return 0;
            destino[e] = b;
            prox[e] = cabeca[a];
            cabeca[a] = e;
            grau[b]++;
        }

        
        int inicio = 0, fim = 0;
        for (int i = 1; i <= n; i++)
            if (grau[i] == 0)
                fila[fim++] = i;

        int processados = 0;
        while (inicio < fim) {
            int u = fila[inicio++];
            processados++;
            for (int e = cabeca[u]; e != -1; e = prox[e]) {
                int v = destino[e];
                if (--grau[v] == 0)
                    fila[fim++] = v;
            }
        }

        printf("%s\n", processados < n ? "SIM" : "NAO");

        free(cabeca);
        free(grau);
        free(fila);
        free(prox);
        free(destino);
    }

    return 0;
}