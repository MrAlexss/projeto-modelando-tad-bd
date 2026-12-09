#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cliente.h"
#include "veiculo.h"

static void ler_texto(const char *rotulo, char *destino, size_t tamanho) {
    size_t n;
    printf("%s", rotulo);
    if (fgets(destino, (int)tamanho, stdin) == NULL) { destino[0] = '\0'; return; }
    n = strcspn(destino, "\n");
    if (destino[n] == '\n') destino[n] = '\0';
    else { int ch; while ((ch = getchar()) != '\n' && ch != EOF) {} }
}

static int ler_int(const char *rotulo) {
    char linha[80], extra;
    int valor;
    for (;;) {
        ler_texto(rotulo, linha, sizeof linha);
        if (sscanf(linha, " %d %c", &valor, &extra) == 1) return valor;
        printf("Entrada invalida. Digite um numero inteiro.\n");
    }
}

static double ler_double(const char *rotulo) {
    char linha[80], extra;
    double valor;
    for (;;) {
        ler_texto(rotulo, linha, sizeof linha);
        if (sscanf(linha, " %lf %c", &valor, &extra) == 1) return valor;
        printf("Entrada invalida. Digite um numero.\n");
    }
}

static Cliente ler_cliente(void) {
    Cliente c;
    memset(&c, 0, sizeof c);
    c.id_cliente = ler_int("ID do cliente: ");
    ler_texto("Nome completo: ", c.nome_completo, sizeof c.nome_completo);
    ler_texto("CPF (11 digitos): ", c.cpf, sizeof c.cpf);
    ler_texto("Data de nascimento (DD/MM/AAAA): ", c.data_nascimento, sizeof c.data_nascimento);
    ler_texto("Telefone: ", c.telefone, sizeof c.telefone);
    ler_texto("E-mail: ", c.email, sizeof c.email);
    ler_texto("Endereco: ", c.endereco, sizeof c.endereco);
    return c;
}

static Veiculo ler_veiculo(void) {
    Veiculo v;
    memset(&v, 0, sizeof v);
    v.id_veiculo = ler_int("ID do veiculo: ");
    ler_texto("Placa (ate 7 caracteres): ", v.placa, sizeof v.placa);
    ler_texto("Modelo: ", v.modelo, sizeof v.modelo);
    ler_texto("Marca: ", v.marca, sizeof v.marca);
    v.ano = ler_int("Ano: ");
    ler_texto("Cor: ", v.cor, sizeof v.cor);
    v.quilometragem_atual = ler_double("Quilometragem atual: ");
    ler_texto("Situacao (Disponivel/Manutencao/Alugado): ", v.situacao, sizeof v.situacao);
    v.id_categoria = ler_int("ID da categoria: ");
    return v;
}

