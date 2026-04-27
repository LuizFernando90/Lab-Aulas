#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int N;

    printf("Quantos alunos serão cadastrados? ");
    scanf("%d", &N);
    getchar(); // consome o '\n' deixado pelo scanf

    FILE *arquivo = fopen("alunos.txt", "w");
    if (arquivo == NULL)
    {
        perror("Erro ao abrir o arquivo");
        return 1;
    }

    for (int i = 0; i < N; i++)
    {
        char nome[100];
        char notas[200];

        printf("\nAluno %d\n", i + 1);
        printf("Nome: ");
        fgets(nome, sizeof(nome), stdin);
        nome[strcspn(nome, "\n")] = '\0'; // remove o '\n' do final

        printf("Notas (separadas por espaço): ");
        fgets(notas, sizeof(notas), stdin);
        notas[strcspn(notas, "\n")] = '\0'; // remove o '\n'

        // Grava no arquivo: nome seguido das notas, tudo na mesma linha
        fprintf(arquivo, "%s %s\n", nome, notas);
    }

    fclose(arquivo);
    printf("\nDados salvos em 'alunos.txt'.\n");
    return 0;
}