//Código feito e testado através do OnlinGDB devido não rodar corretamente no Windowns por conta das Pthreads!
//Adicionado no VS code para subir no Github

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>     
#include <time.h>

#define N_PHIL 5
#define TIMES_TO_EAT 3

pthread_mutex_t forks[N_PHIL];
int eat_count[N_PHIL];

void think(int id) {
    int t = rand() % 1000 + 200; 
    printf("Filósofo %d está pensando (%d ms)\n", id, t);
    usleep(t * 1000);
}

void eat(int id) {
    int t = rand() % 800 + 200;
    printf("Filósofo %d está comendo (%d ms) — refeição #%d\n", id, t, eat_count[id] + 1);
    usleep(t * 1000);
}

void *philosopher(void *arg) {
    int id = *(int *)arg;
    free(arg);

    int left = id;
    int right = (id + 1) % N_PHIL;

    for (;;) {
        
        if (eat_count[id] >= TIMES_TO_EAT) break;

        think(id);

        
        int first = left < right ? left : right;
        int second = left < right ? right : left;

        
        pthread_mutex_lock(&forks[first]);
        printf("Filósofo %d pegou o hashi %d (primeiro)\n", id, first);
        usleep(1000);

    
        pthread_mutex_lock(&forks[second]);
        printf("Filósofo %d pegou o hashi %d (segundo)\n", id, second);
        
        eat(id);
        eat_count[id]++;

       
        pthread_mutex_unlock(&forks[second]);
        pthread_mutex_unlock(&forks[first]);
        printf("Filósofo %d largou os hashis %d e %d\n", id, first, second);
    }

    printf("Filósofo %d terminou (comeu %d vezes)\n", id, TIMES_TO_EAT);
    return NULL;
}

int main(void) {
    srand((unsigned)time(NULL));

    pthread_t tids[N_PHIL];

    for (int i = 0; i < N_PHIL; ++i) {
        pthread_mutex_init(&forks[i], NULL);
        eat_count[i] = 0;
    }
    for (int i = 0; i < N_PHIL; ++i) {
        int *id = malloc(sizeof(int));
        *id = i;
        if (pthread_create(&tids[i], NULL, philosopher, id) != 0) {
            perror("pthread_create");
            return 1;
        }
    }
    for (int i = 0; i < N_PHIL; ++i) {
        pthread_join(tids[i], NULL);
    }
    for (int i = 0; i < N_PHIL; ++i) {
        pthread_mutex_destroy(&forks[i]);
    }

    printf("Jantar finalizado: todos comeram %d vezes.\n", TIMES_TO_EAT);
    return 0;
}