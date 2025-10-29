#include <stdio.h>
#include <time.h>
#include "ArvoreBinaria.h"

int ArvoreBinaria(long int quantidade, FILE *arquivo, int chave, int op, TipoRegistro *reg, Controle *controle){

    //arquivo externo da arvore binaria
    FILE *arquivoArvore = fopen("TipoRegistroArvoreBinaria.bin", "w+b");
    
    TipoRegistro dado;

    int cont = 0, verif = 0, comparacoes = 0, trans = 0;
    int posicao = 1;
    double tempoI = 0, tempoP = 0;

    clock_t beginI = clock(); //inicio do calculo de clock de inserção

    while(cont < quantidade){ //leitura dos N elementos presente no comando de execução
        fread(&dado, sizeof(TipoRegistro), 1, arquivo);
        trans++;

        if(op){ //impressao dos registros (argumento opcional presente no comando de execução)
            printf("Chave %d do arquivo: %d\n", cont, dado.chave);
        }

        InsereArvoreExt(arquivoArvore, &dado, &posicao, &comparacoes, &trans);
        rewind(arquivoArvore);

        cont++;
    }

    clock_t endI = clock(); //termino do calculo do clock de inserção
    
    controle->compI = comparacoes;

    tempoI += (double)(endI - beginI) / CLOCKS_PER_SEC; //calculo do tempo de inserção

    comparacoes = 0;

    controle->transf = trans;

    trans = 0;

    clock_t beginP = clock(); //inicio do calculo do clock de pesquisa

    int pos;
    if(Busca(arquivoArvore, chave, &pos, &comparacoes, &trans)){
        fseek(arquivo, pos * sizeof(TipoRegistro), SEEK_SET);
        fread(&dado, sizeof(TipoRegistro), 1, arquivo);
        *reg = dado;
        verif = 1;
    }

    clock_t endP = clock(); //termino do calculo do clock de pesquisa

    tempoP += (double)(endP - beginP) / CLOCKS_PER_SEC; //calculo do tempo de pesquisa

    //variaveis de controle
    controle->tempoI = tempoI;
    controle->tempoP = tempoP;
    controle->compP = comparacoes;
    controle->transfP = trans;
    
    fclose(arquivoArvore);

    if(verif) //elemento encontrado
        return 1;
    else //elemento nao encontrado
        return 0;
}


int InsereArvoreExtVazia(FILE *arquivoArvore, TipoRegistro *chave){ //insere na arvore sem nenhum elemento
    TNo no;
    
    if (fread(&no, sizeof(TNo), 1, arquivoArvore) == 0) { //caso a arvore esteja vazia é feita a inserção
        no.registro = *chave;
        no.pDir = -1;
        no.pEsq = -1; 
        no.posOriginal = 0;
        fwrite(&no, sizeof(TNo), 1, arquivoArvore);
        fseek(arquivoArvore, -sizeof(TNo), SEEK_CUR);
        return 1;
    }
    else{ //caso contrario, ele volta o ponteiro para antes de ler um Nó
        fseek(arquivoArvore, -sizeof(TNo), SEEK_CUR);
    }

    return 0;
}
int InsereArvoreExt(FILE *arquivoArvore, TipoRegistro *reg, int *contador, int *comparacoes, int *trans){

    TNo no;
    *trans = *trans + 1;
    if(InsereArvoreExtVazia(arquivoArvore, reg)) {//arvore vazia, insere e sai
        *trans = *trans + 1;
        return 1;    
    }
    else{ //arvore com 1 ou mais elementos
        while(fread(&no, sizeof(TNo), 1, arquivoArvore)){ //le um No do arquivo da arvore
            *trans = *trans + 1;
            *comparacoes = *comparacoes + 1;

            if(reg->chave > no.registro.chave){
                //vai pra direita
                if(no.pDir == -1){
                    //pode inserir
                    
                    //atualiza o pai para conter o apontador correto para o filho
                    no.pDir = *contador;
                    fseek(arquivoArvore, -sizeof(TNo), SEEK_CUR);
                    fwrite(&no, sizeof(TNo), 1, arquivoArvore);
                    *trans = *trans + 1;
                    //coloca o item na arvore 
                    no.registro = *reg;
                    no.pDir = -1;
                    no.pEsq = -1;
                    no.posOriginal = *contador;
                    fseek(arquivoArvore, 0, SEEK_END);//vai para o fim do arquivo onde deve ser inserido o item
                    fwrite(&no, sizeof(TNo), 1, arquivoArvore);
                    *trans = *trans + 1;
                    *contador = *contador + 1;
                    return 1;
                }
                else{
                    //caso nao possa ser inserido, vai para o filho da direita
                    fseek(arquivoArvore, no.pDir*sizeof(TNo), SEEK_SET);
                }
            }
            else if(reg->chave < no.registro.chave){
                //vai pra esquerda
                if(no.pEsq == -1){
                    //pode inserir

                    //atualiza o pai para conter o apontador correto para o filho
                    no.pEsq = *contador;
                    fseek(arquivoArvore, -sizeof(TNo), SEEK_CUR);
                    fwrite(&no, sizeof(TNo), 1, arquivoArvore);
                    *trans = *trans + 1;

                    //coloca o item na arvore
                    no.registro = *reg;
                    no.pDir = -1;
                    no.pEsq = -1;
                    no.posOriginal = *contador;
                    fseek(arquivoArvore, 0, SEEK_END); //vai para o fim do arquivo onde deve ser inserido o item
                    fwrite(&no, sizeof(TNo), 1, arquivoArvore);
                    *trans = *trans + 1;
                    *contador = *contador + 1;
                    return 1;
                }
                else{
                    //caso nao possa ser inserido vai para o filho da esquerda
                    fseek(arquivoArvore, no.pEsq*sizeof(TNo), SEEK_SET);
                }
            }
        }
    }

    return 0;
}

int Busca(FILE *arquivoArvore, int chave, int *reg, int *comparacoes, int *trans){

    TNo no;

    while(fread(&no, sizeof(TNo), 1, arquivoArvore) == 1){ //lê enquanto ainda tiver elementos
        *comparacoes = *comparacoes + 1;
        *trans = *trans + 1;
        if(chave == no.registro.chave){ //elemento encontrado
            *reg = no.posOriginal;
            return 1;
        }
        else if(chave < no.registro.chave){ //caminha para esquerda
            fseek(arquivoArvore, no.pEsq*sizeof(TNo), SEEK_SET);
        }
        else if(chave > no.registro.chave){ //caminha para direita
            fseek(arquivoArvore, no.pDir*sizeof(TNo), SEEK_SET);

        }
    }

    return 0;
}
