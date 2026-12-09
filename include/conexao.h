
#ifndef CONEXAO_H
#define CONEXAO_H

#include <mysql.h>

MYSQL *conectarBanco(void);
void fecharConexao(MYSQL *conexao);

#endif
