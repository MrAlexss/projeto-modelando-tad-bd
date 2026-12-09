#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "cliente.h"

static int texto_valido(const char *s, size_t capacidade) {
    return s != NULL && memchr(s, '\0', capacidade) != NULL && s[0] != '\0';
}

static int cpf_valido(const char *cpf) {
    int i;
    if (cpf == NULL || strlen(cpf) != 11) return 0;
    for (i = 0; i < 11; i++) if (!isdigit((unsigned char)cpf[i])) return 0;
    return 1;
}

static int cliente_valido(Cliente c) {
    return c.id_cliente > 0 && texto_valido(c.nome_completo, sizeof c.nome_completo) &&
           cpf_valido(c.cpf) && texto_valido(c.data_nascimento, sizeof c.data_nascimento) &&
           texto_valido(c.telefone, sizeof c.telefone) && texto_valido(c.email, sizeof c.email) &&
           strchr(c.email, '@') != NULL && texto_valido(c.endereco, sizeof c.endereco);
}

void inicializar_clientes(ListaClientes *lista) {
    if (lista != NULL) lista->inicio = NULL;
}

void liberar_clientes(ListaClientes *lista) {
    NoCliente *atual, *proximo;
    if (lista == NULL) return;
    atual = lista->inicio;
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    lista->inicio = NULL;
}

int inserir_cliente(ListaClientes *lista, Cliente novo) {
    NoCliente *atual, *novo_no;
    if (lista == NULL || !cliente_valido(novo)) return 0;
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        if (atual->dados.id_cliente == novo.id_cliente || strcmp(atual->dados.cpf, novo.cpf) == 0) return 0;
    novo_no = (NoCliente *)malloc(sizeof(NoCliente));
    if (novo_no == NULL) return 0;
    novo_no->dados = novo;
    novo_no->proximo = NULL;
    if (lista->inicio == NULL) lista->inicio = novo_no;
    else {
        atual = lista->inicio;
        while (atual->proximo != NULL) atual = atual->proximo;
        atual->proximo = novo_no;
    }
    return 1;
}

int remover_cliente(ListaClientes *lista, int id_cliente) {
    NoCliente *atual, *anterior = NULL;
    if (lista == NULL || id_cliente <= 0 || lista->inicio == NULL) return 0;
    atual = lista->inicio;
    while (atual != NULL && atual->dados.id_cliente != id_cliente) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) return 0;
    if (anterior == NULL) lista->inicio = atual->proximo;
    else anterior->proximo = atual->proximo;
    free(atual);
    return 1;
}

Cliente *buscar_cliente_por_id(const ListaClientes *lista, int id_cliente) {
    NoCliente *atual;
    if (lista == NULL || id_cliente <= 0) return NULL;
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        if (atual->dados.id_cliente == id_cliente) return &atual->dados;
    return NULL;
}

Cliente *buscar_cliente_por_cpf(const ListaClientes *lista, const char *cpf) {
    NoCliente *atual;
    if (lista == NULL || !cpf_valido(cpf)) return NULL;
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        if (strcmp(atual->dados.cpf, cpf) == 0) return &atual->dados;
    return NULL;
}

int atualizar_cliente(ListaClientes *lista, int id_cliente, Cliente novos_dados) {
    NoCliente *atual;
    if (lista == NULL || id_cliente <= 0 || !cliente_valido(novos_dados) || novos_dados.id_cliente != id_cliente) return 0;
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo) {
        if (atual->dados.id_cliente == id_cliente) break;
    }
    if (atual == NULL) return 0;
    for (NoCliente *outro = lista->inicio; outro != NULL; outro = outro->proximo)
        if (outro != atual && strcmp(outro->dados.cpf, novos_dados.cpf) == 0) return 0;
    atual->dados = novos_dados;
    return 1;
}

void listar_clientes(const ListaClientes *lista) {
    NoCliente *atual;
    if (lista == NULL) { printf("Erro: lista de clientes invalida.\n"); return; }
    if (lista->inicio == NULL) { printf("Nenhum cliente cadastrado.\n"); return; }
    printf("\n--- CLIENTES CADASTRADOS ---\n");
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        printf("ID: %d | Nome: %s | CPF: %s | Nascimento: %s\nTelefone: %s | E-mail: %s\nEndereco: %s\n\n",
               atual->dados.id_cliente, atual->dados.nome_completo, atual->dados.cpf,
               atual->dados.data_nascimento, atual->dados.telefone, atual->dados.email, atual->dados.endereco);
}
