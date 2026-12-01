//PEDRO HENRIQUE BISPO DOS SANTOS E SÁVIO CHAVES ASSIS
#ifndef AVL_H
#define AVL_H

#include "no.h"

int fator_balanceamento(const No *r);
No *inserir_avl(No *r, int chave, int *inserido);
No *remover_avl(No *r, int chave, int *removido);

#endif