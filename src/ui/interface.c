#include "interface.h"
#include "../service/terminal.h"
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int exibir_menu(void) {
    char entrada[64];

    while (1) {
        printf("\n=== ARENA DOS ALGORITMOS ===\n");
        printf("1. Nova partida\n");
        printf("2. Continuar partida salva\n");
        printf("3. Ver ranking\n");
        printf("4. Instrucoes\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        fflush(stdout);

        if (fgets(entrada, sizeof entrada, stdin) == NULL)
            return 0;

        // Descarta uma linha que ultrapassou o buffer.
        if (strchr(entrada, '\n') == NULL && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            printf("Entrada muito longa.\n");
            continue;
        }

        char *fim;
        errno = 0;
        long opcao = strtol(entrada, &fim, 10);

        if (fim == entrada || errno == ERANGE) {
            printf("Digite um numero de 0 a 4.\n");
            continue;
        }

        while (isspace((unsigned char)*fim))
            fim++;

        if (*fim != '\0' || opcao < 0 || opcao > 4) {
            printf("Opcao invalida.\n");
            continue;
        }

        return (int)opcao;
    }
}

void exibir_instrucoes(void) {
    limpar_terminal();
    printf("\n================ INSTRUCOES ================\n");
    printf("Objetivo: acumular mais pontos ao fim de 20 rodadas,\n");
    printf(
        "atingir a ultima casa do tabuleiro ou zerar os PV do adversario.\n\n");
    printf("Sequencia do Turno:\n");
    printf("  1. Se o jogador estiver bloqueado, perde a vez.\n");
    printf("  2. Opcionalmente usa um item do inventario (maximo 3 itens).\n");
    printf("  3. Rola o dado (1 a 6), avanca e ativa o efeito da casa.\n\n");
    printf("Tipos de Casas:\n");
    printf("  [S] Inicio      : ponto de partida (casa 00)\n");
    printf("  [+] Bonus       : ganha entre 10 e 30 pontos\n");
    printf("  [-] Penalidade  : perde entre 10 e 25 pontos\n");
    printf("  [H] Cura        : recupera entre 10 e 20 PV (maximo 100)\n");
    printf("  [X] Armadilha   : perde entre 15 e 30 PV\n");
    printf("  [T] Teleporte   : move para outra casa aleatoria (sem efeito em "
           "cadeia)\n");
    printf("  [B] Bloqueio    : perde a proxima rodada\n");
    printf("  [I] Item (extra): recebe um item aleatorio se houver espaco\n\n");
    printf("Itens Disponiveis:\n");
    printf("  - Pocao de Cura : recupera +25 PV\n");
    printf("  - Dado Turbo    : soma +3 ao resultado do dado no turno\n");
    printf(
        "  - Escudo        : anula efeito negativo [-], [X] ou [B] no turno\n");
    printf("============================================\n");
    pausar_terminal();
    limpar_terminal();
}
