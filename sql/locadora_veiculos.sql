-- =====================================================
-- BANCO DE DADOS: LOCADORA DE VEICULOS 
-- SGBD: MySQL 8.0+
--
-- Correcoes conforme os comentarios do professor:
-- 1. Nao ha TRIGGERS neste arquivo.
-- 2. A locacao precisa usar o mesmo cliente da reserva.
-- 3. A categoria do veiculo precisa ser a mesma categoria
--    solicitada na reserva.
--

-- =====================================================

CREATE DATABASE IF NOT EXISTS locadora_veiculos
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;

USE locadora_veiculos;

-- Para executar este arquivo novamente do zero, apague
-- previamente as tabelas na ordem inversa das dependencias.
-- Este script NAO apaga tabelas nem dados existentes.

-- =====================================================
-- 1. CLIENTE
-- =====================================================

CREATE TABLE IF NOT EXISTS cliente (
    id_cliente INT AUTO_INCREMENT PRIMARY KEY,
    nome_completo VARCHAR(150) NOT NULL,
    cpf CHAR(11) NOT NULL UNIQUE,
    data_nascimento DATE NOT NULL,
    telefone VARCHAR(20) NOT NULL,
    email VARCHAR(150) NOT NULL,
    endereco VARCHAR(255) NOT NULL
) ENGINE = InnoDB;

-- =====================================================
-- 2. CATEGORIA
-- =====================================================

CREATE TABLE IF NOT EXISTS categoria (
    id_categoria INT AUTO_INCREMENT PRIMARY KEY,
    nome VARCHAR(60) NOT NULL UNIQUE,
    descricao VARCHAR(255),
    valor_diaria DECIMAL(10,2) NOT NULL,
    CONSTRAINT chk_categoria_diaria CHECK (valor_diaria >= 0)
) ENGINE = InnoDB;

-- =====================================================
-- 3. VEICULO
-- A chave UNIQUE composta permite validar a categoria
-- junto com o identificador do veiculo.
-- =====================================================

CREATE TABLE IF NOT EXISTS veiculo (
    id_veiculo INT AUTO_INCREMENT PRIMARY KEY,
    placa VARCHAR(10) NOT NULL UNIQUE,
    modelo VARCHAR(80) NOT NULL,
    marca VARCHAR(60) NOT NULL,
    ano SMALLINT NOT NULL,
    cor VARCHAR(30) NOT NULL,
    quilometragem_atual INT NOT NULL DEFAULT 0,
    situacao ENUM(
        'Disponivel',
        'Alugado',
        'Manutencao',
        'Inativo'
    ) NOT NULL DEFAULT 'Disponivel',
    id_categoria INT NOT NULL,

    CONSTRAINT chk_veiculo_ano CHECK (ano >= 1900),
    CONSTRAINT chk_veiculo_km CHECK (quilometragem_atual >= 0),

    CONSTRAINT fk_veiculo_categoria
        FOREIGN KEY (id_categoria)
        REFERENCES categoria(id_categoria)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CONSTRAINT uq_veiculo_id_categoria
        UNIQUE (id_veiculo, id_categoria)
) ENGINE = InnoDB;

-- =====================================================
-- 4. RESERVA
-- A chave UNIQUE composta permite que LOCACAO referencie
-- simultaneamente a reserva, o cliente e a categoria.
-- =====================================================

CREATE TABLE IF NOT EXISTS reserva (
    id_reserva INT AUTO_INCREMENT PRIMARY KEY,
    data_reserva DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    data_prevista_retirada DATETIME NOT NULL,
    data_prevista_devolucao DATETIME NOT NULL,
    situacao ENUM(
        'Pendente',
        'Confirmada',
        'Cancelada',
        'Efetivada'
    ) NOT NULL DEFAULT 'Pendente',
    id_cliente INT NOT NULL,
    id_categoria INT NOT NULL,

    CONSTRAINT chk_reserva_periodo
        CHECK (data_prevista_devolucao > data_prevista_retirada),

    CONSTRAINT fk_reserva_cliente
        FOREIGN KEY (id_cliente)
        REFERENCES cliente(id_cliente)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CONSTRAINT fk_reserva_categoria
        FOREIGN KEY (id_categoria)
        REFERENCES categoria(id_categoria)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CONSTRAINT uq_reserva_cliente_categoria
        UNIQUE (id_reserva, id_cliente, id_categoria)
) ENGINE = InnoDB;

