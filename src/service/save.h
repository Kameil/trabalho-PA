#ifndef SAVE_H
#define SAVE_H
#include <stdio.h>
#include "../ui/tabuleiro.h"

void salvar_partida(const char *caminho, Partida *p);
void load(void);
Partida *carregar_salvo(const char *caminho);

#endif
