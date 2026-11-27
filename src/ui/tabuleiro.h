#ifndef TABULEIRO_H
#define TABULEIRO_H

#define TAMANHO_PADRAO 30

typedef enum{
    CASA_INICIO,
    CASA_BONUS,
    CASA_PENALIDADE,
    CASA_CURA,
    CASA_ARMADILHA,
    CASA_TELEPORTE,
    CASA_BLOQUEIO,
} TypeCasa;

typedef struct {
    TypeCasa  tipo;
    char simbolo;
    char descricao[64];
    int visitas; // salvar nos dados para verificar depois
} Casa;

Casa *criar_tabuleiro(int num_casas);
void exibir_tabuleiro(Casa *tabuleiro, int num_casas, int posicao_j1, int posicao_j2);

#endif