static void menu_clientes(ListaClientes *clientes) {
    int op, id;
    char cpf[12];
    Cliente *encontrado;
    do {
        printf("\n=== GERENCIAMENTO DE CLIENTES ===\n1 - Cadastrar\n2 - Buscar por ID\n3 - Buscar por CPF\n4 - Atualizar\n5 - Remover\n6 - Listar\n0 - Voltar\n");
        op = ler_int("Opcao: ");
        switch (op) {
            case 1: { Cliente c = ler_cliente(); printf(inserir_cliente(clientes, c) ? "Cliente cadastrado.\n" : "Nao foi possivel cadastrar. Verifique os dados, duplicidade ou memoria.\n"); break; }
            case 2:
                id = ler_int("ID para busca: "); encontrado = buscar_cliente_por_id(clientes, id);
                if (encontrado) printf("Encontrado: %s | CPF: %s | Telefone: %s\n", encontrado->nome_completo, encontrado->cpf, encontrado->telefone);
                else { printf("Cliente nao encontrado ou lista vazia.\n"); }
                break;
            case 3:
                ler_texto("CPF para busca: ", cpf, sizeof cpf); encontrado = buscar_cliente_por_cpf(clientes, cpf);
                if (encontrado) printf("Encontrado: ID %d | %s | E-mail: %s\n", encontrado->id_cliente, encontrado->nome_completo, encontrado->email);
                else { printf("Cliente nao encontrado ou CPF invalido.\n"); }
                break;
            case 4: {
                Cliente novo; id = ler_int("ID do cliente que sera atualizado: ");
                if (!buscar_cliente_por_id(clientes, id)) { printf("Cliente nao encontrado.\n"); break; }
                printf("Informe os novos dados (mantenha o mesmo ID).\n"); novo = ler_cliente();
                printf(atualizar_cliente(clientes, id, novo) ? "Cadastro atualizado.\n" : "Falha ao atualizar. Verifique os dados ou CPF duplicado.\n"); break;
            }
            case 5: id = ler_int("ID do cliente a remover: "); printf(remover_cliente(clientes, id) ? "Cliente removido.\n" : "Cliente nao encontrado ou lista vazia.\n"); break;
            case 6: listar_clientes(clientes); break;
            case 0: break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);
}

static void menu_veiculos(ListaVeiculos *veiculos) {
    int op, id;
    char placa[8];
    Veiculo *encontrado;
    do {
        printf("\n=== GERENCIAMENTO DE VEICULOS ===\n1 - Cadastrar\n2 - Buscar por ID\n3 - Buscar por placa\n4 - Atualizar\n5 - Remover\n6 - Listar frota\n0 - Voltar\n");
        op = ler_int("Opcao: ");
        switch (op) {
            case 1: { Veiculo v = ler_veiculo(); printf(inserir_veiculo(veiculos, v) ? "Veiculo cadastrado.\n" : "Nao foi possivel cadastrar. Verifique os dados, duplicidade ou memoria.\n"); break; }
            case 2:
                id = ler_int("ID para busca: "); encontrado = buscar_veiculo_por_id(veiculos, id);
                if (encontrado) printf("Encontrado: %s %s | Placa: %s | Situacao: %s\n", encontrado->marca, encontrado->modelo, encontrado->placa, encontrado->situacao);
                else { printf("Veiculo nao encontrado ou lista vazia.\n"); }
                break;
            case 3:
                ler_texto("Placa para busca: ", placa, sizeof placa); encontrado = buscar_veiculo_por_placa(veiculos, placa);
                if (encontrado) printf("Encontrado: ID %d | %s %s | Km: %.1f\n", encontrado->id_veiculo, encontrado->marca, encontrado->modelo, encontrado->quilometragem_atual);
                else { printf("Veiculo nao encontrado ou placa invalida.\n"); }
                break;
            case 4: {
                Veiculo novo; id = ler_int("ID do veiculo que sera atualizado: ");
                if (!buscar_veiculo_por_id(veiculos, id)) { printf("Veiculo nao encontrado.\n"); break; }
                printf("Informe os novos dados (mantenha o mesmo ID).\n"); novo = ler_veiculo();
                printf(atualizar_veiculo(veiculos, id, novo) ? "Veiculo atualizado.\n" : "Falha ao atualizar. Verifique os dados ou placa duplicada.\n"); break;
            }
            case 5: id = ler_int("ID do veiculo a remover: "); printf(remover_veiculo(veiculos, id) ? "Veiculo removido.\n" : "Veiculo nao encontrado ou lista vazia.\n"); break;
            case 6: listar_veiculos(veiculos); break;
            case 0: break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);
}

int main(void) {
    ListaClientes clientes;
    ListaVeiculos veiculos;
    int op;
    inicializar_clientes(&clientes);
    inicializar_veiculos(&veiculos);

    /* Registros demonstrativos para iniciar uma simulacao realista. */
    {
        Cliente c = {1, "Mariana Costa", "12345678901", "15/04/1995", "31999990000", "mariana@email.com", "Rua das Flores, 120"};
        Veiculo v = {1, "ABC1D23", "Onix", "Chevrolet", 2022, "Prata", 32500.0, "Disponivel", 2};
        if (!inserir_cliente(&clientes, c)) printf("Aviso: nao foi possivel carregar cliente demonstrativo.\n");
        if (!inserir_veiculo(&veiculos, v)) printf("Aviso: nao foi possivel carregar veiculo demonstrativo.\n");
    }

    do {
        printf("\n=====================================\n");
        printf("       SISTEMA DA LOCADORA\n");
        printf("=====================================\n");
        printf("1 - Gerenciar clientes\n2 - Gerenciar veiculos\n3 - Listar todos os clientes\n4 - Listar toda a frota\n0 - Encerrar\n");
        op = ler_int("Escolha uma opcao: ");
        switch (op) {
            case 1: menu_clientes(&clientes); break;
            case 2: menu_veiculos(&veiculos); break;
            case 3: listar_clientes(&clientes); break;
            case 4: listar_veiculos(&veiculos); break;
            case 0: printf("Encerrando o sistema...\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);

    /* Toda a memoria dinamica e liberada antes do encerramento. */
    liberar_clientes(&clientes);
    liberar_veiculos(&veiculos);
    return 0;
}
