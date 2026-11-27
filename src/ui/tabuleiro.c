#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "tabuleiro.h"

// selecionar o tipo da casa
static void configurar_casa(Casa *casa, TypeCasa tipo)
{
    casa->tipo = tipo;
    casa->visitas = 0;

    switch (tipo) {
        case CASA_INICIO:
            casa->simbolo = 'S';
            strcpy(casa->descricao, "Inicio da Arena");
            break;
        case CASA_BONUS:
            casa->simbolo = '+';
            strcpy(casa->descricao, "Bonus de Pontos (+10 a +30)");
            break;
        case CASA_PENALIDADE:
            casa->simbolo = '-';
            strcpy(casa->descricao, "Penalidade de Pontos (-10 a -25)");
            break;
        case CASA_CURA:
            casa->simbolo = 'H';
            strcpy(casa->descricao, "Cura (+10 a +20 PV)");
            break;
        case CASA_ARMADILHA:
            casa->simbolo = 'X';
            strcpy(casa->descricao, "Armadilha (-15 a -30 PV)");
            break;
        case CASA_TELEPORTE:
            casa->simbolo = 'T';
            strcpy(casa->descricao, "Teleporte aleatorio");
            break;
        case CASA_BLOQUEIO:
            casa->simbolo = 'B';
            strcpy(casa->descricao, "Bloqueio (perde a proxima rodada)");
            break;
    }
}

Casa *criar_tabuleiro(int num_casas)
{
    if (num_casas <= 0) {
        return NULL;
    }
    // alocar memoria para o tabuleiro
    Casa *tabuleiro = malloc((size_t)num_casas * sizeof(Casa));
    if (casas == NULL) {
        fprintf(stderr, "Erro ao alocar memoria para o tabuleiro.\n");
        return NULL;
    }
    configurar_casa(&tabuleiro[0], CASA_INICIO);


    return casas;
}
