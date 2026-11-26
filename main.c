#include <stdio.h>
#include <stdlib.h>
#include "src/ui/interface.h"
// Menu Principal:
// ● O sistema deverá apresentar um menu inicial que permita ao usuário acessar
// as seguintes funcionalidades do jogo:
// ● Nova Partida
// ● Continuar Partida Salva
// ● Ver Ranking
// ● Instruções
// ● Sair
//


int main() {
    while (1) {

        int choice = exibir_menu();

        if (choice == 0) break;

        switch (choice) {
            case 1:
                printf("nova partida");
                break;
            case 2:
                printf("carregar salvo");
                break;
            case 3:
                printf("ranking");
                break;
            case 4:
                printf("regras");
                break;
            case 0:
                printf("encerrando..");
                break;
        }
    }
    rand()
}