-- =====================================================
-- 5. LOCACAO
--
-- id_categoria foi incluído para permitir duas FKs
-- compostas:
-- - (id_veiculo, id_categoria) -> veiculo
-- - (id_reserva, id_cliente, id_categoria) -> reserva
--
-- Assim, o próprio MySQL impede que uma locacao use:
-- - um cliente diferente do cliente da reserva; ou
-- - um veiculo de categoria diferente da reserva.
--
-- id_reserva pode ser NULL quando a locacao não veio
-- de uma reserva. Nesse caso, a FK composta da reserva
-- não é aplicada, mas a categoria do veiculo continua
-- sendo validada pela FK composta do veiculo.
-- =====================================================

CREATE TABLE IF NOT EXISTS locacao (
    id_locacao INT AUTO_INCREMENT PRIMARY KEY,
    data_hora_retirada DATETIME NOT NULL,
    data_hora_devolucao DATETIME NULL,
    quilometragem_retirada INT NOT NULL,
    quilometragem_devolucao INT NULL,
    valor_total DECIMAL(12,2) NOT NULL,
    situacao ENUM(
        'Agendada',
        'Em andamento',
        'Encerrada',
        'Cancelada'
    ) NOT NULL DEFAULT 'Agendada',
    id_cliente INT NOT NULL,
    id_veiculo INT NOT NULL,
    id_categoria INT NOT NULL,
    id_reserva INT NULL UNIQUE,

    CONSTRAINT chk_locacao_valor CHECK (valor_total >= 0),
    CONSTRAINT chk_locacao_km_retirada
        CHECK (quilometragem_retirada >= 0),
    CONSTRAINT chk_locacao_km_devolucao
        CHECK (
            quilometragem_devolucao IS NULL
            OR quilometragem_devolucao >= quilometragem_retirada
        ),
    CONSTRAINT chk_locacao_datas
        CHECK (
            data_hora_devolucao IS NULL
            OR data_hora_devolucao > data_hora_retirada
        ),

    CONSTRAINT fk_locacao_cliente
        FOREIGN KEY (id_cliente)
        REFERENCES cliente(id_cliente)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CONSTRAINT fk_locacao_veiculo_categoria
        FOREIGN KEY (id_veiculo, id_categoria)
        REFERENCES veiculo(id_veiculo, id_categoria)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CONSTRAINT fk_locacao_reserva_cliente_categoria
        FOREIGN KEY (id_reserva, id_cliente, id_categoria)
        REFERENCES reserva(id_reserva, id_cliente, id_categoria)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    INDEX idx_locacao_veiculo_periodo (
        id_veiculo,
        data_hora_retirada,
        data_hora_devolucao
    )
) ENGINE = InnoDB;

-- =====================================================
-- 6. SERVICO_ADICIONAL
-- =====================================================

CREATE TABLE IF NOT EXISTS servico_adicional (
    id_servico INT AUTO_INCREMENT PRIMARY KEY,
    nome VARCHAR(80) NOT NULL UNIQUE,
    descricao VARCHAR(255),
    valor_base DECIMAL(10,2) NOT NULL,
    CONSTRAINT chk_servico_valor CHECK (valor_base >= 0)
) ENGINE = InnoDB;

-- =====================================================
-- 7. CONTRATACAO_SERVICO
-- =====================================================

CREATE TABLE IF NOT EXISTS contratacao_servico (
    id_locacao INT NOT NULL,
    id_servico INT NOT NULL,
    quantidade INT NOT NULL DEFAULT 1,
    valor_cobrado DECIMAL(10,2) NOT NULL,

    PRIMARY KEY (id_locacao, id_servico),

    CONSTRAINT chk_servico_quantidade CHECK (quantidade > 0),
    CONSTRAINT chk_servico_cobrado CHECK (valor_cobrado >= 0),

    CONSTRAINT fk_contratacao_locacao
        FOREIGN KEY (id_locacao)
        REFERENCES locacao(id_locacao)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CONSTRAINT fk_contratacao_servico
        FOREIGN KEY (id_servico)
        REFERENCES servico_adicional(id_servico)
        ON UPDATE CASCADE
        ON DELETE RESTRICT
) ENGINE = InnoDB;

-- =====================================================
-- CONSULTA DE CONFERENCIA DAS RELACOES
-- Deve retornar os dados de reserva, cliente e veiculo
-- associados a cada locacao.
-- =====================================================

SELECT
    l.id_locacao,
    l.id_reserva,
    l.id_cliente AS cliente_da_locacao,
    r.id_cliente AS cliente_da_reserva,
    l.id_veiculo,
    l.id_categoria AS categoria_da_locacao,
    r.id_categoria AS categoria_da_reserva
FROM locacao l
LEFT JOIN reserva r
    ON r.id_reserva = l.id_reserva;


