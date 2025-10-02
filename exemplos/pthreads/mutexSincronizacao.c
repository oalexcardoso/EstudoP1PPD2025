#include <pthread.h>
#include <stdio.h>

// Compilação e execução:
// if [ ! mutexSincronizacao -nt mutexSincronizacao.c ]; then gcc -Wall mutexSincronizacao.c -o mutexSincronizacao -pthread; fi
// time ./mutexSincronizacao

// #define  NUM_THREADS   1000
// #define  NUM_ITERS     1000
#define  NUM_THREADS   100
#define  NUM_ITERS     10000

int global = 0;

pthread_mutex_t _mutex;

void*
threadFun (void *arg)
{
  for (int i = 0; i < NUM_ITERS; ++i) {
    pthread_mutex_lock(&_mutex);
      global++;                        // seção crítica
    pthread_mutex_unlock(&_mutex);
  }
  return NULL;
}

int
main(void)
{
  int i;
  pthread_t threads[NUM_THREADS];

  pthread_mutex_init(&_mutex, NULL);

  for (i = 0; i < NUM_THREADS; ++i)
    pthread_create(&threads[i], NULL, threadFun, NULL);

  for (i = 0; i < NUM_THREADS; ++i)
    pthread_join(threads[i], NULL);

  printf("global: %d\n",global);

  pthread_mutex_destroy (&_mutex);

  return 0;
}