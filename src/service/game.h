#ifndef GAME_H
#define GAME_H
#include "../ui/tabuleiro.h"

void limpar_terminal();
void iniciar_jogo_do_0();
void iniciar_de_arquivo_salvo();
void executar_acao(Partida *partida, int acao);

void main_game_loop(Partida *partida);
#endif
