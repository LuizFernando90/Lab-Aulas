#include <stdio.h>
#include "disciplina.h"
#include "aluno.h"

int main()
{
    // Criação de disciplinas
    Disciplina *d1 = cria_disciplina("Matemática", 101);
    Disciplina *d2 = cria_disciplina("Português", 102);
    Disciplina *d3 = cria_disciplina("História", 103);

    // Criação de alunos
    Aluno *a1 = cria_aluno("Carlos Silva", 2023001);
    Aluno *a2 = cria_aluno("Maria Santos", 2023002);

    // Matrículas
    matricula_disciplina(a1, d1);
    matricula_disciplina(a1, d2);
    matricula_disciplina(a2, d1);
    matricula_disciplina(a2, d3);

    // Tentativa de matrícula duplicada
    matricula_disciplina(a1, d1); // deve avisar que já está matriculado

    // Exibição
    exibe_aluno(a1);
    exibe_aluno(a2);

    // Liberação de recursos
    exclui_aluno(a1);
    exclui_aluno(a2);
    exclui_disciplina(d1);
    exclui_disciplina(d2);
    exclui_disciplina(d3);

    return 0;
}