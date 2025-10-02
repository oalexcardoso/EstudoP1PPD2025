/*
 * Objetivo:
   Observar a criação de threads e o término de suas execuções.
   pthread_exit() ou return indicam fim de thread.
   Main thread deve esperar threads terminarem, ou sair com pthread_exit().
   Se função main terminar (return, exit ou _exit), processo todo (todas as suas
   threads) termina.
 */

// Compilação e execução:
// if [ ! criacao -nt criacao.c ]; then gcc criacao.c -o criacao -pthread; fi
// ./criacao

#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define NUM_THREADS	4

void * hello_w(void *arg)
{
  pthread_t tid = pthread_self();

  sleep(5);

	printf("Um alo^ da thread %lu, parte do processo %d\n",
        (long unsigned)tid, (int)getpid() );

	pthread_exit(NULL);
}

int main (int argc, char *argv[])
{
	int t, status;

  // vetor de pthread_t para salvamento dos identificadores das threads
	pthread_t threads[NUM_THREADS];

  printf("Processo %d vai criar threads...\n\n", getpid() );

	for (t=0; t < NUM_THREADS; t++) {

		status = pthread_create(&threads[t], NULL, hello_w, NULL);

		if (!status) {
      printf("main criou thread %d (%lu)\n",t,(long unsigned)threads[t]);
    } else {
			printf("Falha da criacao da thread %d (%d)\n",t,status);
			return (1);
		}
	}

// pthread_exit(NULL);
// return 0;
// sleep(30);

  // Se função main, ou qualquer thread, terminar com exit, processo todo termina
  // Em geral, main executa algo e, ao final, espera demais threads acabarem antes
  // de terminar o programa. Espera pela conclusão é feita com pthread_join()

  // loop de espera pelo término da execução das threads
  for (t=0; t < NUM_THREADS; t++) {

    // join ignorando o valor de retorno
    status = pthread_join(threads[t], NULL);

    if (! status) {
      printf("Thread %d (%lu) retornou\n",t,(long unsigned)threads[t]);
    } else{
      fprintf(stderr,"Erro em pthread_join (%d)\n",status);
      return (2);
    }
  }

  return 0;
}