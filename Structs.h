#ifndef STRUCTS_H
#define STRUCTS_H

#define M 2
#define MM M*2
#define MM2 MM

typedef int TipoChave;

typedef struct TipoRegistro {
    TipoChave chave;
    long int dado1;
    char txt1[1001], txt2[5001];
} TipoRegistro;
    
typedef struct No {
    TipoRegistro registro;
    int pEsq, pDir, posOriginal;
}TNo;

typedef struct TipoPagina* TipoApontador;

typedef struct TipoPagina {
    short n;
    TipoRegistro r[MM];
    TipoApontador p[MM + 1];
} TipoPagina;

typedef struct Controle {
    double tempoI, tempoP;
    int compI, compP, transf, transfP;
} Controle;

typedef enum {
    INTERNA = 0,
    EXTERNA
} TipoIntExt;

typedef struct TipoPaginaB* TipoApontadorB;

typedef struct TipoPaginaB{
    TipoIntExt Pt;

    union{

        struct {
            int ni;
            TipoChave ri[MM];
            TipoApontadorB pi[MM+1];
        } U0;

        struct {
            int ne;
            TipoRegistro re[MM2];
        } U1;
    } UU;
} TipoPaginaB;

#endif