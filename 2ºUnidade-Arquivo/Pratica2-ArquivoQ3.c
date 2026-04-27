#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definição da estrutura Fruta
struct Fruta
{
    char nome[50];
    float preco;
};

int main()
{
    struct Fruta f;
    char resposta;

    FILE *arquivo = fopen("frutas.txt", "w");
    if (arquivo == NULL)
    {
        perror("Erro ao abrir o arquivo");
        return 1;
    }

    printf("=== Cadastro de Frutas ===\n");

    do
    {
        printf("\nNome da fruta: ");
        fgets(f.nome, sizeof(f.nome), stdin);
        f.nome[strcspn(f.nome, "\n")] = '\0'; // remove a quebra de linha

        printf("Preço da fruta: ");
        scanf("%f", &f.preco);
        getchar(); // consome o '\n' restante no buffer

        // Salva no arquivo no formato: nome,preço
        fprintf(arquivo, "%s,%.2f\n", f.nome, f.preco);

        printf("Deseja cadastrar outra fruta? (s/n): ");
        scanf("%c", &resposta);
        getchar(); // consome o '\n' após a resposta
    } while (resposta == 's' || resposta == 'S');

    fclose(arquivo);
    printf("\nCadastro encerrado. Dados salvos em 'frutas.txt'.\n");
    return 0;
}