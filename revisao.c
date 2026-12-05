#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int valor;
    Node *prox;
}Node;

typedef struct{
    Node *inicio;
    Node *fim;
}Fila;

typedef struct{
    Node *topo;
}Pilha;

void init_f(Fila *f){
    f->inicio = NULL;
    f->fim = NULL;
}

void push_f(Fila *f, int n){
    Node *novo = (Node *) malloc(sizeof(Node));
    novo->valor = n;
    novo->prox = NULL;
    if(f->inicio == NULL){
        f->inicio = novo;
        f->fim = novo;
    }else{
        f->fim->prox = novo;
        f->fim = novo;
    }
}

int pop_f(Fila *f){
    if(f->inicio == NULL){
        return -1;
    }
    Node *aux = f->inicio;
    int valor = aux->valor;
    f->inicio = aux->prox;
    if(f->inicio == NULL){
        f->fim = NULL;
    }
    free(aux);
    return valor; 
}

void init_p(Pilha *p){
    p->topo == NULL;
}

void push_p(Pilha *p, int n){
    Node* novo = (Node*) malloc(sizeof(Node));
    novo->valor = n;
    novo->prox = p->topo;
    p->topo = novo;
}

int pop_p(Pilha *p){
    if(p->topo == NULL){
        return -1;
    }

    Node * aux = p->topo;
    int valor = aux->valor;
    p->topo = aux->prox;
    
    free(aux);
    return valor;
}

int busca(int n, int x, int V[]){
    int esq = 0, dir = n-1, meio;
    while(esq <= dir){
        meio = (esq + dir)/2;
        if(V[meio] == x){
            return meio;
        }
        else if(V[meio] < x){
            esq = meio + 1;
        }
        else{
            dir = meio -1;
        }
    }
    return -1;
}