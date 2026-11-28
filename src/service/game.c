#include "game.h"
#include "../ui/tabuleiro.h"
#include <stdio.h>
#include <stdlib.h>

#define NUM_CASAS_PADRAO 30

// apagar o terminal para sobrar espaço para o jogo
void limpar_terminal() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

// em teoria o metodo que carrega o jogo salvo deverá extrair os dados da
// partida de um local e jogar aqui no main_game_loop

void iniciar_jogo_do_0() {
//
}

void main_game_loop(Partida *partida) {
    int c;

    while (partida->rodada_atual < partida->max_rodadas) {
        // limpar terminal
        limpar_terminal();
        // mostrar o tabuleiro atual
        exibir_tabuleiro(partida->tabuleiro, partida->num_casas, partida->jogadores[0].posicao, partida->jogadores[1].posicao);

        printf("Vez de jogador: %s", partida->jogadores[partida->turno_jogador].nome);
            // [j1] Ana    | PV: 85/100 | Pontos:  45 | Casa: 06 | Itens: 2/3
            // [j2] Bruno  | PV: 70/100 | Pontos:  30 | Casa: 03 | Itens: 1/3 [BLOQUEADO]
        for (int i = 0; i < sizeof(partida->jogadores) / sizeof(partida->jogadores[0]); i++) {
            printf("[j%d] %s    | PV: %02d/100 | Pontos: %02d | Casa %02d | Itens: %d/3 ",
                i+1, partida->jogadores[i].nome, partida->jogadores[i].pv, partida->jogadores[i].pontuacao, partida->jogadores[i].posicao, partida->jogadores[i].qtd_itens);

            // TODO fazer uma verificação se o jogador não está sobe algum efeito
            printf("\n");
        }

        while ((c = fgetc(stdin)) != EOF) {
            if (c == '\n') break;

        }
    partida->rodada_atual++;
    }
}
