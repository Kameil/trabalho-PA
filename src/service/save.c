#include "save.h"
#include "../ui/tabuleiro.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void salvar_partida(const char *caminho, Partida *p) {
  FILE *arq = fopen(caminho, "wb");
  if (arq == NULL) {
    return;
  }
  fwrite(p, sizeof(Partida), 1, arq);
  fwrite(
      p->tabuleiro, sizeof(Casa), (size_t)p->num_casas,
      arq); // se nós formos fazer um numero de casas diferente tem q mudar aq

  fclose(arq); // fecha o arquivo
}

Partida *carregar_salvo(const char *caminho) {
  Partida *p = calloc(1, sizeof(Partida));
  if (p == NULL) {
    return NULL;
  }
  int err;
  FILE *f = fopen(caminho, "rb");
  if (f == NULL) {
    free(p);
    return NULL;
  }

  err = fread(p, sizeof(Partida), 1, f);
  if (err != 1 || p->num_casas <= 0) {
    free(p);
    fclose(f);
    return NULL;
  }

  p->tabuleiro = malloc((size_t)p->num_casas * sizeof(Casa));
  if (p->tabuleiro == NULL) {
    free(p->tabuleiro);
    free(p);
    fclose(f);
    return NULL;
  }

  err = fread(p->tabuleiro, sizeof(Casa), (size_t)p->num_casas, f);
  if (err != p->num_casas) {
    free(p->tabuleiro);
    free(p);
    fclose(f);
    return NULL;
  }

  fclose(f);
  return p;
}
