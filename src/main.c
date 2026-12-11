#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conexao.h"
#include "persistencia.h"
static void ler(const char *p,char *s,size_t n){size_t k;printf("%s",p);if(!fgets(s,(int)n,stdin)){s[0]=0;return;}k=strcspn(s,"\n");if(s[k]=='\n')s[k]=0;else{int c;while((c=getchar())!='\n'&&c!=EOF){}}}
static int num(const char *p){char s[80],x;int v;for(;;){ler(p,s,sizeof s);if(sscanf(s," %d %c",&v,&x)==1)return v;puts("Digite um numero inteiro valido.");}}
static void cliente_form(Cliente *c){memset(c,0,sizeof *c);ler("Nome completo: ",c->nome_completo,sizeof c->nome_completo);ler("CPF (11 digitos): ",c->cpf,sizeof c->cpf);ler("Nascimento (AAAA-MM-DD): ",c->data_nascimento,sizeof c->data_nascimento);ler("Telefone: ",c->telefone,sizeof c->telefone);ler("E-mail: ",c->email,sizeof c->email);ler("Endereco: ",c->endereco,sizeof c->endereco);}
static void veiculo_form(Veiculo *v){memset(v,0,sizeof *v);ler("Placa: ",v->placa,sizeof v->placa);ler("Modelo: ",v->modelo,sizeof v->modelo);ler("Marca: ",v->marca,sizeof v->marca);v->ano=num("Ano: ");ler("Cor: ",v->cor,sizeof v->cor);v->quilometragem_atual=num("Quilometragem atual: ");ler("Situacao (Disponivel/Alugado/Manutencao/Inativo): ",v->situacao,sizeof v->situacao);v->id_categoria=num("ID da categoria existente: ");}
static void menu_clientes(MYSQL *db){int op,id;Cliente c;do{puts("\nCLIENTES\n1 Inserir\n2 Buscar por ID\n3 Atualizar\n4 Excluir\n5 Listar\n6 Tres consultas JOIN\n0 Voltar");op=num("Opcao: ");switch(op){
case 1:cliente_form(&c);puts(cliente_inserir_db(db,&c)?"Inserido.":"Falha no INSERT; verifique CPF/data e restricoes.");break;
case 2:id=num("ID: ");if(cliente_buscar_db(db,id,&c))printf("%d | %s | %s | %s | %s | %s | %s\n",c.id_cliente,c.nome_completo,c.cpf,c.data_nascimento,c.telefone,c.email,c.endereco);else puts("Nao encontrado.");break;
case 3:id=num("ID a atualizar: ");if(!cliente_buscar_db(db,id,&c)){puts("Nao encontrado.");break;}cliente_form(&c);c.id_cliente=id;puts(cliente_atualizar_db(db,&c)?"Atualizado.":"Falha no UPDATE.");break;
case 4:id=num("ID a excluir: ");puts(cliente_remover_db(db,id)?"DELETE executado.":"Falha no DELETE; pode haver reservas/locacoes vinculadas.");break;
case 5:cliente_listar_db(db);break;case 6:cliente_relatorios_db(db);break;case 0:break;default:puts("Opcao invalida.");}}while(op!=0);}
static void menu_veiculos(MYSQL *db){int op,id;Veiculo v;do{puts("\nVEICULOS\n1 Inserir\n2 Buscar por ID\n3 Atualizar\n4 Excluir\n5 Listar\n6 Tres consultas JOIN\n0 Voltar");op=num("Opcao: ");switch(op){
case 1:veiculo_form(&v);puts(veiculo_inserir_db(db,&v)?"Inserido.":"Falha no INSERT; confira categoria, placa e restricoes.");break;
case 2:id=num("ID: ");if(veiculo_buscar_db(db,id,&v))printf("%d | %s | %s %s | %d | %s | km %d | %s | categoria %d\n",v.id_veiculo,v.placa,v.marca,v.modelo,v.ano,v.cor,v.quilometragem_atual,v.situacao,v.id_categoria);else puts("Nao encontrado.");break;
case 3:id=num("ID a atualizar: ");if(!veiculo_buscar_db(db,id,&v)){puts("Nao encontrado.");break;}veiculo_form(&v);v.id_veiculo=id;puts(veiculo_atualizar_db(db,&v)?"Atualizado.":"Falha no UPDATE.");break;
case 4:id=num("ID a excluir: ");puts(veiculo_remover_db(db,id)?"DELETE executado.":"Falha no DELETE; pode haver locacoes vinculadas.");break;
case 5:veiculo_listar_db(db);break;case 6:veiculo_relatorios_db(db);break;case 0:break;default:puts("Opcao invalida.");}}while(op!=0);}
int main(void){MYSQL *db=conectar_banco();int op;if(!db)return EXIT_FAILURE;do{puts("\n=== LOCADORA MYSQL ===\n1 Clientes\n2 Veiculos\n0 Sair");op=num("Opcao: ");if(op==1)menu_clientes(db);else if(op==2)menu_veiculos(db);else if(op!=0)puts("Opcao invalida.");}while(op!=0);fechar_conexao(db);return EXIT_SUCCESS;}
