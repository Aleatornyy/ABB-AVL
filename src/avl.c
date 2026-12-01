//PEDRO HENRIQUE BISPO DOS SANTOS E SÁVIO CHAVES ASSIS
#include "avl.h"
#include <stdlib.h>

int fator_balanceamento(const No *r) {
    if (r == NULL) return 0;
    return altura_no(r->esq) - altura_no(r->dir);
}

static No *rotacao_direita(No *y) {
    No *x = y->esq;
    No *t2 = x->dir;

    x->dir = y;
    y->esq = t2;

    y->altura = 1 + max_int(altura_no(y->esq), altura_no(y->dir));
    x->altura = 1 + max_int(altura_no(x->esq), altura_no(x->dir));

    return x;
}

static No *rotacao_esquerda(No *x) {
    No *y = x->dir;
    No *t2 = y->esq;

    y->esq = x;
    x->dir = t2;

    x->altura = 1 + max_int(altura_no(x->esq), altura_no(x->dir));
    y->altura = 1 + max_int(altura_no(y->esq), altura_no(y->dir));

    return y;
}

static No *balancear_avl(No *r) {
    if (r == NULL) return NULL;

    r->altura = 1 + max_int(altura_no(r->esq), altura_no(r->dir));
    int fb = fator_balanceamento(r);

    /* Caso Esquerda-Esquerda */
    if (fb > 1 && fator_balanceamento(r->esq) >= 0) {
        return rotacao_direita(r);
    }

    /* Caso Esquerda-Direita */
    if (fb > 1 && fator_balanceamento(r->esq) < 0) {
        r->esq = rotacao_esquerda(r->esq);
        return rotacao_direita(r);
    }

    /* Caso Direita-Direita */
    if (fb < -1 && fator_balanceamento(r->dir) <= 0) {
        return rotacao_esquerda(r);
    }

    /* Caso Direita-Esquerda */
    if (fb < -1 && fator_balanceamento(r->dir) > 0) {
        r->dir = rotacao_direita(r->dir);
        return rotacao_esquerda(r);
    }

    return r;
}

No *inserir_avl(No *r, int chave, int *inserido) {
    if (r == NULL) {
        No *novo = novo_no(chave);
        if (inserido != NULL) *inserido = (novo != NULL) ? 1 : 0;
        return novo;
    }

    if (chave < r->chave) {
        r->esq = inserir_avl(r->esq, chave, inserido);
    } else if (chave > r->chave) {
        r->dir = inserir_avl(r->dir, chave, inserido);
    } else {
        if (inserido != NULL) *inserido = 0;
        return r;
    }

    return balancear_avl(r);
}

No *remover_avl(No *r, int chave, int *removido) {
    if (r == NULL) return NULL;

    if (chave < r->chave) {
        r->esq = remover_avl(r->esq, chave, removido);
    } else if (chave > r->chave) {
        r->dir = remover_avl(r->dir, chave, removido);
    } else {
        if (removido != NULL) *removido = 1;

        if (r->esq == NULL || r->dir == NULL) {
            No *temp = (r->esq != NULL) ? r->esq : r->dir;
            free(r);
            return temp;
        }

        No *sucessor = encontrar_minimo(r->dir);
        r->chave = sucessor->chave;
        r->dir = remover_avl(r->dir, sucessor->chave, NULL);
    }

    return balancear_avl(r);
}