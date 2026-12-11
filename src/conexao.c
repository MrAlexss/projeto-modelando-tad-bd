#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>
#include "conexao.h"
MYSQL *conectar_banco(void) {
 const char *host=getenv("DB_HOST"),*user=getenv("DB_USER"),*pass=getenv("DB_PASSWORD"),*name=getenv("DB_NAME"),*p=getenv("DB_PORT");
 char *end=NULL; unsigned long port=3306; MYSQL *db=mysql_init(NULL);
 if(!db){fputs("Falha ao inicializar MySQL.\n",stderr);return NULL;}
 if(!host)host="localhost";
 if(!user||!name){fputs("Configure DB_USER e DB_NAME nas variaveis de ambiente.\n",stderr);mysql_close(db);return NULL;}
 if(p&&*p){port=strtoul(p,&end,10);if(!end||*end||port<1||port>65535){fputs("DB_PORT invalida.\n",stderr);mysql_close(db);return NULL;}}
 mysql_options(db,MYSQL_SET_CHARSET_NAME,"utf8mb4");
 if(!mysql_real_connect(db,host,user,pass?pass:"",name,(unsigned int)port,NULL,0)){fprintf(stderr,"Conexao MySQL falhou: %s\n",mysql_error(db));mysql_close(db);return NULL;}
 puts("Conexao MySQL estabelecida.");return db;
}
void fechar_conexao(MYSQL *db){if(db)mysql_close(db);}
