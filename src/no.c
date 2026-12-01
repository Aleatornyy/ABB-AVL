//PEDRO HENRIQUE BISPO DOS SANTOS E SÁVIO CHAVES ASSIS
#include "no.h"
#include "fila.h"
#include <stdio.h>
#include <stdlib.h>

int altura_no(const No *r) {
    return (r == NULL) ? -1 : r->altura;
}

No *novo_no(int chave) {
    No *n = (No *)malloc(sizeof(No));
    if (n == NULL) return NULL;

    n->chave = chave;
    n->altura = 0;
    n->esq = NULL;
    n->dir = NULL;
    return n;
}

void liberar_arvore(No *r) {
    if (r == NULL) return;
    liberar_arvore(r->esq);
    liberar_arvore(r->dir);
    free(r);
}

int calcular_altura(const No *r) {
    if (r == NULL) return -1;
    int alt_esq = calcular_altura(r->esq);
    int alt_dir = calcular_altura(r->dir);
    return 1 + max_int(alt_esq, alt_dir);
}

int contar_nos(const No *r) {
    if (r == NULL) return 0;
    return 1 + contar_nos(r->esq) + contar_nos(r->dir);
}

int contar_folhas(const No *r) {
    if (r == NULL) return 0;
    if (r->esq == NULL && r->dir == NULL) return 1;
    return contar_folhas(r->esq) + contar_folhas(r->dir);
}

No *buscar(No *r, int chave) {
    if (r == NULL || r->chave == chave) return r;
    if (chave < r->chave) return buscar(r->esq, chave);
    return buscar(r->dir, chave);
}

No *encontrar_minimo(No *r) {
    No *atual = r;
    while (atual != NULL && atual->esq != NULL) {
        atual = atual->esq;
    }
    return atual;
}

No *encontrar_maximo(No *r) {
    No *atual = r;
    while (atual != NULL && atual->dir != NULL) {
        atual = atual->dir;
    }
    return atual;
}

void pre_ordem(const No *r) {
    if (r == NULL) return;
    printf("%d ", r->chave);
    pre_ordem(r->esq);
    pre_ordem(r->dir);
}

void em_ordem(const No *r) {
    if (r == NULL) return;
    em_ordem(r->esq);
    printf("%d ", r->chave);
    em_ordem(r->dir);
}

void pos_ordem(const No *r) {
    if (r == NULL) return;
    pos_ordem(r->esq);
    pos_ordem(r->dir);
    printf("%d ", r->chave);
}

void em_nivel(No *r) {
    if (r == NULL) return;

    Fila f;
    fila_inicializar(&f);
    enfileirar(&f, r);

    while (!fila_vazia(&f)) {
        No *atual = desenfileirar(&f);
        printf("%d ", atual->chave);
        if (atual->esq != NULL) enfileirar(&f, atual->esq);
        if (atual->dir != NULL) enfileirar(&f, atual->dir);
    }
}