/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1466>>
Data        : 24/11/2026
Objetivo    : Implementação do algoritmo BFS em arvore
Dificuldade : <<<Eu tive dificuldade em implementar a fila com a arvore>>>
Uso de IA   : <<<sim, ela me ajudou com a parte da lógica>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

/* fila (FIFO) de ponteiros para nós da árvore, em lista encadeada */
typedef struct NoFila {
    No *arvore;
    struct NoFila *prox;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
} Fila;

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

No* inserir(No *r, int v) {
    if (r == NULL)
        return criarNo(v);
    if (v < r->valor)
        r->esq = inserir(r->esq, v);
    else
        r->dir = inserir(r->dir, v);
    return r;
}

void inicializar(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

int vazia(Fila *f) {
    return f->inicio == NULL;
}

void enfileirar(Fila *f, No *arvore) {
    NoFila *novo = (NoFila*) malloc(sizeof(NoFila));
    if (novo == NULL) {
        printf("Erro de alocacao\n");
        exit(1);
    }
    novo->arvore = arvore;
    novo->prox = NULL;

    if (f->inicio == NULL) {
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

No* desenfileirar(Fila *f) {
    NoFila *temp = f->inicio;
    No *arvore = temp->arvore;

    f->inicio = temp->prox;
    if (f->inicio == NULL)
        f->fim = NULL;

    free(temp);
    return arvore;
}

/* percurso por nível: visita a raiz, depois os filhos dela, depois os netos... */
void porNivel(No *raiz) {
    if (raiz == NULL) return;

    Fila f;
    inicializar(&f);
    enfileirar(&f, raiz);

    int primeiro = 1;
    while (!vazia(&f)) {
        No *atual = desenfileirar(&f);

        if (!primeiro) printf(" ");
        printf("%d", atual->valor);
        primeiro = 0;

        if (atual->esq != NULL) enfileirar(&f, atual->esq);
        if (atual->dir != NULL) enfileirar(&f, atual->dir);
    }
}

void liberar(No *r) {
    if (r == NULL) return;
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

int main(void) {
    int c, n, x;
    if (scanf("%d", &c) != 1) return 0;

    for (int caso = 1; caso <= c; caso++) {
        if (scanf("%d", &n) != 1) return 0;

        No *raiz = NULL;
        for (int i = 0; i < n; i++) {
            if (scanf("%d", &x) != 1) return 0;
            raiz = inserir(raiz, x);
        }

        printf("Case %d:\n", caso);
        porNivel(raiz);
        printf("\n\n");

        liberar(raiz);
    }

    return 0;
}

