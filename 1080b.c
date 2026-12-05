/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1080b>>
Data        : 19/08/2026
Objetivo    : Ler dois valores inteiros e mostrar o maior.
Dificuldade : <<<Fazer com alocação dinamica>>>
Uso de IA   : <<<sim>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(){
    int n = 100;
    int maior, posicao;

    int *X = malloc(n * sizeof(int));
    if(X == NULL){
        printf(stderr, "Erro de alocacao\n");
        return 1;
    }

    //ler os numeros
    for(int i = 0; i < n; i++){
        scanf("%d", &X[i]);
    }

    //inicializar as variaveis (posicao ja comeca em 1, coerente com o +1 usado abaixo)
    maior = X[0];
    posicao = 1;

    //checar qual é o maior
    for(int i = 1; i < n; i++){
        if(X[i] > maior){
            maior = X[i];
            posicao = i + 1;
        }
    }

    //printar
    printf("%d\n", maior);
    printf("%d\n", posicao);

    free(X);

    return 0;
}