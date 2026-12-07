/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1162>>
Data        : 07/12/2026
Objetivo    : Organizar os vagões
Dificuldade : <<<>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da lógica>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int contar_trocas(int *vagoes, int l) {
    int trocas = 0;

    
    for (int i = 0; i < l - 1; i++) {
        for (int j = 0; j < l - 1 - i; j++) {
            if (vagoes[j] > vagoes[j + 1]) {
                int temp = vagoes[j];
                vagoes[j] = vagoes[j + 1];
                vagoes[j + 1] = temp;
                trocas++;
            }
        }
    }

    return trocas;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    while (n--) {
        int l;
        scanf("%d", &l);

        
        int *vagoes = (int *)malloc(l * sizeof(int));

        for (int i = 0; i < l; i++) {
            scanf("%d", &vagoes[i]);
        }

        int resultado = contar_trocas(vagoes, l);

        printf("Optimal train swapping takes %d swaps.\n", resultado);

        
        free(vagoes);
    }

    return 0;
}