#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Produto.h"

#define MAX_NOME 100

void cadastrar_produto(const char *arquivo)
{
    char nome[MAX_NOME];
    float preco;
    int quantidade;
    FILE *f = fopen(arquivo, "a");
    if (!f)
    {
        perror("Erro ao abrir arquivo");
        return;
    }

    printf("Nome: ");
    fgets(nome, MAX_NOME, stdin);
    nome[strcspn(nome, "\n")] = 0;
    printf("Preço: ");
    scanf("%f", &preco);
    printf("Quantidade: ");
    scanf("%d", &quantidade);
    getchar();

    fprintf(f, "%s|%.2f|%d\n", nome, preco, quantidade);
    fclose(f);
    printf("Produto cadastrado.\n");
}

void listar_produtos(const char *arquivo)
{
    FILE *f = fopen(arquivo, "r");
    if (!f)
    {
        perror("Erro ao abrir arquivo");
        return;
    }
    char linha[3 * MAX_NOME];
    printf("\n--- Produtos ---\n");
    while (fgets(linha, sizeof(linha), f))
    {
        char nome[MAX_NOME];
        float preco;
        int qtd;
        if (sscanf(linha, "%[^|]|%f|%d", nome, &preco, &qtd) == 3)
            printf("%s | R$ %.2f | Estoque: %d\n", nome, preco, qtd);
    }
    fclose(f);
}

void atualizar_quantidade(const char *arquivo, const char *nome, int nova_qtd)
{
    FILE *f = fopen(arquivo, "r");
    if (!f)
    {
        perror("Erro ao abrir arquivo para leitura");
        return;
    }
    char **linhas = NULL;
    int n = 0;
    char linha[3 * MAX_NOME];
    while (fgets(linha, sizeof(linha), f))
    {
        linhas = realloc(linhas, (n + 1) * sizeof(char *));
        linhas[n++] = strdup(linha);
    }
    fclose(f);

    int encontrado = 0;
    for (int i = 0; i < n; i++)
    {
        char nm[MAX_NOME];
        float pr;
        int qtd;
        if (sscanf(linhas[i], "%[^|]|%f|%d", nm, &pr, &qtd) == 3 && strcmp(nm, nome) == 0)
        {
            char nlinha[3 * MAX_NOME];
            snprintf(nlinha, sizeof(nlinha), "%s|%.2f|%d\n", nm, pr, nova_qtd);
            free(linhas[i]);
            linhas[i] = strdup(nlinha);
            encontrado = 1;
            break;
        }
    }
    if (encontrado)
    {
        f = fopen(arquivo, "w");
        for (int i = 0; i < n; i++)
            fputs(linhas[i], f);
        fclose(f);
        printf("Quantidade atualizada.\n");
    }
    else
        printf("Produto não encontrado.\n");
    for (int i = 0; i < n; i++)
        free(linhas[i]);
    free(linhas);
}

float calcular_valor_total_estoque(const char *arquivo)
{
    FILE *f = fopen(arquivo, "r");
    if (!f)
        return -1.0;
    float total = 0;
    char linha[3 * MAX_NOME];
    while (fgets(linha, sizeof(linha), f))
    {
        char nm[MAX_NOME];
        float pr;
        int qtd;
        if (sscanf(linha, "%[^|]|%f|%d", nm, &pr, &qtd) == 3)
            total += pr * qtd;
    }
    fclose(f);
    return total;
}