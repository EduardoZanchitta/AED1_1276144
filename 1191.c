/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1191>>
Data        : 04/12/2026
Objetivo    : A partir da prefixa e da infixa, retornar o posfixo.
Dificuldade : <<<Pouca>>>
Uso de IA   : <<<Não>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char letra;
    struct No *esq;
    struct No *dir;
} No;


typedef struct {
    const char *pre;   
    const char *in;    
    int idx;           
} Contexto;

No* criarNo(char letra) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        fprintf(stderr, "Erro de alocacao\n");
        exit(1);
    }
    novo->letra = letra;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

int buscar(const char *in, int ini, int fim, char c) {
    for (int i = ini; i <= fim; i++)
        if (in[i] == c) return i;
    return -1;
}

No* construir(Contexto *ctx, int ini, int fim) {
    if (ini > fim) return NULL;

    No *raiz = criarNo(ctx->pre[ctx->idx++]);
    int pos = buscar(ctx->in, ini, fim, raiz->letra);

    raiz->esq = construir(ctx, ini, pos - 1);
    raiz->dir = construir(ctx, pos + 1, fim);
    return raiz;
}

void imprimirPosfixa(No *r) {
    if (r == NULL) return;
    imprimirPosfixa(r->esq);
    imprimirPosfixa(r->dir);
    putchar(r->letra);
}

void liberar(No *r) {
    if (r == NULL) return;
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

int main(void) {
    char pre[32], in[32];

    while (scanf("%31s %31s", pre, in) == 2) {
        Contexto ctx = { pre, in, 0 };

        No *raiz = construir(&ctx, 0, (int) strlen(pre) - 1);
        imprimirPosfixa(raiz);
        putchar('\n');
        liberar(raiz);
    }

    return 0;
}