#include "ranking.h"
#include <stdio.h>
#include <string.h>

#define MAX 3
#define ARQUIVO "ranking.txt"

// Struct para guardar uma entrada do ranking
typedef struct {
    char nome[20];
    int  pts;
    int  niv;
} Entrada;

// Salva pontuacao no ranking ordenado sem ponteiro
// Le o arquivo, insere o novo resultado, ordena e regrava
void salvarRanking(char nome[], int pts, int niv) {
    Entrada entradas[MAX + 1];
    int total = 0;

    // le o ranking atual do arquivo
    FILE *arq = fopen(ARQUIVO, "r");
    if (arq) {
        while (total < MAX &&
               fscanf(arq, "%19[^;];%d;%d\n",
                      entradas[total].nome,
                      &entradas[total].pts,
                      &entradas[total].niv) == 3)
            total++;
        fclose(arq);
    }

    // adiciona o novo resultado no final
    strncpy(entradas[total].nome, nome, 19);
    entradas[total].pts = pts;
    entradas[total].niv = niv;
    total++;

    // ordena do maior para o menor (bubble sort, sem ponteiro)
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (entradas[j].pts < entradas[j+1].pts) {
                Entrada tmp   = entradas[j];
                entradas[j]   = entradas[j+1];
                entradas[j+1] = tmp;
            }
        }
    }

    // guarda so o top 3
    if (total > MAX) total = MAX;

    // regrava o arquivo com o ranking atualizado
    arq = fopen(ARQUIVO, "w");
    if (arq) {
        for (int i = 0; i < total; i++)
            fprintf(arq, "%s;%d;%d\n",
                    entradas[i].nome,
                    entradas[i].pts,
                    entradas[i].niv);
        fclose(arq);
    }
}

void mostrarRanking() {
    Entrada entradas[MAX];
    int total = 0;

    FILE *arq = fopen(ARQUIVO, "r");
    if (!arq) {
        printf("\n  Nenhuma partida salva ainda.\n");
        return;
    }
    while (total < MAX &&
           fscanf(arq, "%19[^;];%d;%d\n",
                  entradas[total].nome,
                  &entradas[total].pts,
                  &entradas[total].niv) == 3)
        total++;
    fclose(arq);

    printf("\n  +=========================+\n");
    printf("  |      RANKING TOP %d      |\n", MAX);
    printf("  +=========================+\n");
    if (total == 0) {
        printf("  |   Nenhuma partida      |\n");
    } else {
        for (int i = 0; i < total; i++)
            printf("  | %d. %-10s %5d pts |\n",
                   i+1, entradas[i].nome, entradas[i].pts);
    }
    printf("  +=========================+\n");
}