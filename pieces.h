#ifndef PIECES_H
#define PIECES_H

#include "constants.h"

typedef struct {
    int f[4][4];
    int x, y;
    int tipo;
} Peca;

Peca criarPeca(int tipo);
Peca pecaAleatoria();
Peca moverEsquerda(Peca p, int cells[A][L]);
Peca moverDireita(Peca p, int cells[A][L]);
Peca moverBaixo(Peca p, int cells[A][L]);
Peca rotacionar(Peca p, int cells[A][L]);
int  colidiu(Peca p, int cells[A][L]);

#endif