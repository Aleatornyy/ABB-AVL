//PEDRO HENRIQUE BISPO DOS SANTOS E SÁVIO CHAVES ASSIS
#include <stdio.h>
#include "no.h"
#include "abb.h"
#include "avl.h"

static int ler_inteiro(const char *mensagem) {
    int valor;
    while (1) {
        printf("%s", mensagem);
        if (scanf("%d", &valor) == 1) {
            return valor;
        }
        printf("Entrada invalida! Digite um numero inteiro.\n");
        while (getchar() != '\n');
    }
}

static void inserir_lote(No **abb, No **avl) {
    int n;
    do {
        n = ler_inteiro("Digite o numero de termos (n >= 0) a serem inseridos: ");
        if (n < 0) printf("O numero de termos nao pode ser negativo.\n");
    } while (n < 0);

    for (int i = 0; i < n; i++) {
        char prompt[64];
        snprintf(prompt, sizeof(prompt), "Termo %d/%d: ", i + 1, n);
        int valor = ler_inteiro(prompt);

        int ins_abb = 0, ins_avl = 0;
        *abb = inserir_abb(*abb, valor, &ins_abb);
        *avl = inserir_avl(*avl, valor, &ins_avl);

        if (!ins_abb) {
            printf("  -> Aviso: %d ja existe na arvore (ignorado).\n", valor);
        }
    }
}

static void exibir_percursos(const char *titulo, No *r) {
    printf("\n--- Percursos: %s ---\n", titulo);
    if (r == NULL) {
        printf("Arvore vazia.\n");
        return;
    }
    printf("Pre-ordem: "); pre_ordem(r); printf("\n");
    printf("Em-ordem:  "); em_ordem(r);  printf("\n");
    printf("Pos-ordem: "); pos_ordem(r); printf("\n");
    printf("Em nivel:  "); em_nivel(r);  printf("\n");
}

static void exibir_metricas(No *abb, No *avl) {
    printf("\n====================================================================\n");
    printf("%-10s | %-6s | %-6s | %-6s | %-8s | %-6s | %-6s\n",
           "Arvore", "Altura", "Nos", "Folhas", "FB Raiz", "Min", "Max");
    printf("--------------------------------------------------------------------\n");

    if (abb != NULL) {
        printf("%-10s | %-6d | %-6d | %-6d | %-8d | %-6d | %-6d\n",
               "ABB", calcular_altura(abb), contar_nos(abb), contar_folhas(abb),
               fator_balanceamento(abb), encontrar_minimo(abb)->chave, encontrar_maximo(abb)->chave);
    } else {
        printf("%-10s | %-6d | %-6d | %-6d | %-8s | %-6s | %-6s\n",
               "ABB", -1, 0, 0, "N/A", "N/A", "N/A");
    }

    if (avl != NULL) {
        printf("%-10s | %-6d | %-6d | %-6d | %-8d | %-6d | %-6d\n",
               "AVL", calcular_altura(avl), contar_nos(avl), contar_folhas(avl),
               fator_balanceamento(avl), encontrar_minimo(avl)->chave, encontrar_maximo(avl)->chave);
    } else {
        printf("%-10s | %-6d | %-6d | %-6d | %-8s | %-6s | %-6s\n",
               "AVL", -1, 0, 0, "N/A", "N/A", "N/A");
    }
    printf("====================================================================\n");
}

int main(void) {
    No *abb = NULL;
    No *avl = NULL;

    printf("=== COMPARATIVO: ARVORE BINARIA DE BUSCA (ABB) vs ARVORE AVL ===\n\n");
    inserir_lote(&abb, &avl);

    int opcao;
    do {
        printf("\n==================== MENU DE OPCOES ====================\n");
        printf("1. Inserir um elemento\n");
        printf("2. Remover um elemento\n");
        printf("3. Buscar um elemento\n");
        printf("4. Exibir percursos (Pre, Em, Pos-ordem e Em nivel)\n");
        printf("5. Exibir metricas (Altura, Nos, Folhas, FB, Min/Max)\n");
        printf("6. Inserir um novo lote de n termos\n");
        printf("7. Limpar arvores\n");
        printf("0. Sair\n");
        printf("========================================================\n");

        opcao = ler_inteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: {
                int val = ler_inteiro("Valor a inserir: ");
                int ins_abb = 0, ins_avl = 0;
                abb = inserir_abb(abb, val, &ins_abb);
                avl = inserir_avl(avl, val, &ins_avl);
                if (ins_abb) {
                    printf("Elemento %d inserido com sucesso na ABB e na AVL.\n", val);
                } else {
                    printf("Elemento %d ja existe nas arvores.\n", val);
                }
                break;
            }
            case 2: {
                int val = ler_inteiro("Valor a remover: ");
                int rem_abb = 0, rem_avl = 0;
                abb = remover_abb(abb, val, &rem_abb);
                avl = remover_avl(avl, val, &rem_avl);
                if (rem_abb || rem_avl) {
                    printf("Elemento %d removido da ABB e da AVL.\n", val);
                } else {
                    printf("Elemento %d nao encontrado nas arvores.\n", val);
                }
                break;
            }
            case 3: {
                int val = ler_inteiro("Valor a buscar: ");
                No *res_abb = buscar(abb, val);
                No *res_avl = buscar(avl, val);
                printf("ABB: %s\n", res_abb ? "Encontrado" : "Nao encontrado");
                printf("AVL: %s (altura do no: %d, FB: %d)\n",
                       res_avl ? "Encontrado" : "Nao encontrado",
                       res_avl ? res_avl->altura : -1,
                       res_avl ? fator_balanceamento(res_avl) : 0);
                break;
            }
            case 4:
                exibir_percursos("ABB (Nao Balanceada)", abb);
                exibir_percursos("AVL (Balanceada)", avl);
                break;
            case 5:
                exibir_metricas(abb, avl);
                break;
            case 6:
                inserir_lote(&abb, &avl);
                break;
            case 7:
                liberar_arvore(abb);
                liberar_arvore(avl);
                abb = NULL;
                avl = NULL;
                printf("Arvores esvaziadas e memoria liberada.\n");
                break;
            case 0:
                printf("Liberando memoria e encerrando...\n");
                break;
            default:
                printf("Opcao invalida! Por favor, escolha uma opcao entre 0 e 7.\n");
        }
    } while (opcao != 0);

    liberar_arvore(abb);
    liberar_arvore(avl);

    return 0;
}