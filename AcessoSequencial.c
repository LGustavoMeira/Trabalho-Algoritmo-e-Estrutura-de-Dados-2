#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "AcessoSequencial.h"

int AcessoSequencial(long int quantidade, FILE *arquivo, int chave, int op, TipoRegistro *reg, Controle *controle, int sit){

    int qntdPag;
    double tempoI = 0, tempoP = 0;

    clock_t beginI = clock();

    if(quantidade % ITENSPAGINA == 0)
        qntdPag = quantidade / ITENSPAGINA;
    else
        qntdPag = (quantidade / ITENSPAGINA) + 1;

    int vetPag[qntdPag], trans = 0, comparacoes = 0;
    
    for(int i = 0; i< qntdPag; i++){
        TipoRegistro *aux = (TipoRegistro*) malloc(sizeof(TipoRegistro));
        if(aux == NULL){
            printf("Memória Insuficiente!\n");
            exit(1);
        }

        fseek(arquivo, i * (ITENSPAGINA * sizeof(TipoRegistro)) ,SEEK_SET);
        fread(aux, sizeof(TipoRegistro), 1, arquivo);
         if(op){
            printf("Chave %d pesquisada no arquivo: %d\n", i, aux->chave);
        }
        trans++;

        vetPag[i] = aux->chave;
        free(aux);
    }

    clock_t endI = clock();

    tempoI += (double)(endI - beginI) / CLOCKS_PER_SEC;

    clock_t beginP = clock();

    TipoRegistro vetReg[ITENSPAGINA];
    int pag = 0, qntd_itens;
    long desloc;

    if(sit == 1){
        while(pag < qntdPag && vetPag[pag] <= chave) {
            pag++;
            comparacoes++;
        }
    }
    else if(sit == 2){
        while(pag < qntdPag && vetPag[pag] >= chave) {
            pag++;
            comparacoes++;
        }
    }

    if(pag == 0)
        return 0;

    else{
        if(pag < qntdPag)
            qntd_itens = ITENSPAGINA;
        else{
            fseek(arquivo, 0, SEEK_END);

            qntd_itens = (ftell(arquivo) / sizeof(TipoRegistro)) % ITENSPAGINA;
            if(qntd_itens == 0)
                qntd_itens = ITENSPAGINA;
        }
    }

    desloc = (pag-1) * ITENSPAGINA * sizeof(TipoRegistro);
    fseek(arquivo, desloc, SEEK_SET);
    fread(vetReg, sizeof(TipoRegistro), qntd_itens, arquivo);
    trans++;

    int verif = 0;

    for(int i = 0; i <qntd_itens; i++){
        comparacoes++;
       
        if(vetReg[i].chave == chave){
            *reg = vetReg[i];
            verif = 1;
            break;
        }
    }

    clock_t endP = clock();

    tempoP += (double)(endP - beginP) / CLOCKS_PER_SEC;

    controle->tempoI = tempoI;
    controle->tempoP = tempoP;
    controle->compP = comparacoes;
    controle->transf = trans;
    controle->transfP = 0;
    
    if(verif)
        return 1;
    else
        return 0;
}
