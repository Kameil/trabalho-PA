#ifndef SAVE_H
#define SAVE_H
#include <stdio.h>
#include "../ui/tabuleiro.h"

void salvar_partida(void);
void load(void);
Partida carregar_salvo(char *caminho);

#endif
