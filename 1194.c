/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1194>>
Data        : 27/10/2026
Objetivo    : para cada entrada que eu der, o algoritmo deve retornar o percurso posfixo
Dificuldade : <<<Eu tive dificuldade em implementar a ideia de posfixo, e a implementação de arvores>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da sintaxe>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    char letra;
    struct No *esq;
    struct No *dir;
} No;

static char pre[64], in[64];
static int idx; /* próximo caractere da prefixa a ser usado como raiz */

static int buscar(int ini, int fim, char c) {
    for (int i = ini; i <= fim; i++)
        if (in[i] == c) return i;
    return -1;
}

static No* criarNo(char letra) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de alocacao\n");
        exit(1);
    }
    novo->letra = letra;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* constrói a subárvore cuja infixa é in[ini..fim] */
static No* construir(int ini, int fim) {
    if (ini > fim) return NULL;

    No *raiz = criarNo(pre[idx++]);
    int pos = buscar(ini, fim, raiz->letra);

    raiz->esq = construir(ini, pos - 1);
    raiz->dir = construir(pos + 1, fim);
    return raiz;
}

static void imprimirPosfixa(No *r) {
    if (r == NULL) return;
    imprimirPosfixa(r->esq);
    imprimirPosfixa(r->dir);
    putchar(r->letra);
}

static void liberar(No *r) {
    if (r == NULL) return;
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

int main(void) {
    int c, n;
    scanf("%d", &c);
    while (c--) {
        scanf("%d %s %s", &n, pre, in);
        idx = 0;

        No *raiz = construir(0, n - 1);
        imprimirPosfixa(raiz);
        putchar('\n');
        liberar(raiz);
    }
    return 0;
}