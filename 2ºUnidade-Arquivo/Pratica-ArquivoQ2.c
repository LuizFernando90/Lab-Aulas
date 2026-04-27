#include <stdio.h>
#include <stdlib.h>

#define TAM 10

int main()
{
    FILE *entrada = fopen("entrada_q2.txt", "r");
    FILE *saida = fopen("saida_q2.txt", "w");

    if (entrada == NULL || saida == NULL)
    {
        printf("Erro ao abrir arquivos.\n");
        return 1;
    }

    int vetor[TAM];
    int i;

    // Lê os 10 inteiros
    for (i = 0; i < TAM; i++)
    {
        if (fscanf(entrada, "%d", &vetor[i]) != 1)
        {
            printf("Erro na leitura do arquivo (menos de 10 números).\n");
            fclose(entrada);
            fclose(saida);
            return 1;
        }
    }

    // Inicializa menor, maior e soma
    int menor = vetor[0];
    int maior = vetor[0];
    int soma = vetor[0];

    for (i = 1; i < TAM; i++)
    {
        if (vetor[i] < menor)
            menor = vetor[i];
        if (vetor[i] > maior)
            maior = vetor[i];
        soma += vetor[i];
    }

    float media = soma / (float)TAM;

    fprintf(saida, "menor elemento: %d\n", menor);
    fprintf(saida, "maior elemento: %d\n", maior);
    fprintf(saida, "media dos elementos: %f\n", media);

    fclose(entrada);
    fclose(saida);
    printf("Arquivo 'saida_q2.txt' gerado com sucesso.\n");

    return 0;
}