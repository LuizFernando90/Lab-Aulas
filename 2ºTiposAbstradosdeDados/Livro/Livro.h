#ifndef LIVRO_H
#define LIVRO_H

void cadastrar_livro(const char *arquivo);
void listar_livros(const char *arquivo);
void buscar_livros_por_autor(const char *arquivo, const char *autor);
void remover_livro_pelo_titulo(const char *arquivo, const char *titulo);

#endif