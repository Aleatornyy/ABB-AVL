//PEDRO HENRIQUE BISPO DOS SANTOS E SÁVIO CHAVES ASSIS
#include "abb.h"
#include <stdlib.h>

No *inserir_abb(No *r, int chave, int *inserido) {
    if (r == NULL) {
        No *novo = novo_no(chave);
        if (inserido != NULL) *inserido = (novo != NULL) ? 1 : 0;
        return novo;
    }

    if (chave < r->chave) {
        r->esq = inserir_abb(r->esq, chave, inserido);
    } else if (chave > r->chave) {
        r->dir = inserir_abb(r->dir, chave, inserido);
    } else {
        if (inserido != NULL) *inserido = 0;
    }

    r->altura = 1 + max_int(altura_no(r->esq), altura_no(r->dir));
    return r;
}

No *remover_abb(No *r, int chave, int *removido) {
    if (r == NULL) return NULL;

    if (chave < r->chave) {
        r->esq = remover_abb(r->esq, chave, removido);
    } else if (chave > r->chave) {
        r->dir = remover_abb(r->dir, chave, removido);
    } else {
        if (removido != NULL) *removido = 1;

        if (r->esq == NULL) {
            No *temp = r->dir;
            free(r);
            return temp;
        } else if (r->dir == NULL) {
            No *temp = r->esq;
            free(r);
            return temp;
        }

        No *sucessor = encontrar_minimo(r->dir);
        r->chave = sucessor->chave;
        r->dir = remover_abb(r->dir, sucessor->chave, NULL);
    }

    r->altura = 1 + max_int(altura_no(r->esq), altura_no(r->dir));
    return r;
}