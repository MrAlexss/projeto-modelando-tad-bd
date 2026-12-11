#ifndef BANCO_DADOS_H
#define BANCO_DADOS_H

#include <mysql.h>
#include "cliente.h"

/* CRUD persistente de clientes. */
int cadastrar_cliente_db(MYSQL *conexao, const Cliente *cliente, int *novo_id);
int listar_clientes_db(MYSQL *conexao);
int buscar_cliente_db(MYSQL *conexao, int id_cliente);
int atualizar_cliente_db(MYSQL *conexao, int id_cliente, const Cliente *cliente);
int remover_cliente_db(MYSQL *conexao, int id_cliente);

/* Consultas com JOIN, COUNT e SUM para demonstracao no trabalho. */
int consultar_reservas_clientes_db(MYSQL *conexao);
int consultar_historico_locacoes_db(MYSQL *conexao);
int consultar_resumo_locacoes_db(MYSQL *conexao);

#endif
