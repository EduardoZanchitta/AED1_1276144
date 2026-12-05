/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1172>>
Data        : 04/12/2026
Objetivo    : Alocação dinamica de matriz.
Dificuldade : <<<indices para potencias de 2>>>
Uso de IA   : <<<Sim, usei para pegar um insight dos indices da mariz>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, j, w, maior, k;
    int **m;

    while (scanf("%d", &n) == 1 && n != 0) {
        // aloca n linhas, cada uma com n colunas
        m = (int **) malloc(n * sizeof(int *));
        for (i = 0; i < n; i++)
            *(m + i) = (int *) malloc(n * sizeof(int));

        // preenche: 2^(i+j)
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                *(*(m + i) + j) = 1 << (i + j);

        // largura = nº de dígitos do maior elemento (canto inferior direito)
        maior = *(*(m + n - 1) + n - 1);
        w = 0;
        for (k = maior; k > 0; k /= 10)
            w++;

        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (j > 0)
                    printf(" ");
                printf("%*d", w, *(*(m + i) + j));
            }
            printf("\n");
        }
        printf("\n");

        // libera na ordem inversa: primeiro as linhas, depois o vetor de ponteiros
        for (i = 0; i < n; i++)
            free(*(m + i));
        free(m);
    }

    return 0;
}