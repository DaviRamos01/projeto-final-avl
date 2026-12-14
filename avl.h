// TAD Arvore AVL: interface.
#ifndef AVL_H
#define AVL_H

// Tipo opaco: quem usa o TAD nao enxerga os nos.
typedef struct avl AVL;

// Cria uma arvore vazia. Retorna NULL se faltar memoria.
AVL *avl_criar(void);

// Libera todos os nos e a propria arvore.
void avl_liberar(AVL *a);

// Retorna 1 se inseriu, 0 se a chave ja existia, -1 se faltou memoria.
int avl_inserir(AVL *a, int chave);

// Retorna 1 se removeu, 0 se a chave nao existe.
int avl_remover(AVL *a, int chave);

// Retorna 1 se achou. Em *visitados fica o numero de nos comparados.
int avl_buscar(const AVL *a, int chave, int *visitados);

// Imprime a arvore com altura e fator de balanceamento de cada no.
void avl_mostrar(const AVL *a);

#endif
