/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1080>>
Data        : 19/08/2026
Objetivo    : achar o maior elemento de um vetor
Dificuldade : <<<Qual foi o principal desafio neste problema?>>>
Uso de IA   : <<<Não>>>
-------------------------------------------------------------------------- */
#include <stdio.h>


int main(){
    int maior, posicao;
    int X[100];
    //ler 100 numeros
    for(int i = 0; i < 100; i++){
        scanf("%d", &X[i]);
    }
    //inicializar as variaveis
    maior = X[0];
    posicao = 0;
    //checar qual é o maior
    for(int i = 0; i < 100;i++ ){
        if(X[i] > maior){
            maior = X[i];
            posicao = i +1;
        }
    }
    //printar
    printf("%d\n", maior);
    printf("%d\n", posicao);

}