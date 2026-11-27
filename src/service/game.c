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

// em teoria o metodo que carrega o jogo salvo deverá extrair os dados da partida de um local e jogar aqui no main_game_loop

void iniciar_jogo_do_0() {
    // gerar um novo tabuleiro do 0
    Casa *tabuleiro = criar_tabuleiro(NUM_CASAS_PADRAO);
    // jogar no loop
    main_game_loop(tabuleiro, NUM_CASAS_PADRAO, 0, 0);


}

void main_game_loop(Casa *tabuleiro, int num_casas, int posicao_j1, int posicao_j2) {
    while (1) {
        limpar_terminal();
        exibir_tabuleiro(tabuleiro, num_casas, posicao_j1, posicao_j2);
    }
}
