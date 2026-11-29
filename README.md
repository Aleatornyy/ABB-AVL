# ABB-AVL
Implementação modularizada em C de uma Árvore Binária de Busca (ABB) e uma Árvore AVL operando em paralelo, com menu interativo via terminal para comparação de altura, fator de balanceamento, métricas e percursos.

# Comparativo: Árvore Binária de Busca (ABB) vs. Árvore AVL

Implementação em C de uma **Árvore Binária de Busca (ABB)** e de uma **Árvore AVL** executadas em paralelo sobre os mesmos conjuntos de dados. O projeto permite visualizar na prática a diferença de desempenho estrutural entre uma árvore não balanceada e uma árvore auto-balanceável.

## Funcionalidades

* **Operações fundamentais:** Inserção, busca e remoção (tratando os casos de 0, 1 e 2 filhos, além das 4 rotações de rebalanceamento da AVL).
* **Percursos:** Pré-ordem, em-ordem, pós-ordem e percurso em nível (largura, implementado com fila dinâmica).
* **Métricas comparativas:** Cálculo de altura (convenção de árvore vazia $= -1$), contagem de nós, contagem de folhas, fator de balanceamento da raiz e valores mínimo/máximo.
* **Interface interativa:** Leitura inicial de $n$ termos em lote e menu via linha de comando com validação de entrada e limpeza completa de memória heap.

## Estrutura do Projeto

```text
├── include/          # Arquivos de cabeçalho (.h) com contratos das funções
│   ├── abb.h
│   ├── avl.h
│   ├── fila.h
│   └── no.h
├── src/              # Arquivos de implementação (.c)
│   ├── abb.c
│   ├── avl.c
│   ├── fila.c
│   ├── main.c
│   └── no.c
└── Makefile          # Automação de compilação
