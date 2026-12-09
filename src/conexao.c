
#include <stdio.h>
#include "conexao.h"

MYSQL *conectarBanco(void) {

    MYSQL *conexao = mysql_init(NULL);

    if (conexao == NULL) {
        printf("Erro ao inicializar o MySQL.\n");
        return NULL;
    }

    if (mysql_real_connect(
        conexao,
        "localhost",
        "root",
        "admin",
        "locadora_veiculos",
        3306,
        NULL,
        0
    ) == NULL) {

        printf("Erro na conexao: %s\n",
               mysql_error(conexao));

        mysql_close(conexao);
        return NULL;
    }

    printf("Conexao com o banco realizada!\n");

    return conexao;
}

void fecharConexao(MYSQL *conexao) {

    if (conexao != NULL) {
        mysql_close(conexao);
    }
}
