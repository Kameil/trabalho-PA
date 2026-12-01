#ifndef ITENSJOGO
#define ITENSJOGO

#include "tabuleiro.h"

#define DADOTURBO   3
#define PONTOSPOCAO 25

Item criar_item(TypeItem tipo_item);
Item sortear_item(void);
int adicionar_item(Jogador *j, Item item);
void usar_item(Jogador *jogador, TypeItem item_tipo);
void pos_menu_itens(Partida *p, int j_idx);

#endif
