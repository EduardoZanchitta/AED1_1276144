/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1200>>
Data        : 24/11/2026
Objetivo    : Fazer um hub em que eu consiga retornar, pos, in, pre, buscar uma letra e remover uma letra interativamente
Dificuldade : <<<Eu tive dificuldade em implementar a ideia de posfixo, e a implementação de arvores>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da lógica>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char letra;
    struct No *esq;
    struct No *dir;
} No;

int primeiro; /* 1 enquanto nenhuma letra foi impressa na linha atual */

No* criarNo(char letra) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de alocacao\n");
        exit(1);
    }
    novo->letra = letra;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* insere c na árvore de raiz r e devolve a raiz; letra repetida é ignorada */
No* inserir(No *r, char c) {
    if (r == NULL)
        return criarNo(c);
    if (c < r->letra)
        r->esq = inserir(r->esq, c);
    else if (c > r->letra)
        r->dir = inserir(r->dir, c);
    return r;
}

int buscar(No *r, char c) {
    if (r == NULL) return 0;
    if (c == r->letra) return 1;
    if (c < r->letra) return buscar(r->esq, c);
    return buscar(r->dir, c);
}

/* imprime a letra, com espaço antes de todas menos da primeira */
void imprimirLetra(char c) {
    if (!primeiro) printf(" ");
    printf("%c", c);
    primeiro = 0;
}

void prefixa(No *r) {
    if (r == NULL) return;
    imprimirLetra(r->letra);
    prefixa(r->esq);
    prefixa(r->dir);
}

void infixa(No *r) {
    if (r == NULL) return;
    infixa(r->esq);
    imprimirLetra(r->letra);
    infixa(r->dir);
}

void posfixa(No *r) {
    if (r == NULL) return;
    posfixa(r->esq);
    posfixa(r->dir);
    imprimirLetra(r->letra);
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
    char letra;

    while (scanf("%15s", comando) == 1) {
        if (strcmp(comando, "I") == 0) {
            scanf(" %c", &letra);
            raiz = inserir(raiz, letra);
        } else if (strcmp(comando, "P") == 0) {
            scanf(" %c", &letra);
            printf("%c %s\n", letra, buscar(raiz, letra) ? "existe" : "nao existe");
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