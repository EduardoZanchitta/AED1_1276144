/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Eduardo Gusmão Zanchitta>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<2448>>
Data        : 23/09/2026
Objetivo    : Fazer uma busca binaria e somar a quantidade de vezes que um carteiro anda entre suas encomendas
Dificuldade : <<<lógica da soma de cada andada do carteiro>>>
Uso de IA   : <<<Não>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>


int busca_binaria(int n, int x, int v[]) {
    int e = 0;
    int d = n - 1;
    int m;

    while (e <= d) {
        m = e + (d - e) / 2; 
        
        if (v[m] == x) {
            return m; 
        }
        if (v[m] < x) {
            e = m + 1; 
        } else {
            d = m - 1; 
        }
    }
    return -1; 
}

int main() {
    int num_casa, num_enc;

    
    if (scanf("%d %d", &num_casa, &num_enc) != 2) return 0;

    
    int c[num_casa];
    int e[num_enc];

    for (int i = 0; i < num_casa; i++) {
        scanf("%d", &c[i]);
    }
    for (int i = 0; i < num_enc; i++) {
        scanf("%d", &e[i]);
    }

    int tempo_total = 0; 
    int pos_atual = 0;         
    for (int i = 0; i < num_enc; i++) {
        
        int prox_pos = busca_binaria(num_casa, e[i], c);

        
        tempo_total += abs(prox_pos - pos_atual);

        
        pos_atual = prox_pos;
    }

    printf("%d\n", tempo_total);

    return 0;
}