/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1383b>>
Data        : 28/08/2026
Objetivo    : Exercicio 1383 com alocação dinamica
Dificuldade : <<<Muito dificl a conversao de matriz estatica para dinamica?>>>
Uso de IA   : <<<sim>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int **sudoku;

int Linha(int x){
    int numeros[10];

    for(int i = 0; i < 10; ++i){
        numeros[i] = 0;
    }

    for(int i = 0; i < 9; ++i){
        int v = sudoku[x][i];
        if(v == 0) continue;
        if(numeros[v])   return 0;
        numeros[v] += 1;
    }

    return 1;
}

int Coluna(int x){
    int numeros[10];

    for(int i = 0; i < 10; ++i){
        numeros[i] = 0;
    }

    for(int i = 0; i < 9; ++i){
        int v = sudoku[i][x];
        if(v == 0) continue;
        if(numeros[v])   return 0;
        numeros[v] += 1;
    }

    return 1;
}

int Quadrado(int x){
    int numeros[10];
    int linha = 3*(x/3), coluna = 3*(x%3);

    for(int i = 0; i < 10; ++i){
        numeros[i] = 0;
    }

    for(int i = 0; i < 3; ++i){
        for(int j = 0; j < 3; ++j){
            int v = sudoku[linha + i][coluna + j];
            if(v == 0) continue;
            if(numeros[v])  return 0;
            numeros[v] += 1;
        }
    }

    return 1;
}

int alocarSudoku(){
    sudoku = malloc(9 * sizeof(int*));
    if(sudoku == NULL) return 0;

    for(int i = 0; i < 9; ++i){
        sudoku[i] = malloc(9 * sizeof(int));
        if(sudoku[i] == NULL){
            for(int j = 0; j < i; ++j) free(sudoku[j]);
            free(sudoku);
            return 0;
        }
    }

    return 1;
}

void liberarSudoku(){
    for(int i = 0; i < 9; ++i){
        free(sudoku[i]);
    }
    free(sudoku);
}

int main(){
    int n;
    char* resposta;

    scanf("%d", &n);

    for(int k = 1; k <= n; ++k){
        if(!alocarSudoku()){
            fprintf(stderr, "Erro de alocacao\n");
            return 1;
        }

        for(int i = 0; i < 9; ++i){
            for(int j = 0; j < 9; ++j){
                scanf("%d", &sudoku[i][j]);
            }
        }

        printf("Instancia %d\n", k);

        resposta = "SIM";
        for(int i = 0; i < 9; ++i){
            if(!Linha(i) || !Coluna(i) || !Quadrado(i)){
                resposta = "NAO";
                break;
            }
        }

        printf("%s\n\n", resposta);

        liberarSudoku();
    }

    return 0;
}