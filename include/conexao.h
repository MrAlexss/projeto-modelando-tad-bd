#ifndef CONEXAO_H
#define CONEXAO_H
#include <mysql.h>
MYSQL *conectar_banco(void);
void fechar_conexao(MYSQL *conexao);
#endif
