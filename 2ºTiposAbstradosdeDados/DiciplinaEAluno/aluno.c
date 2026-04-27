#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"

#define MAX_DISCIPLINAS 10

struct aluno
{
    char nome[100];
    int matricula;
    Disciplina *disciplinas[MAX_DISCIPLINAS];
    int num_disciplinas;
};

Aluno *cria_aluno(const char *nome, int matricula)
{
    Aluno *novo = (Aluno *)malloc(sizeof(Aluno));
    if (novo == NULL)
    {
        fprintf(stderr, "Erro ao alocar memória para aluno.\n");
        exit(1);
    }
    strncpy(novo->nome, nome, 100);
    novo->nome[99] = '\0';
    novo->matricula = matricula;
    novo->num_disciplinas = 0;
    return novo;
}

int matricula_disciplina(Aluno *aluno, Disciplina *disciplina)
{
    if (aluno == NULL || disciplina == NULL)
        return 0;
    if (aluno->num_disciplinas >= MAX_DISCIPLINAS)
    {
        printf("Limite de disciplinas atingido para %s.\n", aluno->nome);
        return 0;
    }
    for (int i = 0; i < aluno->num_disciplinas; i++)
    {
        if (aluno->disciplinas[i] == disciplina)
        {
            printf("%s já está matriculado na disciplina %s.\n", aluno->nome, nome_disciplina(disciplina));
            return 0;
        }
    }
    aluno->disciplinas[aluno->num_disciplinas++] = disciplina;
    return 1;
}

void exibe_aluno(const Aluno *aluno)
{
    if (aluno == NULL)
        return;
    printf("\nAluno: %s (Matrícula: %d)\n", aluno->nome, aluno->matricula);
    printf("Disciplinas matriculadas:\n");
    if (aluno->num_disciplinas == 0)
    {
        printf("  Nenhuma.\n");
        return;
    }
    for (int i = 0; i < aluno->num_disciplinas; i++)
    {
        const char *nome = nome_disciplina(aluno->disciplinas[i]);
        int cod = codigo_disciplina(aluno->disciplinas[i]);
        printf("  %s (Código: %d)\n", nome, cod);
    }
}

void exclui_aluno(Aluno *aluno)
{
    free(aluno);
}