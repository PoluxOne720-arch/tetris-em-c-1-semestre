#include "input.h"
#include <stdio.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

static struct termios modo_original;

void ativarModoRaw() {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &modo_original);
    raw = modo_original;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN]  = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void desativarModoRaw() {
    tcsetattr(STDIN_FILENO, TCSANOW, &modo_original);
}

// Le tecla sem bloquear o jogo
// Suporta WASD e tambem setas do teclado
char lerTecla() {
    char c = 0;
    read(STDIN_FILENO, &c, 1);

    // setas do teclado enviam 3 bytes: 27 '[' e a letra
    if (c == 27) {
        char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) == 1 && seq[0] == '[') {
            read(STDIN_FILENO, &seq[1], 1);
            if (seq[1] == 'A') return 'w'; // seta cima
            if (seq[1] == 'B') return 's'; // seta baixo
            if (seq[1] == 'C') return 'd'; // seta direita
            if (seq[1] == 'D') return 'a'; // seta esquerda
        }
        return 0;
    }
    // converte maiuscula para minuscula
    if (c >= 'A' && c <= 'Z') c = c + 32;
    return c;
}

void limpar() {
    printf("\033[2J\033[1;1H");
}

void delay(float seg) {
    clock_t ini = clock();
    while (((float)(clock() - ini) / CLOCKS_PER_SEC) < seg);
}