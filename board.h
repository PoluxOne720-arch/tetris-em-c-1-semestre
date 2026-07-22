#ifndef BOARD_H
#define BOARD_H

#include "constants.h"

typedef struct {
    int cells[A][L];
} Tab;

// Struct para retornar tabuleiro + quantidade de linhas removidas
// Usamos isso para evitar ponteiros
typedef struct {
    Tab  tab;
    int  removidas;
} ResultadoLinhas;

Tab             initTab();
Tab             fixar(Tab t, int forma[4][4], int px, int py);
ResultadoLinhas removerLinhas(Tab t);   // sem ponteiro!
void            mostrarTab(Tab t, int forma[4][4], int px, int py,
                           int prox[4][4], int pts, int niv, int linhas);

#endif