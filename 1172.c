/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1178>>
Data        : 2/12/2026
Objetivo    : implementar um vetor de forma dinamica.
Dificuldade : <<<Ponteiro>>>
Uso de IA   : <<<Não>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(){
    int *x = (int *) malloc(10* sizeof(int));

    for(int i = 0 ; i < 10; i++){
        scanf("%d", x + i);
        if(*(x+i) < 0){
            *(x+i) = 1;
        }
    }

    for(int i = 0 ; i < 10 ; i++){
        printf("X[%d] = %d \n", i, *(x+i));
    }

    free(x);
    return 0;
}