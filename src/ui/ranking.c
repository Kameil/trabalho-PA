#include <stdio.h>
#include <string.h>
#include <time.h>
#include "tabuleiro.h"

#define ARQUIVO_RANKING "./ranking.dados"
// essa função tem que ser chamada depois da partida acabar
//
void registrar_no_ranking(const Partida *partida, int idx_vencedor){
    RegistroRanking reg = {0};
    // definir o vencedor e o perderdor
    int v = (idx_vencedor == 1)? 1: 0;
    int p = 1 - v;

    Jogador v_p = partida->jogadores[v];
    Jogador p_p = partida->jogadores[p];
    if (idx_vencedor == -1)  snprintf(reg.nome_vencedor, MAX_NOME, "%.39s (Empate)", partida->jogadores[0].nome);
    if (idx_vencedor != -1) strcpy(reg.nome_vencedor, v_p.nome);
    reg.pontuacao_vencedor = v_p.pontuacao;
    strcpy(reg.nome_perdedor, p_p.nome);
    reg.pontuacao_perdedor = p_p.pontuacao;
    reg.num_rodadas = (partida->rodada_atual > partida->max_rodadas)? partida->max_rodadas: partida->rodada_atual;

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
void exibir_ranking();
// TODO exibir o ranking
