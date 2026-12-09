#ifndef CLIENTE_H
#define CLIENTE_H

/* TAD Cliente: cadastro de clientes em lista simplesmente encadeada. */
typedef struct {
    int id_cliente;
    char nome_completo[101];
    char cpf[12];
    char data_nascimento[11];
    char telefone[21];
    char email[101];
    char endereco[151];
} Cliente;

typedef struct NoCliente {
    Cliente dados;
    struct NoCliente *proximo;
} NoCliente;

typedef struct {
    NoCliente *inicio;
} ListaClientes;

void inicializar_clientes(ListaClientes *lista);
void liberar_clientes(ListaClientes *lista);
int inserir_cliente(ListaClientes *lista, Cliente novo);
int remover_cliente(ListaClientes *lista, int id_cliente);
Cliente *buscar_cliente_por_id(const ListaClientes *lista, int id_cliente);
Cliente *buscar_cliente_por_cpf(const ListaClientes *lista, const char *cpf);
int atualizar_cliente(ListaClientes *lista, int id_cliente, Cliente novos_dados);
void listar_clientes(const ListaClientes *lista);

#endif
