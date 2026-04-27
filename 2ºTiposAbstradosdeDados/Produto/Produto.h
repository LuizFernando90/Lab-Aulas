#ifndef PRODUTO_H
#define PRODUTO_H

void cadastrar_produto(const char *arquivo);
void listar_produtos(const char *arquivo);
void atualizar_quantidade(const char *arquivo, const char *nome, int nova_qtd);
float calcular_valor_total_estoque(const char *arquivo);

#endif