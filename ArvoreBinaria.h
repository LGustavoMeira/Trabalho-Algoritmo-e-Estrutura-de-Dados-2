#ifndef ARVOREBINARIA_H
#define ARVOREBINARIA_H

#include "Structs.h"

int ArvoreBinaria(long int quantidade, FILE *arquivo, int chave, int op, TipoRegistro *reg, Controle *controle);
int InsereArvoreExt(FILE *arquivoArvore, TipoRegistro *chave, int *contador, int *comparacoes, int *trans);
int InsereArvoreExtVazia(FILE *arquivoArvore, TipoRegistro *chave);
int Busca(FILE *arquivoArvore, int chave, int *reg, int *comparacoes, int *trans);

#endif