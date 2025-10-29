#ifndef ARVOREB_H
#define ARVOREB_H

#include <string.h>
#include <stdbool.h>
#include "Structs.h"

int ArvoreB (long int quantidade, FILE* arquivo, int chave, int op, TipoRegistro *registro, Controle *controle);
/* recebemos a quantidade de itens que leremos do arquivo; o arquivo; a chave que precisamos; se o usuário quer acompanhar o processo 
vizualmente; o retorno por referência do registro que achamos; variável controle para tempo, transferências e comparações.
*/

void PesquisaB(TipoRegistro* x, TipoApontador Ap, TipoRegistro *registro, int *comparacoes);
/* recebemos o registro que estamos procurand; a página que está em análise, retornamos por referência o registro achado; retornamos por
referência as alterações em comparações.
*/

void Imprime(TipoApontador arvore);
// a árvore B que será impressa

void InsereNaPagina (TipoApontador Ap, TipoRegistro Reg, TipoApontador ApDir, int *comparacoes);
/* a página na qual estamos tentando inserir o item; o registro que queremos inserir; o filho da página em questão; retornamos por
referência as alterações em comparações.
*/

void Ins (TipoRegistro Reg, TipoApontador Ap, bool *Cresceu, TipoRegistro *RegRetorno, TipoApontador *ApRetorno, int *comparacoes);
/* o registro que queremos inserir; a página que será analisada; variável de controle para saber se será necessáio mudança na estrutura
da árvore; retornamos por referência o registro que será inserido em outra página; retornamos por referência o filho que será atualizado;
retornamos por referência as alterações em comparações.
*/
void Insere(TipoRegistro Reg, TipoApontador *Ap, int *comparacoes);
// o registro que queremos inserir na árvore B; a página raiz; retornamos por referência as alterações em comparações.

#endif