#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "disciplina.h"

struct disciplina
{
    char nome[100];
    int codigo;
};

Disciplina *cria_disciplina(const char *nome, int codigo)
{
    Disciplina *nova = (Disciplina *)malloc(sizeof(Disciplina));
    if (nova == NULL)
    {
        fprintf(stderr, "Erro ao alocar memória para disciplina.\n");
        exit(1);
    }
    strncpy(nova->nome, nome, 100);
    nova->nome[99] = '\0';
    nova->codigo = codigo;
    return nova;
}

void exclui_disciplina(Disciplina *d)
{
    free(d);
}

const char *nome_disciplina(const Disciplina *d)
{
    return (d != NULL) ? d->nome : NULL;
}

int codigo_disciplina(const Disciplina *d)
{
    return (d != NULL) ? d->codigo : -1;
}