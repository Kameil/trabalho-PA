#include "../ui/tabuleiro.h"
#include "game.h"
#include "terminal.h"
#include "stdio.h"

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

    // printar as informações dos dois jogadores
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
