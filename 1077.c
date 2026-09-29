/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1077>>
Data        : 23/09/2026
Objetivo    : Transforma uma expressão infixa em pósfixa
Dificuldade : <<<Eu tive muita dificuldade na lógica do problema em si, alem da implemntação do algoritmo>>>
Uso de IA   : <<<SIm, usei bastante IA, ela me ajudou na lógica do problema, na sintaxe e no algoritmo>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct No {
    char valor;
    struct No *prox;
} No;

typedef struct {
    No *topo;
} Pilha;

void inicializar(Pilha *p) {
    p->topo = NULL;
}

void push(Pilha *p, char c) {
    No *novo = (No*) malloc(sizeof(No));
    novo->valor = c;
    novo->prox = p->topo;
    p->topo = novo;
}

char pop(Pilha *p) {
    if (p->topo == NULL) return '\0';
    No *aux = p->topo;
    char valor = aux->valor;
    p->topo = aux->prox;
    free(aux);
    return valor;
}

char peek(Pilha *p) {
    if (p->topo == NULL) return '\0';
    return p->topo->valor;
}

int vazia(Pilha *p) {
    return p->topo == NULL;
}

int precedencia(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int main() {
    int n;
    scanf("%d", &n);
    getchar();

    char expr[305];
    while (n--) {
        fgets(expr, sizeof(expr), stdin);
        expr[strcspn(expr, "\n")] = '\0';

        Pilha p;
        inicializar(&p);

        char saida[605];
        int s = 0;

        for (int i = 0; expr[i] != '\0'; i++) {
            char c = expr[i];

            if (isalnum(c)) {
                saida[s++] = c;
            }
            else if (c == '(') {
                push(&p, c);
            }
            else if (c == ')') {
                while (!vazia(&p) && peek(&p) != '(') {
                    saida[s++] = pop(&p);
                }
                pop(&p); // descarta o '('
            }
            else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
                while (!vazia(&p) && peek(&p) != '(' &&
                       (precedencia(peek(&p)) > precedencia(c) ||
                        (precedencia(peek(&p)) == precedencia(c) && c != '^'))) {
                    saida[s++] = pop(&p);
                }
                push(&p, c);
            }
        }

        while (!vazia(&p)) {
            saida[s++] = pop(&p);
        }

        saida[s] = '\0';
        printf("%s\n", saida);
    }

    return 0;
}