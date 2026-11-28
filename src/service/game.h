#ifndef GAME_H
#define GAME_H
#include "../ui/tabuleiro.h"

void limpar_terminal();
void iniciar_jogo_do_0();
void load_from_saved_file();

void main_game_loop(Partida *partida);

#endif
