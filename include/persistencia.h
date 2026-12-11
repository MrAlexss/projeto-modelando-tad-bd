#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include <mysql.h>
#include "cliente.h"
#include "veiculo.h"
int cliente_inserir_db(MYSQL*,const Cliente*); int cliente_atualizar_db(MYSQL*,const Cliente*); int cliente_remover_db(MYSQL*,int); int cliente_buscar_db(MYSQL*,int,Cliente*); int cliente_listar_db(MYSQL*); int cliente_relatorios_db(MYSQL*);
int veiculo_inserir_db(MYSQL*,const Veiculo*); int veiculo_atualizar_db(MYSQL*,const Veiculo*); int veiculo_remover_db(MYSQL*,int); int veiculo_buscar_db(MYSQL*,int,Veiculo*); int veiculo_listar_db(MYSQL*); int veiculo_relatorios_db(MYSQL*);
#endif
