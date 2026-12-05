/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1025>>
Data        : 04/12/2026
Objetivo    : encontrar o numero na sequencia
Dificuldade : <<<a ordenação do vetor>>>
Uso de IA   : <<<Sim, usei a IA para me auxiliar na sintaxe do qsort>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>


int compara(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}


int busca_binaria(int *m, int n, int alvo) {
    int esq = 0;
    int dir = n - 1;
    int resultado = -1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        int valor_meio = *(m + meio);

        if (valor_meio == alvo) {
            resultado = meio; 
            dir = meio - 1;   
        } else if (valor_meio < alvo) {
            esq = meio + 1;
        } else {
            dir = meio - 1;
        }
    }

    return resultado;
}

int main() {
    int n, q, caso = 1;

   
    while (scanf("%d %d", &n, &q) == 2 && (n != 0 || q != 0)) {
        int *m = (int*) malloc(n * sizeof(int));

        
        for (int i = 0; i < n; i++) {
            scanf("%d", m + i);
        }

        
        qsort(m, n, sizeof(int), compara);

        
        printf("CASE# %d:\n", caso++);

        
        for (int j = 0; j < q; j++) {
            int alvo;
            scanf("%d", &alvo);

            int pos = busca_binaria(m, n, alvo);

            if (pos != -1) {
                printf("%d found at %d\n", alvo, pos + 1); 
            } else {
                printf("%d not found\n", alvo);
            }
        }

        
        free(m);
    }

    return 0;
}