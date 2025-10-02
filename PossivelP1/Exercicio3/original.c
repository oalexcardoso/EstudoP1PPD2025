int size = ...;          // dimensões do tabuleiro (size x size)
int steps = ...;         // número definido de passos / iterações / gerações
...
char *board, *newboard, **tmp;     // tabuleiros e ponteiro

main()
{
    int s, i, j;

    // determina dimensões do tabuleiro e aloca espaço em memória (board e newboard)
    // lê tabuleiro de arquivo ou gera aleatoriamente

    for (s=0; s< steps; s++) {   // iterações para um número de passos definido

        // aplica o critério para cada célula do tabuleiro, gerando a próxima geração
        for (i=0; i< size; i++)
            for (j=0; j< size; j++) {
                int v = vizinhos (board, size, i, j);
                if (v == 3) newboard[i][j] = 1;
                if (v >= 4) newboard[i][j] = 0;
                if (v == 2) newboard[i][j] = board[i][j];
                if (v <= 1) newboard[i][j] = 0;
            }

        // copia novo tabuleiro para tabuleiro original
        for (i=0; i< size; i++)
            for (j=0; j< size; j++)
                board[i][j] = newboard[i][j];
    }
}
...

// retorna o número de células vivas nas vizinhanças da célula i,j
int vizinhos (char * board, int size, int i, int j)
{
    int k, l, count=0;

    // considera tabuleiro não contínuo; células nas bordas não têm todos os vizinhos
    int sk = (i > 0) ? i - 1 : i;      // verifica # vizinhos na horizontal
    int ek = (i < size-1) ? i + 1 : i;
    int sl = (j > 0) ? j - 1 : j;      // verifica # vizinhos na vertical
    int el = (j < size-1) ? j + 1 : j;

    for (k=sk; k <= ek; k++)
        for (l=sl; l <= el; l++)
            count += board[k][l];

    count -= board[i][j];              // célula i,j foi contada nos loops
    return count;
}
