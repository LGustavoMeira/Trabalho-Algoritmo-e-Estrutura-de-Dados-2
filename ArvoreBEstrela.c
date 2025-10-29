#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>
#include <time.h>
#include "ArvoreBEstrela.h"

int ArvoreBEstrela (long int quantidade, FILE* arquivo, int chave, int op, TipoRegistro *registro, Controle *controle){
    TipoApontadorB Arvore;
    TipoRegistro reg;
    
    InicializaBEstrela(&Arvore);
    
    int contador = 0;
    int comparacoes = 0;
    int trans = 0;

    double tempoI = 0, tempoP = 0;

    clock_t beginI = clock(); 

    while(contador < quantidade){
        fread(&reg, sizeof(TipoRegistro), 1, arquivo);
        trans++;
        if(op){ 
            printf("Chave %d do arquivo: %d\n", contador, reg.chave);
        }
        InsereBEstrela(reg, &Arvore, &comparacoes);

        contador++;
    }

    clock_t endI = clock(); 

    tempoI += (double)(endI - beginI) / CLOCKS_PER_SEC; 

    controle->compI = comparacoes;

    comparacoes = 0;

    clock_t beginP = clock(); 

    reg.chave = chave;

    PesquisaBEstrela(&reg, &Arvore, registro, &comparacoes);

    clock_t endP = clock(); 

    tempoP += (double)(endP - beginP) / CLOCKS_PER_SEC; 

    controle->tempoI = tempoI;
    controle->tempoP = tempoP;
    controle->compP = comparacoes;
    controle->transf = trans;
    controle->transfP = 0;
    
    if(chave == registro->chave)
        return 1;
    else
        return 0;
}


void PesquisaBEstrela(TipoRegistro* x, TipoApontadorB *Ap, TipoRegistro *registro, int *comparacoes){
    int i;
    TipoApontadorB Pag;
    Pag = *Ap;

    if((*Ap)->Pt == INTERNA){
        i=1;
        
        while(i < Pag->UU.U0.ni && x->chave > Pag->UU.U0.ri[i-1]) {
            *comparacoes += 1;
            i++;
        }

        *comparacoes += 1;
        if(x->chave <= Pag->UU.U0.ri[i-1])
            PesquisaBEstrela(x, &Pag->UU.U0.pi[i-1], registro, comparacoes);
        else
            PesquisaBEstrela(x, &Pag->UU.U0.pi[i], registro, comparacoes);
        return;
    }

    i = 1;

    while(i < Pag->UU.U1.ne && x->chave > Pag->UU.U1.re[i-1].chave){
        *comparacoes += 1;
        i++;
    }

    *comparacoes += 1;
    if(x->chave == Pag->UU.U1.re[i-1].chave){
        *registro = Pag->UU.U1.re[i-1];
    }   
}

void InicializaBEstrela(TipoApontadorB* Arvore){
    (*Arvore) = (TipoPaginaB*) malloc(sizeof(TipoPaginaB));
    (*Arvore)->Pt = EXTERNA;
    (*Arvore)->UU.U1.ne = 0;
    (*Arvore)->UU.U1.re[0].chave = INT_MIN;
}

void InsereBEstrela(TipoRegistro Reg, TipoApontadorB *Ap, int *comparacoes){
    
    bool Cresceu;
    TipoRegistro RegRetorno; 
    TipoPaginaB *ApRetorno, *ApTemp;

    InsBEstrela(Reg, *Ap, &Cresceu, &RegRetorno, &ApRetorno, comparacoes);

    if (Cresceu){
        ApTemp = (TipoPaginaB*) malloc(sizeof(TipoPaginaB));
        ApTemp->Pt = INTERNA;
        ApTemp->UU.U0.ni = 1;
        ApTemp->UU.U0.ri[0] = RegRetorno.chave;
        ApTemp->UU.U0.pi[1] = ApRetorno;
        ApTemp->UU.U0.pi[0] = *Ap;
        *Ap = ApTemp;
    }
}

