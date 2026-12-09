# Locadora de Veículos – TADs em C

Implementação dos TADs `Cliente` e `Veiculo` usando listas simplesmente encadeadas e alocação dinâmica.

## Estrutura
- `include/cliente.h` e `include/veiculo.h`: declarações dos TADs e protótipos.
- `src/cliente.c` e `src/veiculo.c`: implementação de todas as operações.
- `src/main.c`: menu interativo com registros demonstrativos e operações de cadastro, busca, atualização, remoção e listagem.

## Compilar (GCC)
Na pasta raiz do projeto, execute:

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c src/cliente.c src/veiculo.c -o locadora
```

No Windows, execute `locadora.exe` (ou `.locadora.exe` no PowerShell, usando `./locadora.exe` no Git Bash).

## Validações
- IDs devem ser positivos e únicos.
- CPF deve conter 11 dígitos e ser único.
- Placa deve ter de 1 a 7 caracteres e ser única.
- Campos textuais obrigatórios não podem ficar vazios.
- Ano deve estar entre 1886 e 2100; quilometragem não pode ser negativa.
- Falhas de alocação, parâmetros inválidos, listas vazias e registros inexistentes são tratados.

Os dados ficam em memória durante a execução; esta etapa não implementa persistência no banco de dados.
