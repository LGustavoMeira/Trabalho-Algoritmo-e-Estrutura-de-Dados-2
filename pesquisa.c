#include <stdio.h>
#include <stdlib.h>
#include "Structs.h"
#include "AcessoSequencial.h"
#include "ArvoreBinaria.h"
#include "ArvoreB.h"
#include "ArvoreBEstrela.h"

FILE *Arquivo(int situacao);
void ImprimeControle(Controle controle);
void ImprimeRegistro(TipoRegistro registro);
int Pesquisa(int metodo, long int quantidade, int situacao, int chave, int op, TipoRegistro *reg, Controle *controle);

int main(int argc, char* argv[]) {

    if(argc !=5 && argc != 6){ //verificação se a quantidade de parametros é correta
        printf("entrada invalida\n");

        return 1;
    }

    int metodo, situacao, chave;
    long int quantidade;

    metodo = atoi(argv[1]);
    quantidade = atoi(argv[2]);
    situacao = atoi(argv[3]);
    chave = atoi(argv[4]);

    
    if(metodo<1 || metodo>4){ //verficação se método escolhido é valido
        printf("metodo invalido\n");
        
        return 1;
    }
    if(quantidade<0 || quantidade>1000000){ //verificação se a quantidade de registros é valida
        printf("quantidade invalida\n");

        return 1;
    }
    if(situacao<1 || situacao>3){ //verificação se a situação é valida 
        printf("situacao inexistente\n");

        return 1;
    }
    
    TipoRegistro reg;
    Controle controle;

    if(argc == 6){
        //argumento opcional
        if(strcmp(argv[5], "-P") != 0){ //verificação se o argumento opcional é valido
            printf("argumento inválido\n");
           
            return 1;
        }

        if(Pesquisa(metodo, quantidade, situacao, chave, 1, &reg, &controle)){ //registro encontrado
            ImprimeRegistro(reg);
        }
        else //registao nao encontrado
            printf("\nRegistro Não Encontrado!\n");

        //impressao das variaveis de controle
        ImprimeControle(controle);

        return 0;    
    }

    if(Pesquisa(metodo, quantidade, situacao, chave, 0, &reg, &controle)){ //registro encontrado sem argumento opcional
        ImprimeRegistro(reg);
    }
    else //registro nao encontrado sem argumento opcional
        printf("\nRegistro Não Encontrado!\n");

    //impressao das variaveis de controle
    ImprimeControle(controle);

    return 0;
}

int Pesquisa(int metodo, long int quantidade, int situacao, int chave, int op, TipoRegistro *reg, Controle *controle){

    FILE *arq = Arquivo(situacao); //abre o arquivo correspondente à situação
    if(metodo == 1){
        //acesso sequencial
        
        return AcessoSequencial(quantidade, arq, chave, op, reg, controle, situacao);
    }
    else if(metodo == 2){
        //arvore binaria
        
        return ArvoreBinaria(quantidade, arq, chave, op, reg, controle);
    }
    else if(metodo == 3){
        //arvore B

        return ArvoreB(quantidade, arq, chave, op, reg, controle);
    }
    else if(metodo == 4){
        //arvore B*
        
        return ArvoreBEstrela(quantidade, arq, chave, op, reg, controle);
    }
    
    free(arq);
    return 0;
}

FILE *Arquivo(int situacao){

    FILE *arquivo;

    if(situacao == 1){ //abre arquivo ordenado ascendente
        arquivo = fopen("Odados.bin", "rb");
        if(arquivo != NULL)
            return arquivo;
        else 
            return NULL;
    }
    else if(situacao == 2){ //abre arquivo ordenado descendente
        arquivo = fopen("Idados.bin", "rb");
        if(arquivo != NULL)
            return arquivo;
        else 
            return NULL;

    }
    else if(situacao == 3){ //abre arquivo aleatorio
        arquivo = fopen("Adados.bin", "rb");
        if(arquivo != NULL)
            return arquivo;
        else 
            return NULL;

    }

    return NULL;
}

void ImprimeControle(Controle controle){
    printf("\nTempo decorrido da inserção: %lf\n", controle.tempoI);
    printf("Tempo decorrido da pesquisa: %lf\n", controle.tempoP);
    printf("Numero de comparações realizadas na inserção: %d\n", controle.compI);
    printf("Numero de comparações realizadas na pesquisa: %d\n", controle.compP);
    printf("Numero de transferencia da memoria externa para interna (inserção): %d\n", controle.transf);
    printf("Numero de transferencia da memoria externa para interna (pesquisa): %d\n", controle.transfP);

}

void ImprimeRegistro(TipoRegistro registro){
    printf("\nRegistro Encontrado!\n");
    printf("Chave do registro: %d\n", registro.chave);
    printf("Dado1 do registro: %ld\n", registro.dado1);
    printf("Dado2 do registro: %s\n", registro.txt1);
    printf("Dado3 do registro: %s\n", registro.txt2);
}