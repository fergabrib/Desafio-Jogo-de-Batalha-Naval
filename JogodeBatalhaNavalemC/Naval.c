#include <stdio.h>
#include <ctype.h>   // toupper
#include <stdlib.h>  // abs
#define TAM 10
#define HAB 5 // tamanho das matrizes de habilidade (ímpar para ter centro claro)

/* protótipos */
void mostrarTabuleiro(int tabuleiro[TAM][TAM]);
void gerarCone(int matriz[HAB][HAB]);
void gerarCruz(int matriz[HAB][HAB]);
void gerarOctaedro(int matriz[HAB][HAB]);
void aplicarHabilidade(int tabuleiro[TAM][TAM], int hab[HAB][HAB], int origemX, int origemY);
void lerCoordenada(const char *mensagem, int *linha, int *coluna);
void colocarNavio(int tabuleiro[TAM][TAM], int tamanho, char orientacao);

int main() {
    int tabuleiro[TAM][TAM] = {0};
    int cone[HAB][HAB], cruz[HAB][HAB], octaedro[HAB][HAB];
    int x, y;

    printf("=== BATALHA NAVAL COM HABILIDADES ===\n\n");

    // ==== Colocando navios ====
    colocarNavio(tabuleiro, 4, 'H'); // Horizontal
    colocarNavio(tabuleiro, 4, 'V'); // Vertical

    // ==== Criando matrizes de habilidades ====
    gerarCone(cone);
    gerarCruz(cruz);
    gerarOctaedro(octaedro);

    // ==== Aplicando habilidades (origem validada) ====
    lerCoordenada("\nDigite origem do Cone (coluna letra, linha numero): ", &x, &y);
    aplicarHabilidade(tabuleiro, cone, x, y);

    lerCoordenada("\nDigite origem da Cruz (coluna letra, linha numero): ", &x, &y);
    aplicarHabilidade(tabuleiro, cruz, x, y);

    lerCoordenada("\nDigite origem do Octaedro (coluna letra, linha numero): ", &x, &y);
    aplicarHabilidade(tabuleiro, octaedro, x, y);

    // ==== Mostrar tabuleiro final ====
    printf("\n=== TABULEIRO FINAL ===\n\n");
    mostrarTabuleiro(tabuleiro);

    printf("\nLegenda: 0 = água   3 = navio   5 = área de habilidade\n");

    return 0;
}

/* ===== Funções auxiliares ===== */

/* Exibe o tabuleiro no console */
void mostrarTabuleiro(int tabuleiro[TAM][TAM]) {
    int x, y;

    // Letras no topo
    printf("    ");
    for (y = 0; y < TAM; y++) printf(" %c ", 'A' + y);
    printf("\n");

    // Conteúdo do tabuleiro
    for (x = 0; x < TAM; x++) {
        printf("%2d |", x);
        for (y = 0; y < TAM; y++) {
            printf(" %d ", tabuleiro[x][y]);
        }
        printf("|\n");
    }

    // Letras na base
    printf("    ");
    for (y = 0; y < TAM; y++) printf(" %c ", 'A' + y);
    printf("\n");
}

/* Gera a matriz em forma de cone (aponta para baixo) */
void gerarCone(int matriz[HAB][HAB]) {
    int i, j;
    int centro = HAB / 2;
    for (i = 0; i < HAB; i++) {
        for (j = 0; j < HAB; j++) {
            // A cada linha i, a largura do cone aumenta
            if (j >= (centro - i) && j <= (centro + i)) matriz[i][j] = 1;
            else matriz[i][j] = 0;
        }
    }
}

/* Gera a matriz em forma de cruz */
void gerarCruz(int matriz[HAB][HAB]) {
    int i, j;
    int centro = HAB / 2;
    for (i = 0; i < HAB; i++) {
        for (j = 0; j < HAB; j++) {
            // Linha e coluna centrais = 1
            if (i == centro || j == centro) matriz[i][j] = 1;
            else matriz[i][j] = 0;
        }
    }
}

/* Gera a matriz em forma de octaedro (losango) */
void gerarOctaedro(int matriz[HAB][HAB]) {
    int i, j, centro = HAB / 2;
    for (i = 0; i < HAB; i++) {
        for (j = 0; j < HAB; j++) {
            // Distância de Manhattan ao centro <= centro
            if (abs(i - centro) + abs(j - centro) <= centro) matriz[i][j] = 1;
            else matriz[i][j] = 0;
        }
    }
}

/* Aplica a habilidade no tabuleiro, sem sobrescrever navios */
void aplicarHabilidade(int tabuleiro[TAM][TAM], int hab[HAB][HAB], int origemX, int origemY) {
    int i, j;
    int centro = HAB / 2;
    for (i = 0; i < HAB; i++) {
        for (j = 0; j < HAB; j++) {
            if (hab[i][j] == 1) {
                int tx = origemX + (i - centro);
                int ty = origemY + (j - centro);
                if (tx >= 0 && tx < TAM && ty >= 0 && ty < TAM) {
                    if (tabuleiro[tx][ty] == 0) tabuleiro[tx][ty] = 5;
                }
            }
        }
    }
}

/* Lê coordenada no formato: <LetraColuna> <LinhaNumero> */
void lerCoordenada(const char *mensagem, int *linha, int *coluna) {
    char letra;
    int l;
    while (1) {
        printf("%s", mensagem);
        if (scanf(" %c %d", &letra, &l) != 2) {
            printf("Entrada inválida. Use o formato: <Letra> <Número> (ex: B 3)\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }
        letra = toupper((unsigned char)letra);
        int c = letra - 'A';
        if (c < 0 || c >= TAM || l < 0 || l >= TAM) {
            printf("Coordenada fora do intervalo. Letras válidas: A-J; linhas válidas: 0-9.\n");
            continue;
        }
        *linha = l;
        *coluna = c;
        break;
    }
}

/* Função para colocar navios horizontal ou vertical */
void colocarNavio(int tabuleiro[TAM][TAM], int tamanho, char orientacao) {
    int x, y, i;
    while (1) {
        if (orientacao == 'H') {
            lerCoordenada("Digite as coordenadas do navio horizontal (coluna letra, linha numero): ", &x, &y);
            if (y > TAM - tamanho) {
                printf("O navio não cabe a partir dessa coluna. Escolha coluna <= %d.\n", TAM - tamanho);
                continue;
            }
            int ok = 1;
            for (i = 0; i < tamanho; i++) if (tabuleiro[x][y + i] != 0) { ok = 0; break; }
            if (!ok) { printf("Posição ocupada. Escolha outra origem.\n"); continue; }
            for (i = 0; i < tamanho; i++) tabuleiro[x][y + i] = 3;
            break;
        } else if (orientacao == 'V') {
            lerCoordenada("Digite as coordenadas do navio vertical (coluna letra, linha numero): ", &x, &y);
            if (x > TAM - tamanho) {
                printf("O navio não cabe a partir dessa linha. Escolha linha <= %d.\n", TAM - tamanho);
                continue;
            }
            int ok = 1;
            for (i = 0; i < tamanho; i++) if (tabuleiro[x + i][y] != 0) { ok = 0; break; }
            if (!ok) { printf("Posição ocupada. Escolha outra origem.\n"); continue; }
            for (i = 0; i < tamanho; i++) tabuleiro[x + i][y] = 3;
            break;
        }
    }
}