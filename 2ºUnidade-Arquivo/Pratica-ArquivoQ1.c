#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NOME 100
#define MAX_LINHA 200

int main()
{
    FILE *entrada = fopen("entrada_q3.txt", "r");
    FILE *saida = fopen("saida_q3.txt", "w");

    if (entrada == NULL || saida == NULL)
    {
        printf("Erro ao abrir arquivos.\n");
        return 1;
    }

    char linha[MAX_LINHA];
    while (fgets(linha, sizeof(linha), entrada))
    {
        // Remove o newline no final
        linha[strcspn(linha, "\n")] = '\0';

        // O nome pode ter 1 ou 2 partes (ex: "Maria Luiza")
        // Vamos percorrer a linha separando por tabs
        char *token = strtok(linha, "\t");
        char nome[MAX_NOME] = "";

        // Primeiro token é a primeira parte do nome
        if (token != NULL)
        {
            strcpy(nome, token);
            token = strtok(NULL, "\t");

            // Se o próximo token for uma nota? Não, pois nota é número.
            // Mas nomes compostos: o segundo token ainda é string (ex: "Luiza")
            // Precisamos testar se é número. Verificamos se contém dígito e ponto.
            // Solução simples: tentar ler as notas depois de montar o nome completo.
            // Vamos usar uma estratégia: acumular tokens que não são números.
        }
    }

    // Reiniciar o arquivo para ler corretamente (melhor refazer a lógica)
    rewind(entrada);

    char linha2[MAX_LINHA];
    while (fgets(linha2, sizeof(linha2), entrada))
    {
        linha2[strcspn(linha2, "\n")] = '\0';

        // Divide a linha em tokens
        char *tokens[10];
        int count = 0;
        char *tok = strtok(linha2, "\t");
        while (tok != NULL && count < 10)
        {
            tokens[count++] = tok;
            tok = strtok(NULL, "\t");
        }

        // Os últimos 3 tokens devem ser as notas
        if (count < 4)
            continue; // linha inválida

        // Monta o nome: pode ser do início até antes das 3 últimas notas
        char nome_completo[MAX_NOME] = "";
        int num_notas = 3;
        int num_partes_nome = count - num_notas;

        for (int i = 0; i < num_partes_nome; i++)
        {
            if (i > 0)
                strcat(nome_completo, " ");
            strcat(nome_completo, tokens[i]);
        }

        // Lê as notas
        float notas[3];
        for (int i = 0; i < 3; i++)
        {
            notas[i] = atof(tokens[num_partes_nome + i]);
        }

        float media = (notas[0] + notas[1] + notas[2]) / 3.0;
        char *situacao = (media >= 7.0) ? "aprovado" : "reprovado";

        fprintf(saida, "%s\t%.1f\t%s\n", nome_completo, media, situacao);
    }

    fclose(entrada);
    fclose(saida);
    printf("Arquivo 'saida_q3.txt' gerado com sucesso.\n");

    return 0;
}