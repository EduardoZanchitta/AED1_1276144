/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1201>>
Data        : 2/12/2026
Objetivo    : hub interativo de adicionar e retirar elementos de uma arvore, alem de printar pos, in e prefixo.
Dificuldade : <<<Muito trabalhoso>>>
Uso de IA   : <<<Nao>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

int primeiro; /* 1 enquanto nenhum número foi impresso na linha atual */

No* criarNo(int valor) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        fprintf(stderr, "Erro de alocacao\n");
        exit(1);
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* insere v e devolve a raiz; valor repetido é ignorado */
No* inserir(No *r, int v) {
    if (r == NULL)
        return criarNo(v);
    if (v < r->valor)
        r->esq = inserir(r->esq, v);
    else if (v > r->valor)
        r->dir = inserir(r->dir, v);
    return r;
}

int buscar(No *r, int v) {
    if (r == NULL) return 0;
    if (v == r->valor) return 1;
    if (v < r->valor) return buscar(r->esq, v);
    return buscar(r->dir, v);
}

/* remove v (se existir) e devolve a raiz da subárvore */
No* remover(No *r, int v) {
    if (r == NULL) return NULL;   /* não existe: nada a fazer */

    if (v < r->valor) {
        r->esq = remover(r->esq, v);
    } else if (v > r->valor) {
        r->dir = remover(r->dir, v);
    } else {
        /* achou o nó a remover */
        if (r->esq == NULL) {            /* 0 ou 1 filho (direito) */
            No *filho = r->dir;
            free(r);
            return filho;
        }
        if (r->dir == NULL) {            /* 1 filho (esquerdo) */
            No *filho = r->esq;
            free(r);
            return filho;
        }
        /* 2 filhos: o antecessor (maior da esquerda) ocupa o lugar */
        No *antecessor = r->esq;
        while (antecessor->dir != NULL)
            antecessor = antecessor->dir;
        r->valor = antecessor->valor;
        r->esq = remover(r->esq, antecessor->valor);
    }
    return r;
}

/* imprime o número, com espaço antes de todos menos do primeiro */
void imprimirNumero(int x) {
    if (!primeiro) printf(" ");
    printf("%d", x);
    primeiro = 0;
}

void prefixa(No *r) {
    if (r == NULL) return;
    imprimirNumero(r->valor);
    prefixa(r->esq);
    prefixa(r->dir);
}

void infixa(No *r) {
    if (r == NULL) return;
    infixa(r->esq);
    imprimirNumero(r->valor);
    infixa(r->dir);
}

void posfixa(No *r) {
    if (r == NULL) return;
    posfixa(r->esq);
    posfixa(r->dir);
    imprimirNumero(r->valor);
}

void liberar(No *r) {
    if (r == NULL) return;
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

int main(void) {
    No *raiz = NULL;
    char comando[16];
    int n;

    while (scanf("%15s", comando) == 1) {
        if (strcmp(comando, "I") == 0) {
            if (scanf("%d", &n) != 1) break;
            raiz = inserir(raiz, n);
        } else if (strcmp(comando, "R") == 0) {
            if (scanf("%d", &n) != 1) break;
            raiz = remover(raiz, n);
        } else if (strcmp(comando, "P") == 0) {
            if (scanf("%d", &n) != 1) break;
            printf("%d %s\n", n, buscar(raiz, n) ? "existe" : "nao existe");
        } else if (strcmp(comando, "INFIXA") == 0) {
            primeiro = 1;
            infixa(raiz);
            printf("\n");
        } else if (strcmp(comando, "PREFIXA") == 0) {
            primeiro = 1;
            prefixa(raiz);
            printf("\n");
        } else if (strcmp(comando, "POSFIXA") == 0) {
            primeiro = 1;
            posfixa(raiz);
            printf("\n");
        }
    }

    liberar(raiz);
    return 0;
}