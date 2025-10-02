// ➕ inserir
#include <omp.h>

// ➕ antes do laço que calcula a próxima geração:
#pragma omp parallel for collapse(2) schedule(static)
for (i=0; i< size; i++)
    for (j=0; j< size; j++) {
        int v = vizinhos (board, size, i, j);
        if (v == 3) newboard[i][j] = 1;
        if (v >= 4) newboard[i][j] = 0;
        if (v == 2) newboard[i][j] = board[i][j];
        if (v <= 1) newboard[i][j] = 0;
    }

// ➕ antes do laço que copia o tabuleiro:
#pragma omp parallel for collapse(2) schedule(static)
for (i=0; i< size; i++)
    for (j=0; j< size; j++)
        board[i][j] = newboard[i][j];