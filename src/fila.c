//PEDRO HENRIQUE BISPO DOS SANTOS E SÁVIO CHAVES ASSIS
#include "fila.h"
#include <stdlib.h>

void fila_inicializar(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

bool fila_vazia(const Fila *f) {
    return f->inicio == NULL;
}

void enfileirar(Fila *f, struct No *dado) {
    FilaNo *novo = (FilaNo *)malloc(sizeof(FilaNo));
    if (novo == NULL) return;

    novo->dado = dado;
    novo->prox = NULL;

    if (f->fim == NULL) {
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

struct No *desenfileirar(Fila *f) {
    if (f->inicio == NULL) return NULL;

    FilaNo *temp = f->inicio;
    struct No *dado = temp->dado;

    f->inicio = f->inicio->prox;
    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    free(temp);
    return dado;
}