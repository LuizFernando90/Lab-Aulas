#include <stdio.h>
#include "Produto.h"

int main()
{
    cadastrar_produto("estoque.txt");
    listar_produtos("estoque.txt");
    atualizar_quantidade("estoque.txt", "Notebook", 15);
    listar_produtos("estoque.txt");
    float total = calcular_valor_total_estoque("estoque.txt");
    printf("Valor total do estoque: R$ %.2f\n", total);
    return 0;
}