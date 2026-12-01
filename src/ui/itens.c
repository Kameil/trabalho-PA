#include "itens.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cria e preenche um item a partir do seu tipo
Item criar_item(TypeItem tipo_item) {
    Item item;
    item.tipo = tipo_item;

    switch (tipo_item) {
        case ITEM_DADO_TURBO:
            strcpy(item.nome, "Dado Turbo");
            strcpy(item.descricao, "Soma 3 aos resultados dos dados desse turno.");
            break;
        case ITEM_ESCUDO:
            strcpy(item.nome, "Escudo");
            strcpy(item.descricao, "Anula o efeito negativo da casa deste turno.");
            break;
        case ITEM_POCAO_CURA:
            strcpy(item.nome, "Pocao de Cura");
            strcpy(item.descricao, "Cura 25 de PV neste turno.");
            break;
        default:
            strcpy(item.nome, "Desconhecido");
            item.descricao[0] = '\0';
            break;
    }

    return item;
}

// Adiciona um item ao inventario respeitando o limite maximo
int adicionar_item(Jogador *j, Item item) {
    if (j == NULL) return 0;

    if (j->qtd_itens >= MAX_ITENS_INVENTARIO) {
        printf("Inventario cheio! %s foi descartado.\n", item.nome);
        return 0;
    }

    j->inventario[j->qtd_itens++] = item;
    printf("%s recebeu: %s\n", j->nome, item.nome);
    return 1;
}

// Sorteia um item aleatorio entre os tipos disponiveis
Item sortear_item(void) {
    return criar_item((TypeItem)(rand() % NUM_TIPOS_ITEM));
}

// Recupera PV do jogador respeitando o limite maximo
static void pocao_cura(Jogador *jogador) {
    jogador->pv += PONTOSPOCAO;
    if (jogador->pv > PV_INICIAL) {
        jogador->pv = PV_INICIAL;
    }
}

// Aplica o efeito do item escolhido no jogador
void usar_item(Jogador *jogador, TypeItem item_tipo) {
    if (jogador == NULL) return;

    switch (item_tipo) {
        case ITEM_ESCUDO:
            jogador->escudo_ativo = 1;
            break;
        case ITEM_DADO_TURBO:
            jogador->bonus_dado += DADOTURBO;
            break;
        case ITEM_POCAO_CURA:
            pocao_cura(jogador);
            break;
        default:
            break;
    }
}

// Exibe o inventario e permite ao jogador usar ou cancelar um item
void pos_menu_itens(Partida *p, int j_idx) {
    if (p == NULL) return;

    Jogador *j = &p->jogadores[j_idx];
    char buffer[32];
    int escolha = -1;

    if (j->qtd_itens == 0) {
        printf("\nSem itens.\n");
        return;
    }

    printf("\n--- INVENTARIO DE %s (%d/%d) ---\n",
           j->nome, j->qtd_itens, MAX_ITENS_INVENTARIO);
    for (int i = 0; i < j->qtd_itens; i++) {
        printf("%d. %s - %s\n", i + 1, j->inventario[i].nome, j->inventario[i].descricao);
    }
    printf("0. Cancelar\nEscolha: ");
    fflush(stdout);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL ||
        sscanf(buffer, "%d", &escolha) != 1) {
        printf("Opcao invalida.\n");
        return;
    }

    if (escolha == 0) return;

    if (escolha < 1 || escolha > j->qtd_itens) {
        printf("Item invalido.\n");
        return;
    }

    int idx = escolha - 1;
    usar_item(j, j->inventario[idx].tipo);

    // Remove o item usado deslocando os proximos para a esquerda
    for (int i = idx; i < j->qtd_itens - 1; i++) {
        j->inventario[i] = j->inventario[i + 1];
    }
    j->qtd_itens--;
    printf("Item usado!\n");
}
