#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int numerador;
    int denominador;
} Racional;

int mdc(int a, int b) {
    int resto;
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        resto = a % b;
        a = b;
        b = resto;
    }
    return a;
}

Racional soma(int n1, int d1, int n2, int d2) {
    Racional r;
    r.numerador = (n1 * d2) + (n2 * d1);
    r.denominador = d1 * d2;
    return r;
}

Racional diferenca(int n1, int d1, int n2, int d2) {
    Racional r;
    r.numerador = (n1 * d2) - (n2 * d1);
    r.denominador = d1 * d2;
    return r;
}

Racional multiplicacao(int n1, int d1, int n2, int d2) {
    Racional r;
    r.numerador = n1 * n2;
    r.denominador = d1 * d2;
    return r;
}

Racional divisao(int n1, int d1, int n2, int d2) {
    Racional r;
    r.numerador = n1 * d2;
    r.denominador = n2 * d1;
    return r;
}

Racional simplifica(Racional r) {
    int divisor = mdc(r.numerador, r.denominador);
    Racional r_simp;
    r_simp.numerador = r.numerador / divisor;
    r_simp.denominador = r.denominador / divisor;
    return r_simp;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    while (n--) {
        int n1, d1, n2, d2;
        char op;

        scanf("%d / %d %c %d / %d", &n1, &d1, &op, &n2, &d2);

        Racional res;

        switch (op) {
            case '+':
                res = soma(n1, d1, n2, d2);
                break;
            case '-':
                res = diferenca(n1, d1, n2, d2);
                break;
            case '*':
                res = multiplicacao(n1, d1, n2, d2);
                break;
            case '/':
                res = divisao(n1, d1, n2, d2);
                break;
        }

        Racional res_simp = simplifica(res);

        printf("\n%d/%d = %d/%d\n", res.numerador, res.denominador, res_simp.numerador, res_simp.denominador);
    }

    return 0;
}