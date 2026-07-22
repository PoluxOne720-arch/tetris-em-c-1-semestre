#include "pieces.h"
#include <stdlib.h>
#include <string.h>

const int MOLDES[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}}, // I
    {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}}, // O
    {{0,0,0,0},{0,1,0,0},{1,1,1,0},{0,0,0,0}}, // T
    {{0,0,0,0},{0,1,1,0},{1,1,0,0},{0,0,0,0}}, // S
    {{0,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,0,0}}, // Z
    {{0,0,0,0},{1,0,0,0},{1,1,1,0},{0,0,0,0}}, // L
    {{0,0,0,0},{0,0,1,0},{1,1,1,0},{0,0,0,0}}  // J
};

Peca criarPeca(int tipo) {
    Peca p;
    p.tipo = tipo;
    p.x    = L / 2 - 2;
    p.y    = 0;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            p.f[i][j] = MOLDES[tipo][i][j];
    return p;
}

Peca pecaAleatoria() {
    return criarPeca(rand() % 7);
}

int colidiu(Peca p, int cells[A][L]) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (p.f[i][j]) {
                int x = p.x + j;
                int y = p.y + i;
                if (x < 0 || x >= L || y >= A) return 1;
                if (y >= 0 && cells[y][x])      return 1;
            }
    return 0;
}

Peca moverEsquerda(Peca p, int cells[A][L]) {
    Peca tmp = p;
    tmp.x--;
    if (!colidiu(tmp, cells)) return tmp;
    return p;
}

Peca moverDireita(Peca p, int cells[A][L]) {
    Peca tmp = p;
    tmp.x++;
    if (!colidiu(tmp, cells)) return tmp;
    return p;
}

Peca moverBaixo(Peca p, int cells[A][L]) {
    Peca tmp = p;
    tmp.y++;
    if (!colidiu(tmp, cells)) return tmp;
    return p;
}

Peca rotacionar(Peca p, int cells[A][L]) {
    Peca tmp = p;
    int  n[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            n[j][3-i] = tmp.f[i][j];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            tmp.f[i][j] = n[i][j];
    if (colidiu(tmp, cells)) return p;
    return tmp;
}