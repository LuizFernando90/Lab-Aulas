#ifndef CONTABANCARIA_H
#define CONTABANCARIA_H

typedef struct contabancaria ContaBancaria;

/* Cria uma conta alocada dinamicamente. Retorna o ponteiro para a conta. */
ContaBancaria *cria_conta(const char *titular, int numero, double saldo);

/* Deposita um valor na conta. */
void deposita(ContaBancaria *conta, double valor);

/* Saca um valor da conta. Retorna 1 se bem-sucedido, 0 se saldo insuficiente. */
int saca(ContaBancaria *conta, double valor);

/* Transfere um valor de uma conta para outra. Retorna 1 se bem-sucedido, 0 caso contrário. */
int transfere(ContaBancaria *origem, ContaBancaria *destino, double valor);

/* Retorna o saldo da conta. */
double saldo(const ContaBancaria *conta);

/* Libera a memória alocada para a conta. */
void exclui_conta(ContaBancaria *conta);

#endif