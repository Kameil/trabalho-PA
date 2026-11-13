#include <stdio.h>
//
// Menu Principal:
// ● O sistema deverá apresentar um menu inicial que permita ao usuário acessar
// as seguintes funcionalidades do jogo:
// ● Nova Partida
// ● Continuar Partida Salva
// ● Ver Ranking
// ● Instruções
// ● Sair
//
int gerar_menu() {
    int i = 0;
    printf("---------- Menu:\n");
    printf("[1] Nova partida\n");
    printf("[2]  Continuar salvo\n");
    printf("[3]  Ranking\n");
    printf("[4]  Ajuda\n");
    printf("[5]  Sair\n");
    printf(": ");
    scanf("%d", &i);
    return i;
}


int main() {
    int choice = gerar_menu();
}
