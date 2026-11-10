/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1062>>
Data        : 27/10/2026
Objetivo    : mover os vagoes corretamente
Dificuldade : <<<Fazer a implementação do algoritmo>>>
Uso de IA   : <<<sim, me ajudou no algoritmo>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *prox;
} No;

typedef struct {
    No *topo;
} Pilha;

void inicializar(Pilha *p) {
    p->topo = NULL;
}

int vazia(Pilha *p) {
    return p->topo == NULL;
}

void push(Pilha *p, int v) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        fprintf(stderr, "Erro de alocacao\n");
        exit(1);
    }
    novo->valor = v;
    novo->prox = p->topo;
    p->topo = novo;
}

void pop(Pilha *p) {
    No *temp = p->topo;
    p->topo = temp->prox;
    free(temp);
}

int topo(Pilha *p) {
    return p->topo->valor;
}

void liberar(Pilha *p) {
    while (!vazia(p))
        pop(p);
}

int main(void) {
    int n;

    while (scanf("%d", &n) == 1 && n != 0) {
        int alvo[1005];
        int x;

        while (scanf("%d", &x) == 1 && x != 0) {
            alvo[0] = x;
            for (int i = 1; i < n; i++)
                scanf("%d", &alvo[i]);

            Pilha estacao;
            inicializar(&estacao);

            int proximo = 1;   
            int ok = 1;

            for (int i = 0; i < n && ok; i++) {
                
                while ((vazia(&estacao) || topo(&estacao) != alvo[i]) && proximo <= n)
                    push(&estacao, proximo++);

                if (!vazia(&estacao) && topo(&estacao) == alvo[i])
                    pop(&estacao);
                else
                    ok = 0;
            }

            printf("%s\n", ok ? "Yes" : "No");
            liberar(&estacao);
        }
        printf("\n");
    }

    return 0;
}