#include <stdio.h>
#include <stdlib.h>

int main()
{
    int id;
    char nome[100];
    float salario;

    // Abre o arquivo no modo "w" (escrita) – cria/sobrescreve o arquivo
    FILE *arquivo = fopen("funcionarios.txt", "w");
    if (arquivo == NULL)
    {
        perror("Erro ao abrir o arquivo");
        return 1;
    }

    printf("=== Cadastro de Funcionário ===\n");
    printf("ID: ");
    scanf("%d", &id);
    printf("Nome: ");
    scanf(" %[^\n]s", nome); // lê a linha inteira, incluindo espaços
    printf("Salário: ");
    scanf("%f", &salario);

    // Grava os dados no arquivo: id, nome e salário na mesma linha
    fprintf(arquivo, "%d %s %.2f\n", id, nome, salario);

    fclose(arquivo);
    printf("Dados salvos em 'funcionarios.txt'.\n");
    return 0;
}