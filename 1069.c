/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1069>>
Data        : 20/08/2026
Objetivo    : retirar diamantes(< >) de uma pilha.
Dificuldade : <<<Quase nenhuma>>>
Uso de IA   : <<<Não>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    char dado;
    struct No *prox;
} No;

typedef struct {
    No *topo;
} Pilha;

void inicializa(Pilha *p) {
    p->topo = NULL;
}

int vazia(Pilha *p) {
    return p->topo == NULL;
}

void push(Pilha *p, char c) {
    No *novo = (No*) malloc(sizeof(No));
    novo->dado = c;
    novo->prox = p->topo;
    p->topo = novo;
}

void pop(Pilha *p) {
    if (!vazia(p)) {
        No *aux = p->topo;
        p->topo = aux->prox;
        free(aux);
    }
}

// Libera eventuais '<' que sobraram sem fechar ao final da string
void libera_pilha(Pilha *p) {
    while (!vazia(p)) {
        pop(p);
    }
}

int main() {
    int n;
    char linha[1005];
    Pilha p;

    scanf("%d", &n);

    while (n--) {
        scanf("%s", linha);
        inicializa(&p);
        int diamantes = 0;

        for (int i = 0; linha[i] != '\0'; i++) {
            if (linha[i] == '<') {
                push(&p, '<');
            } else if (linha[i] == '>' && !vazia(&p)) {
                pop(&p);
                diamantes++;
            }
        }

        printf("%d\n", diamantes);
        libera_pilha(&p); // Evita vazamento de memória entre casos de teste
    }

    return 0;
}