#include "../service/terminal.h"
#include "tabuleiro.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARQUIVO_RANKING "./ranking.dados"
// essa função tem que ser chamada depois da partida acabar

// insertion sort
static void ordenar_ranking(RegistroRanking *lista, int qtd) {
    for (int i = 1; i < qtd; i++) {
        RegistroRanking chave = lista[i];
        int j = i - 1;

        // Empurra para a direita quem tiver pontuacao menor que a chave
        while (j >= 0 && lista[j].pontuacao_vencedor < chave.pontuacao_vencedor) {
            lista[j + 1] = lista[j];
            j--;
        }
        lista[j + 1] = chave;
    }
}


void registrar_no_ranking(const Partida *partida, int idx_vencedor) {
    RegistroRanking reg = {0};
    // definir o vencedor e o perderdor
    int v = (idx_vencedor == 1) ? 1 : 0;
    int p = 1 - v;


    // vencedor_partida e perderdor_partida
    Jogador v_p = partida->jogadores[v];
    Jogador p_p = partida->jogadores[p];
    if (idx_vencedor == -1)
        snprintf(reg.nome_vencedor, MAX_NOME, "%.39s (Empate)",
                 partida->jogadores[0].nome);
    if (idx_vencedor != -1)
        strcpy(reg.nome_vencedor, v_p.nome);
    reg.pontuacao_vencedor = v_p.pontuacao;
    strcpy(reg.nome_perdedor, p_p.nome);
    reg.pontuacao_perdedor = p_p.pontuacao;
    reg.num_rodadas = (partida->rodada_atual > partida->max_rodadas)
                          ? partida->max_rodadas
                          : partida->rodada_atual;

    // adicionar data
    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);
    strftime(reg.data_hora, sizeof(reg.data_hora), "%d/%m/%Y %H:%M", info);

    FILE *f = fopen(ARQUIVO_RANKING, "ab");

    if (f == NULL) {
        printf("\n Erro ao salvar no ranking.\n");
        return;
    }

    fwrite(&reg, sizeof(RegistroRanking), 1, f);
    fclose(f);
}

void exibir_ranking(void) {
    FILE *f = fopen(ARQUIVO_RANKING, "rb");
    if (f == NULL) {
        printf("\nNenhuma partida registrada no ranking ainda.\n");
        return;
    }

    // faz o ponteiro do arquivo chegar no final
    fseek(f, 0, SEEK_END);
    // diz qual é a posição em que o ponteiro do arquivo está, essa posição é o
    // tamanho de bytes total
    long tamanho = ftell(f);
    // volta o ponteiro para o inicio
    rewind(f);

    int qtd = (int)(tamanho / (long)sizeof(RegistroRanking));

    if (qtd <= 0) {
        printf("Ranking vazio. \n");
        fclose(f);
        return;
    }

    RegistroRanking *lista = malloc(sizeof(RegistroRanking) * qtd);
    if (lista == NULL) {
        printf("Erro de memória ao carregar o ranking.\n");
        fclose(f);
        return;
    }

    // ler os registros
    size_t n = fread(lista, sizeof(RegistroRanking), (size_t)qtd, f);
    fclose(f);

    // TODO ordernar o ranking
    ordenar_ranking(lista, qtd);

    limpar_terminal();
    printf(
        "\n=========================== RANKING ===========================\n");
    printf("%-3s %-14s %-5s | %-14s %-5s | %-3s | %s\n", "#", "Vencedor", "Pts",
           "Perdedor", "Pts", "Rod", "Data/Hora");
    printf(
        "-----------------------------------------------------------------\n");
    for (int i = 0; i < (int)n; i++) {
        printf("%-3d %-14s %-5d | %-14s %-5d | %-3d | %s\n", i + 1,
               lista[i].nome_vencedor, lista[i].pontuacao_vencedor,
               lista[i].nome_perdedor, lista[i].pontuacao_perdedor,
               lista[i].num_rodadas, lista[i].data_hora);
    }
    printf(
        "=================================================================\n");
    pausar_terminal();
    limpar_terminal();
}
