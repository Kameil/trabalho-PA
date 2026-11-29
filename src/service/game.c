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

void aplicar_efeito_casa(Partida *partida) {
    if (partida == NULL || partida->tabuleiro == NULL) return;

    Jogador *atual = &partida->jogadores[partida->turno_jogador];
    if (atual->posicao < 0 || atual->posicao >= partida->num_casas) return;

    Casa *casa = &partida->tabuleiro[atual->posicao];

    // Registra visita e ativacaoo do efeito para o relatorio final
    casa->visitas++;
    partida->efeitos_ativados[casa->tipo]++;

    printf("\n%s parou na casa %02d [%c] - %s\n",
           atual->nome, atual->posicao, casa->simbolo, casa->descricao);

    switch (casa->tipo) {
        case CASA_BONUS: {
            int pontos = 10 + (rand() % 21); // 10 a 30
            atual->pontuacao += pontos;
            printf("[+] %s ganhou %d pontos! (Total: %d)\n",
                   atual->nome, pontos, atual->pontuacao);
            break;
        }
        case CASA_PENALIDADE: {
            int pontos = 10 + (rand() % 16); // 10 a 25
            atual->pontuacao -= pontos;
            if (atual->pontuacao < 0) atual->pontuacao = 0;
            printf("[-] %s perdeu %d pontos! (Total: %d)\n",
                   atual->nome, pontos, atual->pontuacao);
            break;
        }
        case CASA_CURA: {
            int cura = 10 + (rand() % 11); // 10 a 20
		atual->pv += cura;
            if (atual->pv > PV_INICIAL) atual->pv = PV_INICIAL;
            printf("[H] %s recuperou %d PV! (PV atual: %d/%d)\n",
                   atual->nome, cura, atual->pv, PV_INICIAL);
            break;
        }
        case CASA_ARMADILHA: {
            int dano = 15 + (rand() % 16); // 15 a 30
            atual->pv -= dano;
            if (atual->pv < 0) atual->pv = 0;
            printf("[X] %s sofreu %d de dano! (PV atual: %d/%d)\n",
                   atual->nome, dano, atual->pv, PV_INICIAL);
            break;
        }
        case CASA_TELEPORTE: {
            if (partida->num_casas > 3) {
                int nova_pos;
                do {
			nova_pos = 1 + (rand() % (partida->num_casas - 2));
                } while (nova_pos == atual->posicao);

                atual->posicao = nova_pos;
                printf("[T] %s foi teleportado para a casa %02d!\n",
                       atual->nome, atual->posicao);
            }
            break;
        }
        case CASA_BLOQUEIO:
            atual->rodadas_bloqueadas++;
            printf("[B] %s foi bloqueado e perdera a proxima rodada!\n",
                   atual->nome);
            break;

        case CASA_ITEM:
		// TODO dupla: sortear item e adicionar no inventario do jogador atual
            printf("[I] Casa de item! (integracao com itens pendente)\n");
            break;

        case CASA_INICIO:
        case NUM_TIPOS_CASA:
            break;
	}
}


void rolar_dado(Partida *partida) {
    int dado = 1 + (rand() % 6);
    Jogador *j = &partida->jogadores[partida->turno_jogador];
    int posicao_atual = j->posicao;
    // se o valor do dado mais a posicao atual passar do num de casas - 1 ele seta em num de casas - 1 e da a vitoria pro jogaador.
    if ((dado + posicao_atual) >= partida->num_casas - 1){
        j->posicao = partida->num_casas - 1;
        return;
    }
    partida->jogadores[partida->turno_jogador].posicao += dado;
    // fazer mais algo aqui como verificar a casa que caiu
    aplicar_efeito_casa(partida);
}

void executar_acao(Partida *partida, int acao){
    switch (acao) {
        case 1:
            rolar_dado(partida);
            break;
        default:
            printf("opção inválida.");
            break;
    }
}



void main_game_loop(Partida *partida) {
    int opcao;
    char buffer[50];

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
        if (fgets(buffer, sizeof(buffer), stdin)){
            sscanf(buffer, "%d", &opcao);
        }

        // executar a ação
        executar_acao(partida, opcao);

        if (partida->turno_jogador == 0) {
                partida->turno_jogador = 1; // passa para o j2 na mesma rodada
            } else {
                partida->turno_jogador = 0; // voconst char *__restrict  _Nonnull format, ...lta para o j1
                partida->rodada_atual++;    // só aumenta a rodada depois que os 2 jogaram
            }
        }
}
