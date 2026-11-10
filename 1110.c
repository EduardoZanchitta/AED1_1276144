/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1110>>
Data        : 03/09/2026
Objetivo    : fazer uma lista encadeada que remove e adiciona cartas de um deck
Dificuldade : <<<Eu tive dificuldade em implementar as lista encadeadas>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da sintaxe>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *prox;
} Node;

typedef struct {
    Node *inicio;
    Node *fim;
} Fila;

void inicializar(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

void enfileirar(Fila *f, int valor) {
    Node *novo;

    novo = (Node *) malloc(sizeof(Node));

    novo->valor = valor;
    novo->prox = NULL;

    if (f->inicio == NULL) {
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

int desenfileirar(Fila *f) {
    Node *temp;
    int valor;

    temp = f->inicio;
    valor = temp->valor;

    f->inicio = f->inicio->prox;

    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    free(temp);

    return valor;
}

int main() {
    int n;
    int carta;
    Fila baralho;

    while (scanf("%d", &n) == 1 && n != 0) {

        inicializar(&baralho);

        for (int i = 1; i <= n; i++) {
            enfileirar(&baralho, i);
        }

        printf("Discarded cards:");

        while (baralho.inicio != baralho.fim) {

            carta = desenfileirar(&baralho);
            printf(" %d", carta);

            if (baralho.inicio != baralho.fim) {
                printf(",");
            }

            carta = desenfileirar(&baralho);
            enfileirar(&baralho, carta);
        }

        printf("\n");
        printf("Remaining card: %d\n", baralho.inicio->valor);

        desenfileirar(&baralho);
    }

    return 0;
}