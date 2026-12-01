#ifndef SAVE
#define SAVE
#include <stdio.h>
#include "../ui/tabuleiro.h"
/*ypedef struct {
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
} Partida; */

void save(void)
void iniciar_de_arquivo_salvo(void);
void load(void)
#endif
