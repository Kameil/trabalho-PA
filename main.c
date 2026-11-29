#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "src/ui/interface.h"
#include "src/ui/tabuleiro.h"
#include "src/service/game.h"
// Menu Principal:
// ● O sistema deverá apresentar um menu inicial que permita ao usuário acessar
// as seguintes funcionalidades do jogo:
// ● Nova Partida
// ● Continuar Partida Salva
// ● Ver Ranking
// ● Instruções
// ● Sair
//


int main(void) {
    srand((unsigned int)time(NULL));

    while (1) {
        int choice = exibir_menu();

        if (choice == 0) {
            printf("Encerrando...\n");
            break;
        }

        switch (choice) {
            case 1:
                iniciar_jogo_do_0();
                break;
            case 2:
                // TODO dupla: chamar iniciar_de_arquivo_salvo()
                printf("Carregar partida salva (pendente).\n");
                break;
            case 3:
                // TODO dupla: chamar exibir_ranking()
                printf("Ranking (pendente).\n");
                break;
            case 4:
                exibir_instrucoes();
                break;
        }
    }

    return 0;
}
