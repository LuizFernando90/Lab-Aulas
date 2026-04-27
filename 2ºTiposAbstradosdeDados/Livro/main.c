#include "Livro.h"

int main()
{
    cadastrar_livro("biblioteca.txt");
    listar_livros("biblioteca.txt");
    buscar_livros_por_autor("biblioteca.txt", "Machado de Assis");
    remover_livro_pelo_titulo("biblioteca.txt", "Dom Casmurro");
    listar_livros("biblioteca.txt");
    return 0;
}