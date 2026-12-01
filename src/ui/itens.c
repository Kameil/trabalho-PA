#include "tabuleiro.h"
#include <stdlib.h>
#include <string.h>
#include <complex.h>
#include <stdio.h>


// void descrever_item(typeitem tipo){
//     Item item;
//     item.tipo = "";
// }

Item criar_item(TypeItem tipo_item) {
    Item item;
    item.tipo = tipo_item;
    switch (tipo_item) {
        case ITEM_DADO_TURBO:
            strcpy(item.nome, "Dado Turbo");
            strcpy(item.descricao, "Soma 3 aos resultados dos dados desse turno.");
        case ITEM_ESCUDO:
            strcpy(item.nome, "Escudo");
            strcpy(item.descricao, "Anula o efeito negativo da casa deste turno.");
        case ITEM_POCAO_CURA:
            strcpy(item.nome, "Poção de Cura");
            strcpy(item.descricao, "Cura 25 de PV neste turno.");
        default:
            strcpy(item.nome, "Desconhecido");
            strcpy(item.descricao, "\0"); //descreve o itens

    }
}

int adicionar_item(Jogador *j, Item item) {
    if (j->qtd_itens >= MAX_ITENS_INVENTARIO) {
        printf("Inventario cheio! %s foi descartado.\n", item.nome);
        return 0;
    }
    j->inventario[j->qtd_itens++] = item;
    printf("%s recebeu: %s\n", j->nome, item.nome);
    return 1;
}

Item sortear_item(){
    Item item = criar_item(rand() % NUM_TIPOS_ITEM);
    return item; //sorteia o item
}

int pocao_cura(Jogador *jogador){
    jogador->pv += 25;
        return 1; //cura o jogador
}

void usar_item(Jogador *jogador, TypeItem item_tipo){

    switch(item_tipo) {
        case ITEM_ESCUDO: {
            jogador->escudo_ativo = 1;
            break;
        case ITEM_DADO_TURBO:
            jogador->bonus_dado = 1;
            break;
        case ITEM_POCAO_CURA:
            pocao_cura(jogador);
        }
        default:
            break;
    }
} //flag dos itens ativos

void pos_menu_itens(Partida *p, int j_idx){
    Jogador *j = &p->jogadores[j_idx];
    int escolha;

    if (j->qtd_itens == 0) {
         printf("\nSem itens.\n");
         return; //termina a função caso nao houver item
    }

    for (int i = 0; i < j->qtd_itens; i++) {
        printf("%d. %s - %s\n", i + 1, j->inventario[i].nome, j->inventario[i].descricao);
    }
    printf("0. Cancelar \n Escolha: "); //faz o laço para descrição dos itens no inventario

    scanf("%d", &escolha);
    if (escolha != 0) usar_item(j, j->inventario[escolha - 1].tipo);


    // remove o item usado
    for (int i = escolha - 1; i < j->qtd_itens - 1; i++) {
        j->inventario[i] = j->inventario[i + 1];
        j->qtd_itens--;
    	printf("Item usado!\n");
    }
}
