#include <stdio.h>
#include <stdlib.h>

// Função comparadora para ordem crescente (usada nos pares)
int compara_crescente(const void *a, const void *b) {
    int val_a = *(const int *)a;
    int val_b = *(const int *)b;
    return val_a - val_b;
}

// Função comparadora para ordem decrescente (usada nos ímpares)
int compara_decrescente(const void *a, const void *b) {
    int val_a = *(const int *)a;
    int val_b = *(const int *)b;
    return val_b - val_a;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    // Alocação dinâmica para lidar com até N elementos
    int *pares = (int *)malloc(n * sizeof(int));
    int *impares = (int *)malloc(n * sizeof(int));

    int qtd_pares = 0;
    int qtd_impares = 0;

    for (int i = 0; i < n; i++) {
        int valor;
        scanf("%d", &valor);
        if (valor % 2 == 0) {
            pares[qtd_pares++] = valor;
        } else {
            impares[qtd_impares++] = valor;
        }
    }

    // Ordena o vetor de pares em ordem crescente
    qsort(pares, qtd_pares, sizeof(int), compara_crescente);

    // Ordena o vetor de ímpares em ordem decrescente
    qsort(impares, qtd_impares, sizeof(int), compara_decrescente);

    // Impressão dos pares
    for (int i = 0; i < qtd_pares; i++) {
        printf("%d\n", pares[i]);
    }

    // Impressão dos ímpares
    for (int i = 0; i < qtd_impares; i++) {
        printf("%d\n", impares[i]);
    }

    // Liberação de memória
    free(pares);
    free(impares);

    return 0;
}