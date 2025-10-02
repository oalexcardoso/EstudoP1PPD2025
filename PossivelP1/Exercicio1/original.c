...
#define N ...
...
double temp[N][N], next[N][N];

double cx = ...; double cy = ...;
double diff;
double threshold = ...;

// Configura estado inicial de temp[][]...
...

for ( ; ; ) {
    diff = 0.0;
    for (i = 1; i < N-1; i++)
        for (j = 1; j < N-1; j++) {
            next[i][j] = temp[i][j] +
                         cx * ( temp[i+1][j] + temp[i-1][j] - 2 * temp[i][j] ) +
                         cy * ( temp[i][j+1] + temp[i][j-1] - 2 * temp[i][j] );
            diff += fabs ( next[i][j] - temp[i][j] );
        }

    if (diff < threshold)
        break;
    else
        for (i = 1; i < N-1; i++)
            for (j = 1; j < N-1; j++)
                temp[i][j] = next[i][j];
}
...