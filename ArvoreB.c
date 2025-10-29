#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include "ArvoreB.h"

int ArvoreB (long int quantidade, FILE* arquivo, int chave, int op, TipoRegistro *registro, Controle *controle){
    TipoApontador Arvore = NULL; // inicializando a árvore
    TipoRegistro reg; //variável que armazenará o registro da chave que procuramos
    int comparacoes = 0; //número inicial de comparações
    int contador = 0; //contador iniciado em 0
    double tempoI = 0; // tempo de tranferência iniciado em 0

    clock_t beginI = clock(); //começo da marcação dos ciclos de clock para inserção

    while (contador < quantidade){ //enquanto o contador for menor que a quantidade de itens que queremos ler do arquivo
        fread(&reg, sizeof(TipoRegistro), 1, arquivo); //leitura do arquivo e armazenamento do registro na variável reg
        if(op){ //caso o usuário tenha escolhido acompanhar o processo de leitura visualmente
            printf("Chave %d do arquivo: %d\n", contador, reg.chave); // printando na tela a chave que está sendo lida no momento
        }
        Insere(reg, &Arvore, &comparacoes); // inserindo o registro na árvore B
        contador++;
    }
    clock_t endI = clock();// término da marcação dos ciclos de clock para inserção

    controle->transf = contador; // o número de transferências recebe o valor de contador por este armazenar quantas vezes lemos do arquivo
    tempoI += (double)(endI - beginI) / CLOCKS_PER_SEC; // calculando quantos ciclos de clock foram necessários para a inserção na árvore B
    controle->tempoI = tempoI; // armazenando o valor previamente encontrado

    reg.chave = chave; // atribuindo a chave escolhida pelo usuário para a chave do registro que devemos procurar
    double tempoP = 0; // tempo de pesquisa iniciado em 0
    controle->compI = comparacoes; //armazenando quantas comparações foram feitas na inserção
    comparacoes = 0; // resetando a variável

    clock_t beginP = clock(); // começo da marcação dos ciclos de clock para pesquisa

    PesquisaB(&reg, Arvore, registro, &comparacoes); //mandando para a função PesquisaB a chave que queremos procurar na árvore B

    clock_t endP = clock(); // término da marcação dos ciclos de clock para pesquisa
    
    controle->compP = comparacoes; // armazenando quantas comparações foram feitas na pesquisa
    tempoP += (double)(endP - beginP) / CLOCKS_PER_SEC; // calculando quantos ciclos de clock foram necessários para pesquisa na árvore B
    controle->tempoP = tempoP; // armazenand o valor previamente encontrado
    controle->transfP = 0; //armazenando o valor de transferencia de pesquisa (nessa caso é sempre zero)

    if (chave == registro->chave) //se a chave solicitada pelo usuário for a chave que encontramos, sucesso
        return 1;
    return 0; // senão, falha
}

void PesquisaB(TipoRegistro* x, TipoApontador Ap, TipoRegistro *registro, int *comparacoes){
    long i = 1; // inicializando o número mínimo de itens que pode ter numa página (1 no caso se for a raiz)
    if (Ap == NULL){
        return; // se a página não existe, nenhum processo precisa ser executado
    }

    while (i < Ap->n && x->chave > Ap->r[i-1].chave){ // se i for menor que o número de itens na página e a chave do registro que estamos procurando maior que o i-1 chave da página
        i++; // procuramos na próxima chave
        *comparacoes = *comparacoes + 1; // +1 comparação feita
    }

    *comparacoes = *comparacoes + 1; // o if sempre realizará +1 comparação
    if (x->chave == Ap->r[i-1].chave){ // se a chave que procuramos for igual à chave do item que estamos analizando na página
        *x = Ap->r[i-1]; // o registro x recebe o registro da página
        *registro = *x; // retornamos por referência esse registro
        return; // fim do processo
    }

    *comparacoes = *comparacoes + 1; // o if sempre realizará +1 comparação
    if (x->chave < Ap->r[i-1].chave){ // se a chave que procuramos for menor que a chave que estamos analizando, realizamos novamente a pesquisa em seu filho à esquerda
        PesquisaB(x, Ap->p[i-1], registro, comparacoes);
    }
    else { // senão, realizamos novamente a pesquisa em seu filho da direita
        PesquisaB(x, Ap->p[i], registro, comparacoes);
    }
    return; // fim do processo
}

void Imprime(TipoApontador arvore){
    int i = 0; // variável de controle para a quantidade de itens na página
    if (arvore == NULL) return; // se a árvore não existir
    while (i <= arvore->n) { // enquanto i for menor ou igual à quantidade de itens na página
        Imprime(arvore->p[i]); // o filho da página é passado para a função de forma recursiva

        if (i != arvore->n) // se i for diferente da quantidade de itens na página
            printf("%d ", arvore->r[i].chave); 
        i++; // incremento para ler o próximo item
    }
}

