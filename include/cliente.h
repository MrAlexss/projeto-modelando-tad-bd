#ifndef CLIENTE_H
#define CLIENTE_H
typedef struct {
    int id_cliente;
    char nome_completo[151];
    char cpf[12];
    char data_nascimento[11]; /* YYYY-MM-DD */
    char telefone[21];
    char email[151];
    char endereco[256];
} Cliente;
#endif
