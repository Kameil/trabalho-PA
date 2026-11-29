#include "game.h"
#include "../ui/tabuleiro.h"
#include <stdio.h>
#include <stdlib.h>

#define NUM_CASAS_PADRAO 30

// apagar o terminal para sobrar espaço para o jogo
void limpar_terminal() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

// em teoria o metodo que carrega o jogo salvo deverá extrair os dados da
// partida de um local e jogar aqui no main_game_loop
//

void iniciar_de_arquivo_salvo();

void iniciar_jogo_do_0() {

    Partida *partida = calloc(1, sizeof(Partida));
    if (partida == NULL) return;
    int c;

    partida->num_casas = TAMANHO_PADRAO;
    partida->rodada_atual = 1;
    partida->max_rodadas = MAX_RODADAS_PADRAO;
    // pegar nome dos Jogadores
    for (int i = 0; i < 2; i++) {

        // inicializar o pv
        partida->jogadores[i].pv = PV_INICIAL;

        limpar_terminal();
        printf("\n\n\n\n\n\n\n\n---------------------- CADASTRO ------------------------\n\n\n\n\n\n\n\n\n");
        printf("Digite o nome do jogador %d: ", i+1);
        scanf("%49s", partida->jogadores[i].nome);
        while ((c = fgetc(stdin)) != '\n' && c != EOF);
    }

    // agora vamos pegar o tabuleiro
    partida->tabuleiro = criar_tabuleiro(NUM_CASAS_PADRAO);
    if (partida->tabuleiro == NULL) {
        free(partida);
        return;
    }

    main_game_loop(partida);
    free(partida->tabuleiro);
    free(partida);

}

void main_game_loop(Partida *partida) {
    int c;

    while (partida->rodada_atual < partida->max_rodadas) {
        // limpar terminal
        limpar_terminal();
        // mostrar o tabuleiro atual
        exibir_tabuleiro(partida->tabuleiro, partida->num_casas, partida->jogadores[0].posicao, partida->jogadores[1].posicao);
        printf("\n---------------\n");
        printf("Vez de jogador: %s", partida->jogadores[partida->turno_jogador].nome);
        printf("\n---------------\n");
            // [j1] Nome   | PV: 85/100 | Pontos:  45 | Casa: 06 | Itens: 2/3
            // [j2] Nome  | PV: 70/100 | Pontos:  30 | Casa: 03 | Itens: 1/3 [BLOQUEADO]
        for (size_t i = 0; i < sizeof(partida->jogadores) / sizeof(partida->jogadores[0]); i++) {
            printf("[j%d] %s    | PV: %02d/100 | Pontos: %02d | Casa %02d | Itens: %d/3 ",
                (int)i+1, partida->jogadores[i].nome, partida->jogadores[i].pv, partida->jogadores[i].pontuacao, partida->jogadores[i].posicao, partida->jogadores[i].qtd_itens);

            // TODO fazer uma verificação se o jogador não está sobe algum efeito
            printf("\n");
        }
        printf("-----------------------------------------------------------------\n");
        printf("Escolha sua acao:\n");
        printf("1. Rolar dado\n");
        printf("2. Usar item do inventario (%d disponiveis)\n", partida->jogadores[partida->turno_jogador].qtd_itens);
        printf("3. Salvar partida\n");
        printf("0. Salvar e voltar ao menu\n");
        printf(": ");
        while ((c = fgetc(stdin)) != EOF) {
            if (c == '\n') break;

        }
        if (partida->turno_jogador == 0) {
                partida->turno_jogador = 1; // passa para o j2 na mesma rodada
            } else {
                partida->turno_jogador = 0; // volta para o j1
                partida->rodada_atual++;    // só aumenta a rodada depois que os 2 jogaram
            }
        }
}
