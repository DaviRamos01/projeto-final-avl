// Le comandos (um por linha) e executa na arvore AVL.
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"

#define TAM_LINHA 128

// Converte "comando numero". Retorna 1 se a linha for valida.
static int ler_comando(const char *linha, char *cmd, int *chave)
{
    const char *p = linha;
    char *fim;
    long valor;

    while (isspace((unsigned char)*p))
        p++;
    *cmd = (char)tolower((unsigned char)*p);
    if (*cmd != 'i' && *cmd != 'r' && *cmd != 'b')
        return 0;
    p++;
    if (!isspace((unsigned char)*p))
        return 0;

    errno = 0;
    valor = strtol(p, &fim, 10);
    if (fim == p || errno == ERANGE || valor < INT_MIN || valor > INT_MAX)
        return 0;
    while (isspace((unsigned char)*fim))
        fim++;
    if (*fim != '\0')
        return 0;

    *chave = (int)valor;
    return 1;
}

static int executar(AVL *a, char cmd, int chave)
{
    int r, visitados;

    if (cmd == 'i') {
        printf("\n> inserir %d\n", chave);
        r = avl_inserir(a, chave);
        if (r < 0) {
            fprintf(stderr, "Erro: sem memoria.\n");
            return 0;
        }
        if (r == 0)
            printf("  Chave %d ja existe, nada muda.\n", chave);
    } else if (cmd == 'r') {
        printf("\n> remover %d\n", chave);
        if (!avl_remover(a, chave))
            printf("  Chave %d nao encontrada.\n", chave);
    } else {
        printf("\n> buscar %d\n", chave);
        r = avl_buscar(a, chave, &visitados);
        if (r)
            printf("  Chave %d encontrada (%d nos visitados).\n",
                   chave, visitados);
        else
            printf("  Chave %d nao encontrada (%d nos visitados).\n",
                   chave, visitados);
    }
    avl_mostrar(a);
    return 1;
}

int main(void)
{
    char linha[TAM_LINHA];
    char cmd;
    int chave, numero = 0, ok = 1;
    AVL *a = avl_criar();

    if (a == NULL) {
        fprintf(stderr, "Erro: sem memoria.\n");
        return EXIT_FAILURE;
    }

    while (ok && fgets(linha, sizeof linha, stdin) != NULL) {
        const char *p = linha;
        numero++;

        // linha maior que o buffer: descarta o resto dela
        if (strchr(linha, '\n') == NULL && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            printf("Linha %d ignorada: longa demais.\n", numero);
            continue;
        }

        while (isspace((unsigned char)*p))
            p++;
        if (*p == '\0' || *p == '#')   // linha vazia ou comentario
            continue;
        if (tolower((unsigned char)*p) == 's')
            break;                     // sair

        if (ler_comando(p, &cmd, &chave))
            ok = executar(a, cmd, chave);
        else
            printf("Linha %d ignorada: comando invalido.\n", numero);
    }

    avl_liberar(a);
    if (!ok)
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
