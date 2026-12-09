#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "veiculo.h"

static int texto_valido(const char *s, size_t capacidade) {
    return s != NULL && memchr(s, '\0', capacidade) != NULL && s[0] != '\0';
}

static int veiculo_valido(Veiculo v) {
    return v.id_veiculo > 0 && texto_valido(v.placa, sizeof v.placa) && strlen(v.placa) <= 7 &&
           texto_valido(v.modelo, sizeof v.modelo) && texto_valido(v.marca, sizeof v.marca) &&
           v.ano >= 1886 && v.ano <= 2100 && texto_valido(v.cor, sizeof v.cor) &&
           v.quilometragem_atual >= 0.0 && texto_valido(v.situacao, sizeof v.situacao) && v.id_categoria > 0;
}

void inicializar_veiculos(ListaVeiculos *lista) {
    if (lista != NULL) lista->inicio = NULL;
}

void liberar_veiculos(ListaVeiculos *lista) {
    NoVeiculo *atual, *proximo;
    if (lista == NULL) return;
    atual = lista->inicio;
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    lista->inicio = NULL;
}

int inserir_veiculo(ListaVeiculos *lista, Veiculo novo) {
    NoVeiculo *atual, *novo_no;
    if (lista == NULL || !veiculo_valido(novo)) return 0;
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        if (atual->dados.id_veiculo == novo.id_veiculo || strcmp(atual->dados.placa, novo.placa) == 0) return 0;
    novo_no = (NoVeiculo *)malloc(sizeof(NoVeiculo));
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

int remover_veiculo(ListaVeiculos *lista, int id_veiculo) {
    NoVeiculo *atual, *anterior = NULL;
    if (lista == NULL || id_veiculo <= 0 || lista->inicio == NULL) return 0;
    atual = lista->inicio;
    while (atual != NULL && atual->dados.id_veiculo != id_veiculo) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) return 0;
    if (anterior == NULL) lista->inicio = atual->proximo;
    else anterior->proximo = atual->proximo;
    free(atual);
    return 1;
}

Veiculo *buscar_veiculo_por_id(const ListaVeiculos *lista, int id_veiculo) {
    NoVeiculo *atual;
    if (lista == NULL || id_veiculo <= 0) return NULL;
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        if (atual->dados.id_veiculo == id_veiculo) return &atual->dados;
    return NULL;
}

Veiculo *buscar_veiculo_por_placa(const ListaVeiculos *lista, const char *placa) {
    NoVeiculo *atual;
    if (lista == NULL || placa == NULL || placa[0] == '\0' || strlen(placa) > 7) return NULL;
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        if (strcmp(atual->dados.placa, placa) == 0) return &atual->dados;
    return NULL;
}

int atualizar_veiculo(ListaVeiculos *lista, int id_veiculo, Veiculo novos_dados) {
    NoVeiculo *atual;
    if (lista == NULL || id_veiculo <= 0 || !veiculo_valido(novos_dados) || novos_dados.id_veiculo != id_veiculo) return 0;
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        if (atual->dados.id_veiculo == id_veiculo) break;
    if (atual == NULL) return 0;
    for (NoVeiculo *outro = lista->inicio; outro != NULL; outro = outro->proximo)
        if (outro != atual && strcmp(outro->dados.placa, novos_dados.placa) == 0) return 0;
    atual->dados = novos_dados;
    return 1;
}

void listar_veiculos(const ListaVeiculos *lista) {
    NoVeiculo *atual;
    if (lista == NULL) { printf("Erro: lista de veiculos invalida.\n"); return; }
    if (lista->inicio == NULL) { printf("Nenhum veiculo cadastrado.\n"); return; }
    printf("\n--- FROTA CADASTRADA ---\n");
    for (atual = lista->inicio; atual != NULL; atual = atual->proximo)
        printf("ID: %d | Placa: %s | %s %s | Ano: %d | Cor: %s\nKm: %.1f | Situacao: %s | Categoria: %d\n\n",
               atual->dados.id_veiculo, atual->dados.placa, atual->dados.marca, atual->dados.modelo,
               atual->dados.ano, atual->dados.cor, atual->dados.quilometragem_atual,
               atual->dados.situacao, atual->dados.id_categoria);
}
