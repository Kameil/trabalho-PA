#ifndef ITENSJOGO
#define ITENSJOGO
#define DADOTURBO = 3
#define PONTOSPOCAO = 25
#include <stdio.h>

typedef enum{
    ITEM_DADO_TURBO = 0,
    ITEM_POCAO,
    ITEM_ESCUDO
}typeitem; //definindo os itens

void descrever_item(typeitem tipo){
    switch (tipo) {
        case ITEM_DADO_TURBO
            printf("soma 3 pontos no valor do seu dado");
            break;
        case ITEM_POCAO
            printf("ganha 25 pontos de vida");
            break;
        case ITEM_ESCUDO
            printf("anula os efeitos [-], [X] ou [B] no turno atual");
        default:
            printf("nenhum item.\n");
            break;
    }
} //descrevendo os itens

int bonus_dado(int *valor_dado){
    int soma;
    if(valor_dado == NULL){return 0;};
    if(valor_dado != NULL){
        soma = *valor_dado+DADOTURBO;
        soma =
        return soma;
    }
}
int escudo_valor(int *valor_escudo){
    int
}
#endif
