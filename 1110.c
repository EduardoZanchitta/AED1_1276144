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
    struct Node* prox;
} Node;

typedef struct {
    Node* inicio;
    Node* fim;
} Fila;

void inicializarFilaVazia(Fila* f){
    f->inicio = NULL;
    f->fim = NULL;
}

void enfileirar(Fila* f, int valor){
    Node* novo = malloc(sizeof(Node));
    if(novo == NULL){
        fprintf(stderr, "Erro de alocacao\n");
        exit(1);
    }
    novo->valor = valor;
    novo->prox = NULL;

    if(f->inicio == NULL){
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

int desenfileirar(Fila* f){
    Node* temp = f->inicio;
    int valor = temp->valor;

    f->inicio = f->inicio->prox;
    if(f->inicio == NULL){
        f->fim = NULL;
    }

    free(temp);
    return valor;
}

int filaComUmElemento(Fila* f){
    return f->inicio != NULL && f->inicio == f->fim;
}

void liberarFila(Fila* f){
    while(f->inicio != NULL){
        desenfileirar(f);
    }
}

int main(){
    int n;

    while(scanf("%d", &n) == 1 && n != 0){
        Fila baralho, descartadas;
        inicializarFilaVazia(&baralho);
        inicializarFilaVazia(&descartadas);

        for(int i = 1; i <= n; ++i){
            enfileirar(&baralho, i);
        }

        while(!filaComUmElemento(&baralho)){
            int descarte = desenfileirar(&baralho);
            enfileirar(&descartadas, descarte);

            if(!filaComUmElemento(&baralho)){
                int move = desenfileirar(&baralho);
                enfileirar(&baralho, move);
            }
        }

        printf("Discarded cards:");
        Node* atual = descartadas.inicio;
        while(atual != NULL){
            printf(" %d", atual->valor);
            if(atual->prox != NULL){
                printf(",");
            }
            atual = atual->prox;
        }
        printf("\n");

        printf("Remaining card: %d\n", baralho.inicio->valor);

        liberarFila(&baralho);
        liberarFila(&descartadas);
    }

    return 0;
}