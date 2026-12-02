#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "tabuleiro.h"

// selecionar o tipo da casa
void configurar_casa(Casa *casa, TypeCasa tipo)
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
        case CASA_ITEM:
            casa->simbolo = 'I';
            strcpy(casa->descricao, "Item (jogador recebe um item)");
            break;
        case NUM_TIPOS_CASA:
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
    if (tabuleiro == NULL) {
        fprintf(stderr, "Erro ao alocar memoria para o tabuleiro.\n");
        return NULL;
    }

    // definir a casa incial e configurar o tipo para todas as N casas.
    configurar_casa(&tabuleiro[0], CASA_INICIO);
    for (int i = 1; i<num_casas; i++){
        TypeCasa tipo_sorteado = (TypeCasa)(1 + (rand() % (NUM_TIPOS_CASA - 1)));
        configurar_casa(&tabuleiro[i], tipo_sorteado);
    }


    return tabuleiro;
}

// liberar memoria alocada para o tabuleiro
void destruir_tabuleiro(Casa *tabuleiro)
{
    free(tabuleiro);
}

// exibir o tabuleiro no terminal
void exibir_tabuleiro(Casa *tabuleiro, int num_casas, int posicao_j1, int posicao_j2) {
    if (tabuleiro == NULL || num_casas <= 0) {
        return;
    }
    printf("------------------ TABULEIRO -------------------\n");
    for (int i = 0; i < num_casas; i++) {


        // layout inicial do tabuleiro
        printf("%02d:[%c]", i, tabuleiro[i].simbolo);

        if (i == posicao_j1 && i == posicao_j2) {
            printf("\033[31m(j1)\033[0m \033[34m(j2)\033[0m");
        }else if (i == posicao_j1) {
            printf("\033[31m(j1)\033[0m     ");
        } else if (i == posicao_j2) {
            printf("\033[34m(j2)\033[0m     ");
        } else {
            printf("         ");
        }

        // quebra de linha para o tabuleiro não ficar uma linha reta
        if ((i + 1) % 5 == 0 || i == num_casas - 1) printf("\n");


    }
    printf(" [+] Bonus | [-] Penalidade | [H] Cura | [X] Armadilha | [T] Teleporte | [B] Bloqueio | [I] Item\n");
}
