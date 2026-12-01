#ifndef TABULEIRO_H
#define TABULEIRO_H

#define TAMANHO_PADRAO       30
#define MAX_RODADAS_PADRAO   20
#define MAX_ITENS_INVENTARIO 3
#define PV_INICIAL           100
#define MAX_NOME             50

typedef enum {
    CASA_INICIO = 0,
    CASA_BONUS,
    CASA_PENALIDADE,
    CASA_CURA,
    CASA_ARMADILHA,
    CASA_TELEPORTE,
    CASA_BLOQUEIO,
    CASA_ITEM,
    NUM_TIPOS_CASA
} TypeCasa;

typedef enum {
    ITEM_POCAO_CURA = 0,
    ITEM_DADO_TURBO,
    ITEM_ESCUDO,
    NUM_TIPOS_ITEM
} TypeItem;

typedef struct {
    TypeCasa tipo;
    char simbolo;
    char descricao[64];
    int visitas;
} Casa;

typedef struct {
    char nome[40];
    char descricao[100];
    TypeItem tipo;
} Item;

typedef struct {
    char nome[MAX_NOME];
    int pv;
    int pontuacao;
    int posicao;
    Item inventario[MAX_ITENS_INVENTARIO];
    int qtd_itens;
    int rodadas_bloqueadas;
    int bonus_dado;
    int escudo_ativo;
} Jogador;

typedef struct {
    Jogador jogadores[2];
    Casa *tabuleiro;
    int num_casas;
    int rodada_atual;
    int max_rodadas;
    int turno_jogador;
    int efeitos_ativados[NUM_TIPOS_CASA];
} Partida;

typedef struct {
    char nome_vencedor[MAX_NOME];
    int pontuacao_vencedor;
    char nome_perdedor[MAX_NOME];
    int pontuacao_perdedor;
    int num_rodadas;
    char data_hora[20];
} RegistroRanking;

void configurar_casa(Casa *casa, TypeCasa tipo);
Casa *criar_tabuleiro(int num_casas);
void destruir_tabuleiro(Casa *tabuleiro);
void exibir_tabuleiro(Casa *tabuleiro, int num_casas, int posicao_j1, int posicao_j2);

#endif
