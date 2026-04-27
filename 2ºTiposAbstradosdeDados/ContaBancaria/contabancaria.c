#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contabancaria.h"

struct contabancaria
{
    char titular[100];
    int numero;
    double saldo;
};

ContaBancaria *cria_conta(const char *titular, int numero, double saldo)
{
    ContaBancaria *nova = (ContaBancaria *)malloc(sizeof(ContaBancaria));
    if (nova == NULL)
    {
        fprintf(stderr, "Erro de alocação de memória.\n");
        exit(1);
    }
    strncpy(nova->titular, titular, 100);
    nova->titular[99] = '\0';
    nova->numero = numero;
    nova->saldo = saldo;
    return nova;
}

void deposita(ContaBancaria *conta, double valor)
{
    if (conta != NULL)
        conta->saldo += valor;
}

int saca(ContaBancaria *conta, double valor)
{
    if (conta != NULL && conta->saldo >= valor)
    {
        conta->saldo -= valor;
        return 1;
    }
    return 0;
}

int transfere(ContaBancaria *origem, ContaBancaria *destino, double valor)
{
    if (origem == NULL || destino == NULL)
        return 0;
    if (saca(origem, valor))
    {
        deposita(destino, valor);
        return 1;
    }
    return 0;
}

double saldo(const ContaBancaria *conta)
{
    return (conta != NULL) ? conta->saldo : 0.0;
}

void exclui_conta(ContaBancaria *conta)
{
    free(conta);
}