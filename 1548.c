/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1548>>
Data        : 04/12/2026
Objetivo    : Comparar dois vetores e suas posições.
Dificuldade : <<<Ordenar o vetor>>>
Uso de IA   : <<<Nao>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

void ordena_decrescente(int *v, int m) {
    for (int i = 0; i < m - 1; i++) {
        int indice_maior = i;

       
        for (int j = i + 1; j < m; j++) {
            if (*(v + j) > *(v + indice_maior)) {
                indice_maior = j;
            }
        }

        if (indice_maior != i) {
            int temp = *(v + i);
            *(v + i) = *(v + indice_maior);
            *(v + indice_maior) = temp;
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);

    while (n--) {
        int m;
        scanf("%d", &m);

        int *original = (int*) malloc(m * sizeof(int));
        int *ordenado = (int*) malloc(m * sizeof(int));

        for (int i = 0; i < m; i++) {
            scanf("%d", original + i);
            *(ordenado + i) = *(original + i);
        }

        ordena_decrescente(ordenado, m);

        int nao_mudaram = 0;
        for (int i = 0; i < m; i++) {
            if (*(original + i) == *(ordenado + i)) {
                nao_mudaram++;
            }
        }

        printf("%d\n", nao_mudaram);

        free(original);
        free(ordenado);
    }

    return 0;
}