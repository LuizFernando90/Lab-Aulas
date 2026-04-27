#include <stdio.h>
#include "contabancaria.h"

int main()
{
    ContaBancaria *c1 = cria_conta("Alice", 1001, 1500.0);
    ContaBancaria *c2 = cria_conta("Bob", 1002, 500.0);

    printf("Saldo inicial de %s: R$ %.2f\n", "Alice", saldo(c1));
    printf("Saldo inicial de %s: R$ %.2f\n", "Bob", saldo(c2));

    deposita(c1, 200.0);
    printf("Após depósito de 200, saldo de Alice: R$ %.2f\n", saldo(c1));

    if (saca(c2, 100.0))
        printf("Saque de 100 realizado em Bob. Saldo: R$ %.2f\n", saldo(c2));
    else
        printf("Saldo insuficiente para saque em Bob.\n");

    if (transfere(c1, c2, 300.0))
        printf("Transferência de 300 de Alice para Bob realizada.\n");
    else
        printf("Transferência falhou.\n");
    printf("Saldo Alice: R$ %.2f\n", saldo(c1));
    printf("Saldo Bob: R$ %.2f\n", saldo(c2));

    exclui_conta(c1);
    exclui_conta(c2);
    return 0;
}