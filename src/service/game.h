#ifndef GAME_H
#define GAME_H
#include "../ui/tabuleiro.h"

void iniciar_jogo_do_0(void);
void iniciar_de_arquivo_salvo(void);
void rolar_dado(Partida *partida);
int executar_acao(Partida *partida, int acao);
void aplicar_efeito_casa(Partida *partida);
void exibir_relatorio_final(const Partida *partida, int idx_vencedor, const char *motivo);
void main_game_loop(Partida *partida);
char *partida_ganha(Partida *partida, int *idx_vencedor);


#endif
