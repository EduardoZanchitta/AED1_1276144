/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1068>>
Data        : 03/09/2026
Objetivo    : verificar se uma dada expressao fecha corretamente os parenteses.
Dificuldade : <<<Fazer a implementação da pilha>>>
Uso de IA   : <<<sim, me ajudou no algoritmo>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <string.h>

#define MAX 1005

// Estrutura da Pilha
typedef struct {
    char dados[MAX];
    int topo;
} Pilha;

void inicializar(Pilha *p) {
    p->topo = -1;
}

void empilhar(Pilha *p, char c) {
    p->topo++;
    p->dados[p->topo] = c;
}

void desempilhar(Pilha *p) {
    if (p->topo >= 0) {
        p->topo--;
    }
}

int estaVazia(Pilha *p) {
    return p->topo == -1;
}

int verificarParenteses(char *expressao) {
    Pilha p;
    inicializar(&p);

    for (int i = 0; expressao[i] != '\0'; i++) {
        if (expressao[i] == '(') {
            empilhar(&p, '(');
        } else if (expressao[i] == ')') {
            // Se encontrar ')' sem ter nada na pilha, está incorreto
            if (estaVazia(&p)) {
                return 0; 
            }
            desempilhar(&p);
        }
    }

    // Se a pilha terminar vazia, todos os '(' tiveram seu ')' correspondente
    return estaVazia(&p);
}

int main() {
    char expressao[MAX];

    // Lê a entrada até o final do arquivo (EOF)
    while (scanf("%s", expressao) != EOF) {
        if (verificarParenteses(expressao)) {
            printf("correct\n");
        } else {
            printf("incorrect\n");
        }
    }

    return 0;
}