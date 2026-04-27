#ifndef DISCIPLINA_H
#define DISCIPLINA_H

typedef struct disciplina Disciplina;

Disciplina *cria_disciplina(const char *nome, int codigo);
void exclui_disciplina(Disciplina *d);
const char *nome_disciplina(const Disciplina *d);
int codigo_disciplina(const Disciplina *d);

#endif