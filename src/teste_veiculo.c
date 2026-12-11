#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#define DB_HOST "localhost"
#define DB_USER "root"
#define DB_PASS "SUA_SENHA"
#define DB_NAME "locadora_veiculos_corrigida"
#define DB_PORT 0

typedef struct {
    int id_veiculo;
    char placa[11];
    char modelo[81];
    char marca[61];
    int ano;
    char cor[31];
    int quilometragem_atual;
    char situacao[16]; /* 'Disponivel', 'Alugado', 'Manutencao', 'Inativo' */
    int id_categoria;
} Veiculo;

static void erro_mysql(MYSQL *conn, const char *contexto) {
    fprintf(stderr, "[ERRO - %s]: %s (codigo %u)\n",
            contexto, mysql_error(conn), mysql_errno(conn));
}

MYSQL *conectar_banco(void) {
    MYSQL *conn = mysql_init(NULL);
    if (conn == NULL) {
        fprintf(stderr, "Falha ao inicializar MYSQL.\n");
        return NULL;
    }

    mysql_options(conn, MYSQL_SET_CHARSET_NAME, "utf8mb4");

    if (mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASS,
                           DB_NAME, DB_PORT, NULL, 0) == NULL) {
        erro_mysql(conn, "conexao");
        mysql_close(conn);
        return NULL;
    }

    return conn;
}

/* =========================================================
 * CRUD DE VEICULO
 * ========================================================= */

/* CREATE (INSERT) */
int inserir_veiculo(MYSQL *conn, Veiculo *v) {
    char placa_esc[25], modelo_esc[165], marca_esc[125], cor_esc[65], sit_esc[35];
    char query[1024];

    mysql_real_escape_string(conn, placa_esc, v->placa, strlen(v->placa));
    mysql_real_escape_string(conn, modelo_esc, v->modelo, strlen(v->modelo));
    mysql_real_escape_string(conn, marca_esc, v->marca, strlen(v->marca));
    mysql_real_escape_string(conn, cor_esc, v->cor, strlen(v->cor));
    mysql_real_escape_string(conn, sit_esc, v->situacao, strlen(v->situacao));

    snprintf(query, sizeof(query),
             "INSERT INTO veiculo "
             "(placa, modelo, marca, ano, cor, quilometragem_atual, situacao, id_categoria) "
             "VALUES ('%s', '%s', '%s', %d, '%s', %d, '%s', %d)",
             placa_esc, modelo_esc, marca_esc, v->ano,
             cor_esc, v->quilometragem_atual, sit_esc, v->id_categoria);

    if (mysql_query(conn, query) != 0) {
        erro_mysql(conn, "INSERT veiculo");
        return 0;
    }

    v->id_veiculo = (int)mysql_insert_id(conn);
    printf("Veiculo inserido com ID %d.\n", v->id_veiculo);
    return 1;
}

