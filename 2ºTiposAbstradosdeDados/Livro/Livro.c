#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Livro.h"

#define MAX_STR 150

void cadastrar_livro(const char *arquivo)
{
    char titulo[MAX_STR], autor[MAX_STR];
    int ano;
    FILE *f = fopen(arquivo, "a");
    if (!f)
    {
        perror("Erro ao abrir arquivo");
        return;
    }

    printf("Título: ");
    fgets(titulo, MAX_STR, stdin);
    titulo[strcspn(titulo, "\n")] = 0;
    printf("Autor: ");
    fgets(autor, MAX_STR, stdin);
    autor[strcspn(autor, "\n")] = 0;
    printf("Ano de publicação: ");
    scanf("%d", &ano);
    getchar();

    fprintf(f, "%s|%s|%d\n", titulo, autor, ano);
    fclose(f);
    printf("Livro cadastrado.\n");
}

void listar_livros(const char *arquivo)
{
    FILE *f = fopen(arquivo, "r");
    if (!f)
    {
        perror("Erro ao abrir arquivo");
        return;
    }
    char linha[4 * MAX_STR];
    printf("\n--- Livros cadastrados ---\n");
    while (fgets(linha, sizeof(linha), f))
    {
        char tit[MAX_STR], aut[MAX_STR];
        int ano;
        if (sscanf(linha, "%[^|]|%[^|]|%d", tit, aut, &ano) == 3)
            printf("Título: %s | Autor: %s | Ano: %d\n", tit, aut, ano);
    }
    fclose(f);
}

void buscar_livros_por_autor(const char *arquivo, const char *autor)
{
    FILE *f = fopen(arquivo, "r");
    if (!f)
    {
        perror("Erro ao abrir arquivo");
        return;
    }
    char linha[4 * MAX_STR];
    int encontrados = 0;
    printf("Livros do autor '%s':\n", autor);
    while (fgets(linha, sizeof(linha), f))
    {
        char tit[MAX_STR], aut[MAX_STR];
        int ano;
        if (sscanf(linha, "%[^|]|%[^|]|%d", tit, aut, &ano) == 3)
        {
            if (strcmp(aut, autor) == 0)
            {
                printf("- %s (%d)\n", tit, ano);
                encontrados++;
            }
        }
    }
    if (!encontrados)
        printf("Nenhum livro encontrado.\n");
    fclose(f);
}

void remover_livro_pelo_titulo(const char *arquivo, const char *titulo)
{
    FILE *f = fopen(arquivo, "r");
    if (!f)
    {
        perror("Erro ao abrir arquivo para leitura");
        return;
    }
    char **linhas = NULL;
    int n = 0;
    char linha[4 * MAX_STR];
    while (fgets(linha, sizeof(linha), f))
    {
        linhas = realloc(linhas, (n + 1) * sizeof(char *));
        linhas[n++] = strdup(linha);
    }
    fclose(f);

    int removido = 0;
    f = fopen(arquivo, "w");
    if (!f)
    {
        perror("Erro ao reescrever arquivo");
    }
    for (int i = 0; i < n; i++)
    {
        char tit[MAX_STR], aut[MAX_STR];
        int ano;
        if (sscanf(linhas[i], "%[^|]|%[^|]|%d", tit, aut, &ano) == 3)
        {
            if (strcmp(tit, titulo) == 0)
            {
                removido = 1; // não reescreve esta linha
            }
            else
            {
                fputs(linhas[i], f);
            }
        }
        free(linhas[i]);
    }
    free(linhas);
    fclose(f);
    if (removido)
        printf("Livro '%s' removido.\n", titulo);
    else
        printf("Livro não encontrado.\n");
}