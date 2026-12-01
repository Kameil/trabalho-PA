#include <stddef.h>
#include <stdio.h>
#include "save.h"
#include "../ui/tabuleiro.h"


void save_partida(const char *caminho, Partida *p){
    FILE *arq = fopen(caminho, "wb");
    if(arq == NULL){
        printf("nao foi possivel salvar tente novaente");
        return;
    }
    fwrite(p, sizeof(Partida), 1, arq);
    // se nós formos fazer um numero de casas diferente tem q mudar aq
    fwrite(p->tabuleiro, sizeof(Casa), (size_t)p->num_casas, arq);

    // fechar o arquivo
    fclose(arq);

}

Partida carregar_salvo(char *caminho) {
    FILE *f = f;
}
