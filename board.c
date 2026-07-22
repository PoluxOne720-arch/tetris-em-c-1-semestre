#include "board.h"
#include <stdio.h>

Tab initTab() {
    Tab t;
    for (int i = 0; i < A; i++)
        for (int j = 0; j < L; j++)
            t.cells[i][j] = 0;
    return t;
}

Tab fixar(Tab t, int forma[4][4], int px, int py) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (forma[i][j])
                t.cells[py + i][px + j] = 1;
    return t;
}

// Sem ponteiro: retorna uma struct com o novo tabuleiro
// e a quantidade de linhas removidas juntos
ResultadoLinhas removerLinhas(Tab t) {
    ResultadoLinhas res;
    res.removidas = 0;

    for (int i = A - 1; i >= 0; i--) {
        int cheia = 1;
        for (int j = 0; j < L; j++)
            if (!t.cells[i][j]) { cheia = 0; break; }
        if (cheia) {
            for (int k = i; k > 0; k--)
                for (int j = 0; j < L; j++)
                    t.cells[k][j] = t.cells[k-1][j];
            for (int j = 0; j < L; j++)
                t.cells[0][j] = 0;
            res.removidas++;
            i++;
        }
    }
    res.tab = t;
    return res;
}

void mostrarTab(Tab t, int forma[4][4], int px, int py,
                int prox[4][4], int pts, int niv, int linhas) {
    printf("  PONTOS: %d  NIVEL: %d  LINHAS: %d\n", pts, niv, linhas);
    printf("  +----------+\n");
    for (int i = 0; i < A; i++) {
        printf("  |");
        for (int j = 0; j < L; j++) {
            int ok = t.cells[i][j];
            for (int a = 0; a < 4 && !ok; a++)
                for (int b = 0; b < 4 && !ok; b++)
                    if (forma[a][b] && i == py+a && j == px+b)
                        ok = 1;
            printf("%c", ok ? '#' : ' ');
        }
        printf("|\n");
    }
    printf("  +----------+\n");
    printf("  Proxima:\n");
    for (int i = 0; i < 4; i++) {
        printf("  ");
        for (int j = 0; j < 4; j++)
            printf("%c", prox[i][j] ? '#' : '.');
        printf("\n");
    }
    printf("\n  [A][D]=Mover  [W]=Girar  [S]=Descer  [Q]=Sair\n");
}