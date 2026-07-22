#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "constants.h"
#include "board.h"
#include "pieces.h"
#include "ranking.h"
#include "input.h"

// Calcula pontos conforme numero de linhas removidas de uma vez
int calcularPontos(int linhas, int niv) {
    int tabela[] = {0, 100, 300, 500, 800};
    if (linhas > 4) linhas = 4;
    return tabela[linhas] * niv;
}

// Velocidade de queda em segundos por linha
// Diminui conforme o nivel sobe
float velocidade(int niv) {
    float v = 0.5 - (niv - 1) * 0.04;
    return v < 0.08 ? 0.08 : v;
}

void jogar() {
    char nome[20];
    limpar(); // limpa a tela pela função de input que usa codigo de escape ANSI
    printf("\n  Digite seu nome: ");
    desativarModoRaw(); // vai ser explicado oque é no input.c
    scanf("%19s", nome);
    getchar();
    ativarModoRaw();

    Tab   tab   = initTab();
    Peca  atual = pecaAleatoria();
    Peca  prox  = pecaAleatoria(); // para preview no jogo

    int   pts    = 0;
    int   niv    = 1;
    int   linhas = 0;
    float timer  = 0;
    float vel    = velocidade(1);
    int   rodando = 1;

    while (rodando) {
        // --- le tecla sem bloquear ---
        char k = lerTecla();

        if (k == 'a') atual = moverEsquerda(atual, tab.cells);
        if (k == 'd') atual = moverDireita(atual,  tab.cells);
        if (k == 's') atual = moverBaixo(atual,    tab.cells);
        if (k == 'w') atual = rotacionar(atual,    tab.cells);
        if (k == 'q') { rodando = 0; break; }

        // --- queda automatica por timer ---
        timer += 0.016;
        if (timer >= vel) {
            timer = 0;
            Peca descendo = moverBaixo(atual, tab.cells); // move a peça para baixo quardando resultado numa variavel separada

            if (descendo.y != atual.y) {
                //se y mudou a peca ainda pode descer
                atual = descendo;
            } else {
                //se não mudou peca colidiu — fixa no tabuleiro Chama fixar() de board.c, que "grava" o formato da peça atual no tabuleiro.
                tab = fixar(tab, atual.f, atual.x, atual.y);

                // remove linhas e calcula pontos
                ResultadoLinhas res = removerLinhas(tab); //Verifica se alguma linha ficou completamente cheia e, se sim, remove essas linhas e desce as de cima.
                tab    = res.tab;
                linhas += res.removidas; //Atualiza o tabuleiro com o resultado e soma as linhas removidas ao contador total.
                pts    += calcularPontos(res.removidas, niv);
                niv     = (linhas / 10) + 1; //Recalcula o nível: a cada 10 linhas, sobe um nível
                if (niv > 10) niv = 10; // trava no viel maximo 10
                vel     = velocidade(niv); // o nivel de acordo com a velocidade

                // proxima peca entra
                atual = prox;
                prox  = pecaAleatoria();

                // verifica game over
                if (colidiu(atual, tab.cells)) {
                    rodando = 0;
                    break;
                }
            }
        }

        // --- desenha o frame ---
        limpar();
        mostrarTab(tab, atual.f, atual.x, atual.y,
                   prox.f, pts, niv, linhas); // A cada iteração do loop, limpa a tela e redesenha o tabuleiro atualizado, com a peça atual, a próxima peça, pontos, nível e linhas 
                   //— dando a sensação de animação.

        delay(0.016); // ~60 frames por segundo
    }

    // --- game over ---
    desativarModoRaw();
    limpar();
    printf("\n  +=========================+\n");
    printf("  |       GAME  OVER        |\n");
    printf("  +=========================+\n");
    printf("  |  Jogador: %-13s  |\n", nome);
    printf("  |  Pontos:  %-13d  |\n", pts);
    printf("  |  Nivel:   %-13d  |\n", niv);
    printf("  |  Linhas:  %-13d  |\n", linhas);
    printf("  +=========================+\n\n");

    salvarRanking(nome, pts, niv);
    printf("  Pontuacao salva no ranking!\n");
    printf("  Pressione ENTER para continuar...\n");
    getchar();
    getchar();
}

int main() {
    srand((unsigned int)time(NULL));
    int opcao;

    do {
        limpar();
        printf("\n  +=========================+\n");
        printf("  |      T E T R I S        |\n");
        printf("  |      em Linguagem C     |\n");
        printf("  +=========================+\n");
        printf("  |  1. Jogar               |\n");
        printf("  |  2. Ver Ranking         |\n");
        printf("  |  3. Sair                |\n");
        printf("  +=========================+\n");
        printf("\n  Escolha: ");
        scanf("%d", &opcao);
        getchar();

        if (opcao == 1) {
            ativarModoRaw();
            jogar();
        }

        if (opcao == 2) {
            limpar();
            mostrarRanking();
            printf("\n  Pressione ENTER para voltar...\n");
            getchar();
            getchar();
        }

    } while (opcao != 3);

    printf("\n  Ate logo!\n\n");
    return 0;
}