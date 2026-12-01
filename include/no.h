//PEDRO HENRIQUE BISPO DOS SANTOS E SÁVIO CHAVES ASSIS
#ifndef NO_H
#define NO_H

typedef struct No {
    int chave;
    int altura;
    struct No *esq;
    struct No *dir;
} No;

static inline int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int altura_no(const No *r);
No *novo_no(int chave);
void liberar_arvore(No *r);

int calcular_altura(const No *r);
int contar_nos(const No *r);
int contar_folhas(const No *r);

No *buscar(No *r, int chave);
No *encontrar_minimo(No *r);
No *encontrar_maximo(No *r);

void pre_ordem(const No *r);
void em_ordem(const No *r);
void pos_ordem(const No *r);
void em_nivel(No *r);

#endif