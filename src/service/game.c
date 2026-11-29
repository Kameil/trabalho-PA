#include "game.h"
#include "terminal.h"
#include "../ui/tabuleiro.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// em teoria o metodo que carrega o jogo salvo deverá extrair os dados da
// partida de um local e jogar aqui no main_game_loop
void iniciar_de_arquivo_salvo(void);
// TODO dupla: abrir a partida a partir de um arquivo salvo

// Lê um nome não vazio do jogador tratando entrada inválida e excesso de buffer
static void ler_nome_jogador(int numero_jogador, char *destino, size_t tamanho) {
    int c;
    while (1) {
        limpar_terminal();
        printf("\n\n\n\n\n\n\n\n---------------------- CADASTRO ------------------------\n\n\n\n\n\n\n\n\n");
        printf("Digite o nome do jogador %d: ", numero_jogador);
        fflush(stdout);

        if (fgets(destino, (int)tamanho, stdin) == NULL) {
            snprintf(destino, tamanho, "Jogador%d", numero_jogador);
            return;
        }

        char *nl = strchr(destino, '\n');
        if (nl != NULL) {
            *nl = '\0';
        } else {
            while ((c = fgetc(stdin)) != '\n' && c != EOF) {}
        }

        // Verifica se há ao menos um caractere não espaço
        int valido = 0;
        for (size_t k = 0; destino[k] != '\0'; k++) {
            if (!isspace((unsigned char)destino[k])) {
                valido = 1;
                break;
            }
        }

        if (valido) return;

        printf("Nome invalido! Digite um nome nao vazio.\n");
        pausar_terminal();
    }
}

void iniciar_jogo_do_0(void) {
    Partida *partida = calloc(1, sizeof(Partida));
    if (partida == NULL) return;

    partida->num_casas = TAMANHO_PADRAO;
    partida->rodada_atual = 1;
    partida->max_rodadas = MAX_RODADAS_PADRAO;

    // Cadastra e inicializa os 2 jogadores
    for (int i = 0; i < 2; i++) {
        partida->jogadores[i].pv = PV_INICIAL;
        ler_nome_jogador(i + 1, partida->jogadores[i].nome, MAX_NOME);
    }

    // Aloca e gera o tabuleiro aleatório
    partida->tabuleiro = criar_tabuleiro(partida->num_casas);
    if (partida->tabuleiro == NULL) {
        free(partida);
        return;
    }

    main_game_loop(partida);
    destruir_tabuleiro(partida->tabuleiro);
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

    printf("\n%s rolou o dado e tirou %d!\n", j->nome, dado);

    // Se atingir ou ultrapassar a última casa, trava na última casa e encerra por vitória
    if ((dado + j->posicao) >= partida->num_casas - 1) {
        j->posicao = partida->num_casas - 1;
        printf("%s atingiu a ultima casa do tabuleiro!\n", j->nome);
        return;
    }

    j->posicao += dado;
    aplicar_efeito_casa(partida);
}

// Retorna: 1 = rolou dado (passa a vez) | 0 = continua no turno | -1 = sair para o menu
int executar_acao(Partida *partida, int acao) {
    switch (acao) {
        case 1:
            rolar_dado(partida);
            return 1;
        case 2:
            // TODO dupla: oferecer_uso_item(partida, partida->turno_jogador);
            printf("\nSistema de itens pendente.\n");
            return 0;
        case 3:
            // TODO dupla: salvar_partida(partida, ...);
            printf("\nSistema de save pendente.\n");
            return 0;
        case 0:
            // TODO dupla: salvar_partida(partida, ...);
            printf("\nVoltando ao menu principal...\n");
            return -1;
        default:
            printf("\nOpcao invalida! Digite um numero de 0 a 3.\n");
            return 0;
    }
}

void exibir_relatorio_final(const Partida *partida, int idx_vencedor, const char *motivo) {
    const char *nomes_efeitos[NUM_TIPOS_CASA] = {
        "Inicio [S]", "Bonus [+]", "Penalidade [-]", "Cura [H]",
        "Armadilha [X]", "Teleporte [T]", "Bloqueio [B]", "Item [I]"
    };

    int rodadas_jogadas = partida->rodada_atual > partida->max_rodadas
                              ? partida->max_rodadas
                              : partida->rodada_atual;

    limpar_terminal();
    printf("================== FIM DE PARTIDA ==================\n");
    if (idx_vencedor >= 0) {
        printf("Vencedor: %s (j%d)\n", partida->jogadores[idx_vencedor].nome, idx_vencedor + 1);
    } else {
        printf("Resultado: EMPATE!\n");
    }
    printf("Motivo: %s\n", motivo);
    printf("Total de rodadas jogadas: %d\n", rodadas_jogadas);

    printf("\n--- Placar Final ---\n");
    for (int i = 0; i < 2; i++) {
        printf("[j%d] %-15s | Pontos: %3d | PV: %3d/%d | Casa: %02d\n",
               i + 1, partida->jogadores[i].nome, partida->jogadores[i].pontuacao,
               partida->jogadores[i].pv, PV_INICIAL, partida->jogadores[i].posicao);
    }

    // Identifica as casas mais visitadas
    int max_visitas = 0;
    for (int i = 0; i < partida->num_casas; i++) {
        if (partida->tabuleiro[i].visitas > max_visitas) {
            max_visitas = partida->tabuleiro[i].visitas;
        }
    }
    printf("\n--- Casas Mais Visitadas (%d visita(s)) ---\n", max_visitas);
    if (max_visitas == 0) {
        printf("Nenhuma casa especial foi visitada.\n");
    } else {
        for (int i = 0; i < partida->num_casas; i++) {
            if (partida->tabuleiro[i].visitas == max_visitas) {
                printf("Casa %02d [%c] - %s\n",
                       i, partida->tabuleiro[i].simbolo, partida->tabuleiro[i].descricao);
            }
        }
    }

    // Exibe histórico dos efeitos ativados e destaca os mais ativados
    int max_efeito = 0;
    printf("\n--- Historico de Efeitos Ativados ---\n");
    for (int i = 1; i < NUM_TIPOS_CASA; i++) {
        printf("%-16s: %d vez(es)\n", nomes_efeitos[i], partida->efeitos_ativados[i]);
        if (partida->efeitos_ativados[i] > max_efeito) {
            max_efeito = partida->efeitos_ativados[i];
        }
    }
    if (max_efeito > 0) {
        printf("Efeito(s) mais ativado(s): ");
        for (int i = 1; i < NUM_TIPOS_CASA; i++) {
            if (partida->efeitos_ativados[i] == max_efeito) {
                printf("%s ", nomes_efeitos[i]);
            }
        }
        printf("(%d vez(es))\n", max_efeito);
    }
    printf("====================================================\n");

    // TODO dupla: registrar_no_ranking(partida, idx_vencedor, ...);
    pausar_terminal();
}

