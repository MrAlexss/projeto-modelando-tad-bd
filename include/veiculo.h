#ifndef VEICULO_H
#define VEICULO_H
typedef struct {
    int id_veiculo;
    char placa[11];
    char modelo[81];
    char marca[61];
    int ano;
    char cor[31];
    int quilometragem_atual;
    char situacao[21];
    int id_categoria;
} Veiculo;
#endif
