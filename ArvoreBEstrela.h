#ifndef ARVOREBESTRELA_H
#define ARVOREBESTRELA_H

#include <string.h>
#include <stdbool.h>
#include "Structs.h"

int ArvoreBEstrela (long int quantidade, FILE* arquivo, int chave, int op, TipoRegistro *registro, Controle *controle);
void PesquisaBEstrela(TipoRegistro* x, TipoApontadorB *Ap, TipoRegistro *registro, int *comparacoes);
void InicializaBEstrela(TipoApontadorB* Arvore);
void InsereBEstrela(TipoRegistro Reg, TipoApontadorB *Ap, int *comparacoes);
void InsBEstrela(TipoRegistro Reg, TipoApontadorB Ap, bool *Cresceu, TipoRegistro *RegRetorno, TipoApontadorB *ApRetorno, int *comparacoes);
void InsereNaPaginaIntBEstrela(TipoApontadorB Ap, TipoChave Chave, TipoApontadorB ApDir, int *comparacoes);
void InsereNaPaginaExtBEstrela(TipoApontadorB Ap, TipoRegistro Reg, int *comparacoes);


#endif