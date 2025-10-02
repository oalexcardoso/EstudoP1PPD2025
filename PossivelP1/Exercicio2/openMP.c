// ➕ inserir
#include <omp.h>

// Em main(...) — substituir a chamada sequencial por um parallel for:
    // ➖ remover:
    /// puzzle_test(puzzle);

    // ➕ colocar:
    #pragma omp parallel for schedule(static)
    for (int dir = 0; dir < 4; ++dir) {
        puzzle_t *next = move(puzzle, dir);
        if (next) puzzle_test(next);   // recursão segue sequencial em cada ramo
    }