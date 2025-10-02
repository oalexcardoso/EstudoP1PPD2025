typedef struct puzzle {
    int x, y;
    int val[]; // configuração do puzzle
} puzzle_t;
...
void puzzle_test (puzzle_t * puzzle)
{
    puzzle_t *next;
    if ( cost (puzzle) == 0 ) {   // é a solução
        print_solution(puzzle);
    } else {
        for (int i=0; i<4; i++)   // Testa movimentos possíveis (0:up,1:down,2:left,3:right)
            if ( next = move(current, i) ) // se movimento é possível, cria novo puzzle p/teste
                puzzle_test(next);
    }
    free(puzzle);
}

int main(int argc, char* argv[])
{
    // aloca memória e lê puzzle inicial
    puzzle_t *puzzle = new_puzzle ( input_file );
    puzzle_test(puzzle);
    return 0;
}
