#include <stdio.h>
#include "save.h"
#include "../ui/tabuleiro.h"


void save(const char *caminho, Jogador *j){
    FILE *arq = fopen(caminho, "wb"){
    if(arq == NULL){
        printf("nao foi possivel salvar tente novaente");
        return; }

    fwrite(j, sizeof(jogador), 2, arq);
    fclose(arq);}
}

void load(const char *caminho, Jogador *j){
    FILE *arq = fopen(caminho, "rb"){
    if(arq == NULL){
        printf("nao foi possivel carregar, pois ainda nao existem saves");
        return; }

    fread(j, sizeof(jogador), 1, arq);


/*void iniciar_de_arquivo_salvo(void){
    printf(""\n\n\n\n\n\n\n\n---------------------- Save ------------------------\n\n\n\n\n\n\n\n\n");*/

}