void InsBEstrela(TipoRegistro Reg, TipoApontadorB Ap, bool *Cresceu, TipoRegistro *RegRetorno, TipoApontadorB *ApRetorno, int *comparacoes){
    long i = 1; int j;
    TipoApontadorB ApTemp;

    if(Ap->Pt == EXTERNA){
        if(Ap->UU.U1.ne == MM2){
            //nao tem espaço na pagina externa

            ApTemp = (TipoApontadorB) malloc(sizeof(TipoPaginaB));
            ApTemp->Pt = EXTERNA;
            ApTemp->UU.U1.ne = 0;
            
            if(i < M + 1){
                InsereNaPaginaExtBEstrela(ApTemp, Ap->UU.U1.re[MM2-1], comparacoes);
                Ap->UU.U1.ne--;
                InsereNaPaginaExtBEstrela(Ap, Reg, comparacoes);
            }
            else{
                InsereNaPaginaExtBEstrela(ApTemp, Reg, comparacoes);
            }

            for(j = M+2; j <= MM2; j++){
                InsereNaPaginaExtBEstrela(ApTemp, Ap->UU.U1.re[j-1], comparacoes);
            }

            Ap->UU.U1.ne = M+1;
            *RegRetorno = Ap->UU.U1.re[M];
            *ApRetorno = ApTemp;
            *Cresceu = true;
            return ;
        }
        else{
            //tem espaço na pagina externa
            InsereNaPaginaExtBEstrela(Ap, Reg, comparacoes);
            *Cresceu = false;
            return ;
        }
    }
    else{

        while(i < Ap->UU.U0.ni && Reg.chave > Ap->UU.U0.ri[i-1]) {
            *comparacoes += 1;
            i++;
        }

        *comparacoes += 1;
        if(Reg.chave == Ap->UU.U0.ri[i-1]){
            printf("Erro: Registro ja esta presente");
            *Cresceu = false;
            return;
        }

        *comparacoes += 1;
        if(Reg.chave < Ap->UU.U0.ri[i-1])
            i--;
        
        InsBEstrela(Reg, Ap->UU.U0.pi[i], Cresceu, RegRetorno, ApRetorno, comparacoes);

        if(!*Cresceu) return ;

        if(Ap->UU.U0.ni < MM){
            InsereNaPaginaIntBEstrela(Ap, RegRetorno->chave, *ApRetorno, comparacoes);
            *Cresceu = false;
            return ;
        }

        ApTemp = (TipoApontadorB) malloc(sizeof(TipoPaginaB));
        ApTemp->Pt = INTERNA;
        ApTemp->UU.U0.ni = 0;
        ApTemp->UU.U0.pi[0] = NULL;

        if(i < M + 1){
            InsereNaPaginaIntBEstrela(ApTemp, Ap->UU.U0.ri[MM-1], Ap->UU.U0.pi[MM], comparacoes);
            Ap->UU.U0.ni--;
            InsereNaPaginaIntBEstrela(Ap, RegRetorno->chave, *ApRetorno, comparacoes);
        }
        else{
            InsereNaPaginaIntBEstrela(ApTemp, RegRetorno->chave, *ApRetorno, comparacoes);
        }

        for(j = M+2; j <= MM; j++)
            InsereNaPaginaIntBEstrela(ApTemp, Ap->UU.U0.ri[j-1], Ap->UU.U0.pi[j], comparacoes);

        Ap->UU.U0.ni = M;
        ApTemp->UU.U0.pi[0] = Ap->UU.U0.pi[M+1];
        RegRetorno->chave = Ap->UU.U0.ri[M];
        *ApRetorno = ApTemp;

    }
}

void InsereNaPaginaIntBEstrela(TipoApontadorB Ap, TipoChave Chave, TipoApontadorB ApDir, int *comparacoes){
    bool NaoAchouPosicao; int k = Ap->UU.U0.ni;

    NaoAchouPosicao = (k > 0);

    while (NaoAchouPosicao){

        *comparacoes += 1;
        if(Chave >= Ap->UU.U0.ri[k-1]){
            NaoAchouPosicao = false;
            break;
        }

        Ap->UU.U0.ri[k] = Ap->UU.U0.ri[k-1];
        Ap->UU.U0.pi[k+1] = Ap->UU.U0.pi[k];
        k--;

        if(k < 1) 
            NaoAchouPosicao = false;

    }

    Ap->UU.U0.ri[k] = Chave;
    Ap->UU.U0.pi[k+1] = ApDir;
    Ap->UU.U0.ni++;
}

void InsereNaPaginaExtBEstrela(TipoApontadorB Ap, TipoRegistro Reg, int *comparacoes){
    bool NaoAchouPosicao; int k = Ap->UU.U1.ne;

    NaoAchouPosicao = (k > 0);

    while(NaoAchouPosicao){

        *comparacoes += 1;
        if(Reg.chave >= Ap->UU.U1.re[k-1].chave){
            NaoAchouPosicao = false;
            break;
        }

        Ap->UU.U1.re[k] = Ap->UU.U1.re[k-1];
        k--;

        if(k < 1) 
            NaoAchouPosicao = false;

    }
    Ap->UU.U1.re[k] = Reg;
    Ap->UU.U1.ne++;
}
