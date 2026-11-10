/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1195>>
Data        : 10/11/2026
Objetivo    : para cada entrada que eu der, o algoritmo deve retornar o percurso pos, in e prefixo, evidenciando cada um
Dificuldade : <<<Eu tive dificuldade em implementar a ideia de posfixo, e a implementação de arvores>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da lógica>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No* criarNo(int valor) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de alocacao\n");
        exit(1);
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* insere v na árvore de raiz r e devolve a (possivelmente nova) raiz */
No* inserir(No *r, int v) {
    if (r == NULL)
        return criarNo(v);
    if (v < r->valor)
        r->esq = inserir(r->esq, v);
    else
        r->dir = inserir(r->dir, v);
    return r;
}

void prefixo(No *r) {
    if (r == NULL) return;
    printf(" %d", r->valor);
    prefixo(r->esq);
    prefixo(r->dir);
}

void infixo(No *r) {
    if (r == NULL) return;
    infixo(r->esq);
    printf(" %d", r->valor);
    infixo(r->dir);
}

void posfixo(No *r) {
    if (r == NULL) return;
    posfixo(r->esq);
    posfixo(r->dir);
    printf(" %d", r->valor);
}

void liberar(No *r) {
    if (r == NULL) return;
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

int main(void) {
    int c, n, x;
    scanf("%d", &c);

    for (int caso = 1; caso <= c; caso++) {
        scanf("%d", &n);

        No *raiz = NULL;
        for (int i = 0; i < n; i++) {
            scanf("%d", &x);
            raiz = inserir(raiz, x);
        }

        printf("Case %d:\n", caso);

        printf("Pre.:");
        prefixo(raiz);
        printf("\n");

        printf("In..:");
        infixo(raiz);
        printf("\n");

        printf("Post:");
        posfixo(raiz);
        printf("\n");

        printf("\n");

        liberar(raiz);
    }

    return 0;
}