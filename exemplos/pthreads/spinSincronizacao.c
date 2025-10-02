#include <pthread.h>
#include <stdio.h>

// Compilação e execução:
// if [ ! spinSincronizacao -nt spinSincronizacao.c ]; then gcc -Wall spinSincronizacao.c -o spinSincronizacao -pthread; fi
// time ./spinSincronizacao

// #define  NUM_THREADS   1000
// #define  NUM_ITERS     1000
#define  NUM_THREADS   100
#define  NUM_ITERS     10000

int global = 0;

// pthread_mutex_t _mutex;
pthread_spinlock_t _slock;

void*
threadFun (void *arg)
{
  for (int i = 0; i < NUM_ITERS; ++i) {
    // pthread_mutex_lock(&_mutex);
	  pthread_spin_lock(&_slock);
      global++;
    // pthread_mutex_unlock(&_mutex);
	  pthread_spin_unlock(&_slock);
  }
  return NULL;
}

int
main(void)
{
  int i;
  pthread_t threads[NUM_THREADS];

  // pthread_mutex_init(&_mutex, NULL);
	pthread_spin_init(&_slock, PTHREAD_PROCESS_PRIVATE);

  for (i = 0; i < NUM_THREADS; ++i)
    pthread_create(&threads[i], NULL, threadFun, NULL);

  for (i = 0; i < NUM_THREADS; ++i)
    pthread_join(threads[i], NULL);

  printf("global: %d\n",global);

  // pthread_mutex_destroy (&_mutex);
	pthread_spin_destroy (&_slock);

  return 0;
}