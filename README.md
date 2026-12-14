# Árvore AVL (Algoritmo 11)

- **Nome:** Davi Ramos Soares
- **Matrícula:** 20250017934
- **Vídeo:** https://youtu.be/bZCUow2K8wg

## Compilar

```
gcc -Wall -std=c99 avl.c main.c -o avl
```

## Executar

No Prompt de Comando (cmd) ou no Linux:

```
./avl < entrada.txt
```

No PowerShell:

```
Get-Content entrada.txt | .\avl.exe
```

Também é possível rodar sem arquivo e digitar um comando por linha.

## Formato da entrada

| Comando | Efeito |
|---|---|
| `i N` | insere a chave N |
| `r N` | remove a chave N |
| `b N` | busca a chave N |
| `s` | sai |
| `# texto` | comentário, ignorado |

N é um inteiro (`int`). Chaves repetidas não são inseridas. Linhas inválidas são ignoradas com aviso.

## Exemplo

Entrada:

```
i 10
i 20
i 30
```

Saída:

```
> inserir 10
10 (h=0, fb=0)

> inserir 20
10 (h=1, fb=-1)
`-- D: 20 (h=0, fb=0)

> inserir 30
  Rotacao RR no no 10: esquerda em 10
20 (h=1, fb=0)
|-- E: 10 (h=0, fb=0)
`-- D: 30 (h=0, fb=0)
```

`h` é a altura do nó (folha = 0, como na Aula 16). `fb` é a altura da esquerda menos a da direita.

## Uso de IA

"Código desenvolvido com auxílio de IA (Claude) para agilizar processos repetitivos. Isso não limitou o meu aprendizado nem a minha experiência ao longo do trabalho.