/* READ (SELECT de todos os veiculos preenchendo struct Veiculo) */
void listar_veiculos(MYSQL *conn) {
    const char *sql =
        "SELECT id_veiculo, placa, modelo, marca, ano, cor, "
        "quilometragem_atual, situacao, id_categoria "
        "FROM veiculo ORDER BY id_veiculo";

    if (mysql_query(conn, sql) != 0) {
        erro_mysql(conn, "SELECT veiculo");
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (res == NULL) {
        erro_mysql(conn, "mysql_store_result");
        return;
    }

    MYSQL_ROW row;
    printf("\n--- LISTA DE VEICULOS ---\n");
    while ((row = mysql_fetch_row(res)) != NULL) {
        Veiculo v;
        memset(&v, 0, sizeof(Veiculo));
        v.id_veiculo = row[0] ? atoi(row[0]) : 0;
        snprintf(v.placa, sizeof(v.placa), "%s", row[1] ? row[1] : "");
        snprintf(v.modelo, sizeof(v.modelo), "%s", row[2] ? row[2] : "");
        snprintf(v.marca, sizeof(v.marca), "%s", row[3] ? row[3] : "");
        v.ano = row[4] ? atoi(row[4]) : 0;
        snprintf(v.cor, sizeof(v.cor), "%s", row[5] ? row[5] : "");
        v.quilometragem_atual = row[6] ? atoi(row[6]) : 0;
        snprintf(v.situacao, sizeof(v.situacao), "%s", row[7] ? row[7] : "");
        v.id_categoria = row[8] ? atoi(row[8]) : 0;

        printf("ID: %d | Placa: %s | %s %s (%d) | Cor: %s | KM: %d | Sit: %s | CatID: %d\n",
               v.id_veiculo, v.placa, v.marca, v.modelo, v.ano,
               v.cor, v.quilometragem_atual, v.situacao, v.id_categoria);
    }

    mysql_free_result(res);
}

/* UPDATE */
int atualizar_veiculo(MYSQL *conn, const Veiculo *v) {
    char placa_esc[25], modelo_esc[165], marca_esc[125], cor_esc[65], sit_esc[35];
    char query[1024];

    mysql_real_escape_string(conn, placa_esc, v->placa, strlen(v->placa));
    mysql_real_escape_string(conn, modelo_esc, v->modelo, strlen(v->modelo));
    mysql_real_escape_string(conn, marca_esc, v->marca, strlen(v->marca));
    mysql_real_escape_string(conn, cor_esc, v->cor, strlen(v->cor));
    mysql_real_escape_string(conn, sit_esc, v->situacao, strlen(v->situacao));

    snprintf(query, sizeof(query),
             "UPDATE veiculo SET "
             "placa = '%s', modelo = '%s', marca = '%s', ano = %d, "
             "cor = '%s', quilometragem_atual = %d, situacao = '%s', id_categoria = %d "
             "WHERE id_veiculo = %d",
             placa_esc, modelo_esc, marca_esc, v->ano,
             cor_esc, v->quilometragem_atual, sit_esc, v->id_categoria,
             v->id_veiculo);

    if (mysql_query(conn, query) != 0) {
        erro_mysql(conn, "UPDATE veiculo");
        return 0;
    }

    printf("Linhas atualizadas: %llu\n",
           (unsigned long long)mysql_affected_rows(conn));
    return 1;
}

/* DELETE */
int excluir_veiculo(MYSQL *conn, int id_veiculo) {
    char query[256];
    snprintf(query, sizeof(query),
             "DELETE FROM veiculo WHERE id_veiculo = %d", id_veiculo);

    if (mysql_query(conn, query) != 0) {
        erro_mysql(conn, "DELETE veiculo");
        return 0;
    }

    printf("Linhas removidas: %llu\n",
           (unsigned long long)mysql_affected_rows(conn));
    return 1;
}

/* =========================================================
 * 3 CONSULTAS ELABORADAS (SELECT) COM OUTRAS TABELAS
 * ========================================================= */

/* Consulta 1: Veiculos com nome e diaria da categoria, alem da
 * quantidade de locacoes e faturamento total gerado por veiculo */
void consulta_1_faturamento_por_veiculo(MYSQL *conn) {
    const char *sql =
        "SELECT "
        "    v.id_veiculo, "
        "    v.placa, "
        "    v.modelo, "
        "    c.nome AS categoria, "
        "    c.valor_diaria, "
        "    COUNT(l.id_locacao) AS total_locacoes, "
        "    COALESCE(SUM(l.valor_total), 0.00) AS receita_total "
        "FROM veiculo v "
        "INNER JOIN categoria c ON c.id_categoria = v.id_categoria "
        "LEFT JOIN locacao l ON l.id_veiculo = v.id_veiculo "
        "    AND l.situacao <> 'Cancelada' "
        "GROUP BY v.id_veiculo, v.placa, v.modelo, c.nome, c.valor_diaria "
        "ORDER BY receita_total DESC, v.id_veiculo ASC";

    if (mysql_query(conn, sql) != 0) {
        erro_mysql(conn, "Consulta 1");
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    MYSQL_ROW row;
    printf("\n=== CONSULTA 1: RECEITA E LOCACOES POR VEICULO ===\n");
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("ID %s | Placa %s | %s | Cat: %s (Diaria R$ %s) | Locacoes: %s | Receita: R$ %s\n",
               row[0], row[1], row[2], row[3], row[4], row[5], row[6]);
    }
    mysql_free_result(res);
}

/* Consulta 2: Historico detalhado de locacoes unindo veiculo,
 * categoria e cliente (apenas locacoes nao canceladas) */
void consulta_2_historico_veiculo_cliente(MYSQL *conn) {
    const char *sql =
        "SELECT "
        "    v.placa, "
        "    v.marca, "
        "    v.modelo, "
        "    cat.nome AS categoria, "
        "    cli.nome_completo AS cliente, "
        "    l.situacao AS situacao_locacao, "
        "    l.data_hora_retirada, "
        "    l.valor_total "
        "FROM locacao l "
        "INNER JOIN veiculo v ON v.id_veiculo = l.id_veiculo "
        "INNER JOIN categoria cat ON cat.id_categoria = v.id_categoria "
        "INNER JOIN cliente cli ON cli.id_cliente = l.id_cliente "
        "WHERE l.situacao IN ('Em andamento', 'Encerrada', 'Agendada') "
        "ORDER BY l.data_hora_retirada DESC";

    if (mysql_query(conn, sql) != 0) {
        erro_mysql(conn, "Consulta 2");
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    MYSQL_ROW row;
    printf("\n=== CONSULTA 2: HISTORICO VEICULO x CATEGORIA x CLIENTE ===\n");
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("Placa %s (%s %s - %s) | Cliente: %s | Sit: %s | Retirada: %s | Valor: R$ %s\n",
               row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7]);
    }
    mysql_free_result(res);
}

