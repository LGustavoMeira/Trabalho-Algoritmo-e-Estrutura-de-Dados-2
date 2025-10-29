#ifndef ACESSOSEQUENCIAL_H
#define ACESSOSEQUENCIAL_H

#include "Structs.h"

#define ITENSPAGINA 50

int AcessoSequencial(long int quantidade, FILE *arquivo, int chave, int op, TipoRegistro *reg, Controle *controle, int sit);

#endif