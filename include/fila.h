//PEDRO HENRIQUE BISPO DOS SANTOS E SÁVIO CHAVES ASSIS
#ifndef FILA_H
#define FILA_H

#include <stdbool.h>

struct No; /* Forward declaration: evita incluir no.h aqui */

typedef struct FilaNo {
    struct No *dado;
    struct FilaNo *prox;
} FilaNo;

typedef struct {
    FilaNo *inicio;
    FilaNo *fim;
} Fila;

void fila_inicializar(Fila *f);
bool fila_vazia(const Fila *f);
void enfileirar(Fila *f, struct No *dado);
struct No *desenfileirar(Fila *f);

#endif