/* Consulta 3: Veiculos com quilometragem acima da media da sua
 * propria categoria (subconsulta correlacionada + JOIN) */
void consulta_3_acima_media_categoria(MYSQL *conn) {
    const char *sql =
        "SELECT "
        "    v.id_veiculo, "
        "    v.placa, "
        "    v.modelo, "
        "    c.nome AS categoria, "
        "    v.quilometragem_atual, "
        "    (SELECT ROUND(AVG(v2.quilometragem_atual), 1) "
        "     FROM veiculo v2 "
        "     WHERE v2.id_categoria = v.id_categoria) AS media_km_categoria "
        "FROM veiculo v "
        "INNER JOIN categoria c ON c.id_categoria = v.id_categoria "
        "WHERE v.quilometragem_atual > ("
        "    SELECT AVG(v3.quilometragem_atual) "
        "    FROM veiculo v3 "
        "    WHERE v3.id_categoria = v.id_categoria"
        ") "
        "ORDER BY v.quilometragem_atual DESC";

    if (mysql_query(conn, sql) != 0) {
        erro_mysql(conn, "Consulta 3");
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    MYSQL_ROW row;
    printf("\n=== CONSULTA 3: VEICULOS ACIMA DA KM MEDIA DA CATEGORIA ===\n");
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("ID %s | Placa %s | %s | Cat: %s | KM Atual: %s | Media Cat: %s km\n",
               row[0], row[1], row[2], row[3], row[4], row[5]);
    }
    mysql_free_result(res);
}

int main(void) {
    MYSQL *conn = conectar_banco();
    if (!conn) return 1;

    /* 1. INSERT */
    Veiculo novo = {
        .id_veiculo = 0,
        .placa = "ABC1D23",
        .modelo = "HB20",
        .marca = "Hyundai",
        .ano = 2023,
        .cor = "Prata",
        .quilometragem_atual = 18500,
        .situacao = "Disponivel",
        .id_categoria = 1
    };
    inserir_veiculo(conn, &novo);

    /* 2. SELECT */
    listar_veiculos(conn);

    /* 3. UPDATE */
    novo.quilometragem_atual = 19200;
    snprintf(novo.situacao, sizeof(novo.situacao), "Manutencao");
    atualizar_veiculo(conn, &novo);

    /* 4. Consultas elaboradas */
    consulta_1_faturamento_por_veiculo(conn);
    consulta_2_historico_veiculo_cliente(conn);
    consulta_3_acima_media_categoria(conn);

    /* 5. DELETE (descomente se quiser apagar o registro de teste ao final) */
    /* excluir_veiculo(conn, novo.id_veiculo); */

    mysql_close(conn);
    return 0;
}