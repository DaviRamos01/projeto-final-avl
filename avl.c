// TAD Arvore AVL: implementacao.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"

typedef struct no {
    int chave;
    int altura;          // folha = 0, arvore vazia = -1
    struct no *esq;
    struct no *dir;
} No;

struct avl {
    No *raiz;
};

//funcoes auxiliares

static int altura(const No *n)
{
    if (n == NULL)
        return -1;
    return n->altura;
}

static int fator(const No *n)
{
    return altura(n->esq) - altura(n->dir);
}

static void atualizar_altura(No *n)
{
    int e = altura(n->esq);
    int d = altura(n->dir);
    if (e > d)
        n->altura = 1 + e;
    else
        n->altura = 1 + d;
}

// O filho esquerdo sobe e y desce para a direita.
static No *rotacao_direita(No *y)
{
    No *x = y->esq;
    y->esq = x->dir;     // a subarvore do meio troca de pai
    x->dir = y;
    atualizar_altura(y); // y primeiro: agora ele esta embaixo
    atualizar_altura(x);
    return x;            // nova raiz desta subarvore
}

// Espelho da rotacao a direita.
static No *rotacao_esquerda(No *x)
{
    No *y = x->dir;
    x->dir = y->esq;
    y->esq = x;
    atualizar_altura(x);
    atualizar_altura(y);
    return y;
}

// Recalcula a altura e, se o no desbalanceou, aplica a rotacao certa.
static No *balancear(No *n)
{
    int fb;

    atualizar_altura(n);
    fb = fator(n);

    if (fb > 1) {                      // pesou para a esquerda
        if (fator(n->esq) >= 0) {
            printf("  Rotacao LL no no %d: direita em %d\n",
                   n->chave, n->chave);
        } else {
            printf("  Rotacao LR no no %d: esquerda em %d, direita em %d\n",
                   n->chave, n->esq->chave, n->chave);
            n->esq = rotacao_esquerda(n->esq);
        }
        return rotacao_direita(n);
    }

    if (fb < -1) {                     // pesou para a direita
        if (fator(n->dir) <= 0) {
            printf("  Rotacao RR no no %d: esquerda em %d\n",
                   n->chave, n->chave);
        } else {
            printf("  Rotacao RL no no %d: direita em %d, esquerda em %d\n",
                   n->chave, n->dir->chave, n->chave);
            n->dir = rotacao_direita(n->dir);
        }
        return rotacao_esquerda(n);
    }

    return n;
}

// Desce como numa BST e rebalanceia na volta da recursao.
static No *inserir(No *n, int chave, int *status)
{
    if (n == NULL) {
        No *novo = malloc(sizeof *novo);
        if (novo == NULL) {
            *status = -1;
            return NULL;
        }
        novo->chave = chave;
        novo->altura = 0;
        novo->esq = novo->dir = NULL;
        *status = 1;
        return novo;
    }

    if (chave < n->chave)
        n->esq = inserir(n->esq, chave, status);
    else if (chave > n->chave)
        n->dir = inserir(n->dir, chave, status);
    else
        return n;                      // repetida: status continua 0

    return balancear(n);
}

static No *remover(No *n, int chave, int *status)
{
    if (n == NULL)
        return NULL;                   // chave nao existe

    if (chave < n->chave) {
        n->esq = remover(n->esq, chave, status);
    } else if (chave > n->chave) {
        n->dir = remover(n->dir, chave, status);
    } else {
        *status = 1;
        if (n->esq == NULL || n->dir == NULL) {   // 0 ou 1 filho
            No *filho;
            if (n->esq != NULL)
                filho = n->esq;
            else
                filho = n->dir;
            free(n);
            return filho;
        } else {                                  // 2 filhos
            No *sucessor = n->dir;
            while (sucessor->esq != NULL)         // menor da direita
                sucessor = sucessor->esq;
            n->chave = sucessor->chave;
            n->dir = remover(n->dir, sucessor->chave, status);
        }
    }

    return balancear(n);
}

static void liberar(No *n)
{
    if (n == NULL)
        return;
    liberar(n->esq);
    liberar(n->dir);
    free(n);
}

// prefixo guarda o desenho dos galhos dos niveis de cima.
static void mostrar(const No *n, char *prefixo, int tam, char lado, int ultimo)
{
    printf("%.*s", tam, prefixo);
    if (lado != ' ') {
        if (ultimo)
            printf("`-- %c: ", lado);
        else
            printf("|-- %c: ", lado);
    }
    printf("%d (h=%d, fb=%d)\n", n->chave, n->altura, fator(n));

    if (lado != ' ') {
        if (ultimo)
            strcpy(prefixo + tam, "    ");
        else
            strcpy(prefixo + tam, "|   ");
        tam += 4;
    }
    if (n->esq)
        mostrar(n->esq, prefixo, tam, 'E', n->dir == NULL);
    if (n->dir)
        mostrar(n->dir, prefixo, tam, 'D', 1);
}

// interface publica

AVL *avl_criar(void)
{
    AVL *a = malloc(sizeof *a);
    if (a != NULL)
        a->raiz = NULL;
    return a;
}

void avl_liberar(AVL *a)
{
    if (a == NULL)
        return;
    liberar(a->raiz);
    free(a);
}

int avl_inserir(AVL *a, int chave)
{
    int status = 0;
    a->raiz = inserir(a->raiz, chave, &status);
    return status;
}

int avl_remover(AVL *a, int chave)
{
    int status = 0;
    a->raiz = remover(a->raiz, chave, &status);
    return status;
}

int avl_buscar(const AVL *a, int chave, int *visitados)
{
    const No *n = a->raiz;
    *visitados = 0;
    while (n != NULL) {
        (*visitados)++;
        if (chave == n->chave)
            return 1;
        if (chave < n->chave)
            n = n->esq;
        else
            n = n->dir;
    }
    return 0;
}

void avl_mostrar(const AVL *a)
{
    // Uma AVL com ate 2^32 nos tem altura menor que 48: 256 bytes bastam.
    char prefixo[256] = "";

    if (a->raiz == NULL)
        printf("(arvore vazia)\n");
    else
        mostrar(a->raiz, prefixo, 0, ' ', 1);
}
