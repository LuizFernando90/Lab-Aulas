#include "Ingresso.h"

int main()
{
    cadastrar_ingresso("ingressos.txt");
    imprimir_ingressos("ingressos.txt");
    alterar_preco("ingressos.txt", "ShowX");
    imprimir_ingressos("ingressos.txt");
    return 0;
}