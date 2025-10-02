// ➕ inserir
#include <pthread.h>

#define MAXT 64
int P = 4;                    // número de threads
typedef struct { int i0, i1, tid; } args_t;
double partial[MAXT];

// ➕ inserir (acima do laço principal) – função de trabalho
static void *step_compute(void *pa){
    args_t a = *(args_t*)pa;
    double local = 0.0;
    for (int i=a.i0; i<=a.i1; ++i)
        for (int j=1; j<N-1; ++j){
            next[i][j] = temp[i][j]
              + cx*( temp[i+1][j] + temp[i-1][j] - 2*temp[i][j] )
              + cy*( temp[i][j+1] + temp[i][j-1] - 2*temp[i][j] );
            local += fabs(next[i][j] - temp[i][j]);
        }
    partial[a.tid] = local;
    return NULL;
}

// ➖ remova este bloco:
// for (i = 1; i < N-1; i++)
//   for (j = 1; j < N-1; j++) { ... }

// ➕ coloque no lugar:
diff = 0.0;
pthread_t th[MAXT];
args_t a[MAXT];
int rows = (N-2)/P, extra = (N-2)%P, s = 1;
for (int t=0; t<P; ++t){
    int len = rows + (t < extra);
    a[t] = (args_t){ s, s+len-1, t };
    s += len;
    pthread_create(&th[t], NULL, step_compute, &a[t]);
}
for (int t=0; t<P; ++t){
    pthread_join(th[t], NULL);
    diff += partial[t];              // redução do diff
}