void InsereNaPagina (TipoApontador Ap, TipoRegistro Reg, TipoApontador ApDir, int *comparacoes){

    bool NaoAchouPosicao; int k = Ap->n;
    NaoAchouPosicao = (k > 0); // se o número de itens na página for maior que 0, NaoAchouPosicao recebe TRUE
    while (NaoAchouPosicao){
        *comparacoes = *comparacoes + 1; // o if sempre realizará +1 comparação
        if (Reg.chave >= Ap->r[k-1].chave){ // se a chave que estamos procurando for maior ou igual à chave do registro em questão
            NaoAchouPosicao = false; // achamamos a posição
            break; // sai do laço
        }
        Ap->r[k] = Ap->r[k-1]; // atualizando o registro anterior com sua nova posição
        Ap->p[k+1] = Ap->p[k]; // atualizando o filho com sua nova posição
        k--; 
        if (k < 1) NaoAchouPosicao = false; // se o número de itens na página for menor que 1, NaoAchouPosicao recebe FALSO
    }
    Ap->r[k] = Reg; // acrescentando na página o registro
    Ap->p[k+1] = ApDir; // adicionando seu filho à direita
    Ap->n++; // o número de itens na página é incrementado
}

void Ins (TipoRegistro Reg, TipoApontador Ap, bool *Cresceu, TipoRegistro *RegRetorno, TipoApontador *ApRetorno, int *comparacoes){
    long i = 1; int j;
    TipoApontador ApTemp;

    if (Ap == NULL){ // se a página não existir
        *Cresceu = true; // a árvore vai crescer
        *RegRetorno = Reg; // retornamos por referência o registro que deve ser inserido
        *ApRetorno = NULL; // não retornaremos por referência nenhuma página
        return; // fim do processo
    }

    while (i < Ap->n && Reg.chave > Ap->r[i-1].chave){ // enquanto i for menor que o número de itens na página e a chave que procuramos for maior que a chave do registro que estamos analizando
        i++;
        *comparacoes = *comparacoes + 1; // realizada +1 comparação
    }

    *comparacoes = *comparacoes + 1; // o if sempre realizará +1 comparação
    if (Reg.chave == Ap->r[i-1].chave){ // se a chave que procuramos for igual à chave do registro que estamos analizando
        printf("Erro: Registro ja esta presente\n");
        *Cresceu = false; // a árvore não necessita crescer pois não mudou
        return; // fim do processo
    }

    *comparacoes = *comparacoes + 1; // o if sempre realizará +1 comparação
    if (Reg.chave < Ap->r[i-1].chave) { // se a chave que procuramos for menor que a chave do registro que estamos analizando
        i--; // decremento de i para analizarmos seu filho a esquerda
    }
    
    Ins(Reg, Ap->p[i], Cresceu, RegRetorno, ApRetorno, comparacoes); // tentamos recursivamente inserir recursivamente no filho da página

    if (!*Cresceu) return; // se a árvore não cresceu, fim do processo

    if (Ap->n < MM){ // se o número de itens da página for menor que o número máximo de itens que pode ter
        InsereNaPagina(Ap, *RegRetorno, *ApRetorno, comparacoes); // inserimos recursivamente o registro na árvore B
        *Cresceu = false; // uma vez já inserido, a árvore não necessita de mais mudanças
        return; // fim do processo
    }

    ApTemp = (TipoApontador) malloc(sizeof(TipoPagina)); // alocando uma página temporária
    ApTemp->n = 0; // seu número de itens será 0
    ApTemp->p[0] = NULL; // ela não terá nenhum filho
    if (i < M + 1){ // se i for menor que 2 + 1
        InsereNaPagina(ApTemp, Ap->r[MM-1], Ap->p[MM], comparacoes); // inserimos na árvore B a nova página com o maior item da página sendo analizada
        Ap->n--; // decrementamos o número de itens da página em análise anteriormente
        InsereNaPagina(Ap, *RegRetorno, *ApRetorno, comparacoes); // inserimos a página anterior atualizada
    }
    else 
        InsereNaPagina(ApTemp, *RegRetorno, *ApRetorno, comparacoes); // inserimos na árvore B a nova página com o registro e filhos retornados

    for (j = M+2; j <= MM; j++)
        InsereNaPagina(ApTemp, Ap->r[j-1], Ap->p[j], comparacoes); // atualizando recursivamente os registros e filhos da página
    
    Ap->n = M; // número de itens na página recebe o mínimo que pode ter
    ApTemp->p[0] = Ap->p[M+1]; // a nova página tem seu filho atualizado 
    *RegRetorno = Ap->r[M];  // o menor registro retornamos recursivamente 
    *ApRetorno = ApTemp; // a nova página é retornada recursivamente
}

void Insere(TipoRegistro Reg, TipoApontador *Ap, int *comparacoes){
    bool Cresceu;
    TipoRegistro RegRetorno; 
    TipoPagina *ApRetorno, *ApTemp;
    Ins(Reg, *Ap, &Cresceu, &RegRetorno, &ApRetorno, comparacoes); // realizando o processo de inserção na árvore B com cada registro
    if (Cresceu){ // se a árvore crescer
        ApTemp = (TipoPagina*) malloc(sizeof(TipoPagina));
        ApTemp->n = 1; // número mínimo de itens na raiz
        ApTemp->r[0] = RegRetorno; // o registro retornado será o primeiro item da raiz
        ApTemp->p[1] = ApRetorno; // o filho à direita será a página retornada
        ApTemp->p[0] = *Ap; // o filho à esquerda será a página que anteriormente era a raiz
        *Ap = ApTemp; // a página raiz é atualizada com a nova raiz
    }
}