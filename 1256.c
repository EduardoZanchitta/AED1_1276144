/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1256>>
Data        : 07/12/2026
Objetivo    : implementação de uma tabela hash
Dificuldade : <<<Eu tive dificuldade em implementar a ideia da tabela >>>
Uso de IA   : <<<sim, ela me ajudou com a parte da lógica>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *prox;
} No;

void inserir(No **cabeca, No **cauda, int idx, int valor) {
    No *novo = (No *)malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = NULL;

    if (cabeca[idx] == NULL) {
        cabeca[idx] = novo;
        cauda[idx] = novo;
    } else {
        cauda[idx]->prox = novo;
        cauda[idx] = novo;
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int caso = 0; caso < n; caso++) {
        if (caso > 0) printf("\n"); 

        int m, c;
        scanf("%d %d", &m, &c);

        
        No **cabeca = (No **)calloc(m, sizeof(No *));
        No **cauda = (No **)calloc(m, sizeof(No *));

        for (int i = 0; i < c; i++) {
            int chave;
            scanf("%d", &chave);
            int idx = chave % m;
            inserir(cabeca, cauda, idx, chave);
        }

        
        for (int i = 0; i < m; i++) {
            printf("%d -> ", i);
            No *atual = cabeca[i];
            while (atual != NULL) {
                printf("%d -> ", atual->valor);
                atual = atual->prox;
            }
            printf("\\\n");
        }

        
        for (int i = 0; i < m; i++) {
            No *atual = cabeca[i];
            while (atual != NULL) {
                No *temp = atual;
                atual = atual->prox;
                free(temp);
            }
        }
        free(cabeca);
        free(cauda);
    }

    return 0;
}