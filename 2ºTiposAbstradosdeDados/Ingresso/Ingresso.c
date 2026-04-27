#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Ingresso.h"

#define MAX_STR 100

void cadastrar_ingresso(const char *nome_arquivo)
{
    char atracao[MAX_STR], local[MAX_STR];
    float preco;
    FILE *f = fopen(nome_arquivo, "a"); // acrescenta ao final
    if (!f)
    {
        perror("Erro ao abrir arquivo");
        return;
    }

    printf("Atração: ");
    fgets(atracao, MAX_STR, stdin);
    atracao[strcspn(atracao, "\n")] = 0;
    printf("Local: ");
    fgets(local, MAX_STR, stdin);
    local[strcspn(local, "\n")] = 0;
    printf("Preço: ");
    scanf("%f", &preco);
    getchar(); // consome \n

    fprintf(f, "%s|%s|%.2f\n", atracao, local, preco);
    fclose(f);
    printf("Ingresso cadastrado com sucesso.\n");
}

void imprimir_ingressos(const char *nome_arquivo)
{
    FILE *f = fopen(nome_arquivo, "r");
    if (!f)
    {
        perror("Erro ao abrir arquivo");
        return;
    }

    char linha[3 * MAX_STR];
    printf("\n--- Ingressos cadastrados ---\n");
    while (fgets(linha, sizeof(linha), f))
    {
        char atracao[MAX_STR], local[MAX_STR];
        float preco;
        // formato: atração|local|preço
        if (sscanf(linha, "%[^|]|%[^|]|%f", atracao, local, &preco) == 3)
        {
            printf("Atração: %s\nLocal: %s\nPreço: R$ %.2f\n\n", atracao, local, preco);
        }
    }
    fclose(f);
}

void alterar_preco(const char *nome_arquivo, const char *atracao)
{
    FILE *f = fopen(nome_arquivo, "r");
    if (!f)
    {
        perror("Erro ao abrir arquivo para leitura");
        return;
    }

    // Lê todos os registros em memória
    char **registros = NULL;
    int n = 0;
    char linha[3 * MAX_STR];
    while (fgets(linha, sizeof(linha), f))
    {
        registros = realloc(registros, (n + 1) * sizeof(char *));
        registros[n] = strdup(linha);
        n++;
    }
    fclose(f);

    // Altera preço
    int encontrado = 0;
    for (int i = 0; i < n; i++)
    {
        char atr[MAX_STR], loc[MAX_STR];
        float old_preco;
        if (sscanf(registros[i], "%[^|]|%[^|]|%f", atr, loc, &old_preco) == 3 &&
            strcmp(atr, atracao) == 0)
        {
            float novo_preco;
            printf("Novo preço para '%s': ", atracao);
            scanf("%f", &novo_preco);
            getchar();
            // reconstrói a linha
            char nova_linha[3 * MAX_STR];
            snprintf(nova_linha, sizeof(nova_linha), "%s|%s|%.2f\n", atr, loc, novo_preco);
            free(registros[i]);
            registros[i] = strdup(nova_linha);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
    {
        printf("Atração '%s' não encontrada.\n", atracao);
    }
    else
    {
        // Regrava o arquivo
        f = fopen(nome_arquivo, "w");
        if (!f)
        {
            perror("Erro ao reescrever arquivo");
        }
        for (int i = 0; i < n; i++)
        {
            fputs(registros[i], f);
            free(registros[i]);
        }
        fclose(f);
        printf("Preço atualizado com sucesso.\n");
    }
    free(registros);
}