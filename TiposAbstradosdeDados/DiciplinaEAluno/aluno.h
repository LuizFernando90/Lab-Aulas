#ifndef ALUNO_H
#define ALUNO_H

#include "disciplina.h"

typedef struct aluno Aluno;

Aluno *cria_aluno(const char *nome, int matricula);
int matricula_disciplina(Aluno *aluno, Disciplina *disciplina);
void exibe_aluno(const Aluno *aluno); // auxiliar para demonstração
void exclui_aluno(Aluno *aluno);

#endif