#ifndef VEICULO_H
#define VEICULO_H

/* TAD Veiculo: cadastro de veículos em lista simplesmente encadeada. */
typedef struct {
    int id_veiculo;
    char placa[8];
    char modelo[51];
    char marca[51];
    int ano;
    char cor[31];
    double quilometragem_atual;
    char situacao[21];
    int id_categoria;
} Veiculo;

typedef struct NoVeiculo {
    Veiculo dados;
    struct NoVeiculo *proximo;
} NoVeiculo;

typedef struct {
    NoVeiculo *inicio;
} ListaVeiculos;

void inicializar_veiculos(ListaVeiculos *lista);
void liberar_veiculos(ListaVeiculos *lista);
int inserir_veiculo(ListaVeiculos *lista, Veiculo novo);
int remover_veiculo(ListaVeiculos *lista, int id_veiculo);
Veiculo *buscar_veiculo_por_id(const ListaVeiculos *lista, int id_veiculo);
Veiculo *buscar_veiculo_por_placa(const ListaVeiculos *lista, const char *placa);
int atualizar_veiculo(ListaVeiculos *lista, int id_veiculo, Veiculo novos_dados);
void listar_veiculos(const ListaVeiculos *lista);

#endif