void main_game_loop(Partida *partida) {
    int opcao;
    char extra;
    char buffer[50];
    int idx_vencedor = -1;
    const char *motivo = "";

    while (partida->rodada_atual <= partida->max_rodadas) {
        Jogador *atual = &partida->jogadores[partida->turno_jogador];

        // Limpa terminal e exibe o estado atual do tabuleiro e dos jogadores
        limpar_terminal();
        exibir_tabuleiro(partida->tabuleiro, partida->num_casas,
                         partida->jogadores[0].posicao, partida->jogadores[1].posicao);

        printf("\n-----------------------------------------------------------------\n");
        printf("Rodada: %d/%d  |  Vez de: %s (j%d)\n",
               partida->rodada_atual, partida->max_rodadas,
               atual->nome, partida->turno_jogador + 1);
        printf("-----------------------------------------------------------------\n");

        for (size_t i = 0; i < sizeof(partida->jogadores) / sizeof(partida->jogadores[0]); i++) {
            printf("[j%zu] %-12s | PV: %3d/100 | Pontos: %3d | Casa: %02d | Itens: %d/%d%s\n",
                   i + 1, partida->jogadores[i].nome, partida->jogadores[i].pv,
                   partida->jogadores[i].pontuacao, partida->jogadores[i].posicao,
                   partida->jogadores[i].qtd_itens, MAX_ITENS_INVENTARIO,
                   partida->jogadores[i].rodadas_bloqueadas > 0 ? " [BLOQUEADO]" : "");
        }

        // Verifica se o jogador da vez está bloqueado
        if (atual->rodadas_bloqueadas > 0) {
            atual->rodadas_bloqueadas--;
            printf("\n[!] %s esta bloqueado e perdeu esta rodada!\n", atual->nome);
            pausar_terminal();
        } else {
            printf("-----------------------------------------------------------------\n");
            printf("Escolha sua acao:\n");
            printf("1. Rolar dado\n");
            printf("2. Usar item do inventario (%d disponiveis)\n", atual->qtd_itens);
            printf("3. Salvar partida\n");
            printf("0. Salvar e voltar ao menu\n");
            printf(": ");
            fflush(stdout);

            if (fgets(buffer, sizeof(buffer), stdin) == NULL) return;
            if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF) {}
                opcao = -1;
            } else if (sscanf(buffer, "%d %c", &opcao, &extra) != 1) {
                opcao = -1;
            }

            int resultado = executar_acao(partida, opcao);
            pausar_terminal();

            if (resultado == -1) return;  // sai da partida sem exibir relatório final
            if (resultado == 0) continue; // permanece no turno do mesmo jogador

            // Verifica condições imediatas de fim de jogo
            if (atual->posicao >= partida->num_casas - 1) {
                idx_vencedor = partida->turno_jogador;
                motivo = "Atingiu a ultima casa do tabuleiro";
                break;
            }
            if (atual->pv <= 0) {
                idx_vencedor = 1 - partida->turno_jogador;
                motivo = "Eliminacao do adversario (PV zerados)";
                break;
            }
        }

        // Alterna turno e avança a rodada somente após os dois jogadores jogarem
        if (partida->turno_jogador == 0) {
            partida->turno_jogador = 1;
        } else {
            partida->turno_jogador = 0;
            partida->rodada_atual++;
        }
    }

    // Fim por limite de rodadas: vence maior pontuação (desempate por maior PV)
    if (idx_vencedor == -1) {
        if (partida->jogadores[0].pontuacao > partida->jogadores[1].pontuacao) {
            idx_vencedor = 0;
            motivo = "Maior pontuacao ao fim das rodadas";
        } else if (partida->jogadores[1].pontuacao > partida->jogadores[0].pontuacao) {
            idx_vencedor = 1;
            motivo = "Maior pontuacao ao fim das rodadas";
        } else if (partida->jogadores[0].pv > partida->jogadores[1].pv) {
            idx_vencedor = 0;
            motivo = "Empate em pontos - vitoria por maior PV";
        } else if (partida->jogadores[1].pv > partida->jogadores[0].pv) {
            idx_vencedor = 1;
            motivo = "Empate em pontos - vitoria por maior PV";
        } else {
            motivo = "Empate total em pontuacao e PV";
        }
    }

    exibir_relatorio_final(partida, idx_vencedor, motivo);
}
