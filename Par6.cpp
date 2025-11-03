#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5 // Number of philosophers

pthread_t philosophers[N];
pthread_mutex_t forks[N];

void* philosopher(void* num) {
    int id = *(int*)num;
    
    while (1) {
        // Thinking
        printf("Philosopher %d is thinking.\n", id);
        sleep(rand() % 3);
        
        // Pick up forks (deadlock-free: odd picks left first, even picks right first)
        if (id % 2 == 0) {
            pthread_mutex_lock(&forks[(id + 1) % N]); // right fork
            pthread_mutex_lock(&forks[id]); // left fork
        } else {
            pthread_mutex_lock(&forks[id]); // left fork
            pthread_mutex_lock(&forks[(id + 1) % N]); // right fork
        }
        
        // Eating
        printf("Philosopher %d is eating.\n", id);
        sleep(rand() % 2 + 1);
        
        // Put down forks
        pthread_mutex_unlock(&forks[id]);
        pthread_mutex_unlock(&forks[(id + 1) % N]);
        
        printf("Philosopher %d has finished eating and put down forks.\n", id);
    }
    
    return NULL;
}

int main() {
    int i;
    int ids[N];
    
    // Initialize mutexes
    for (i = 0; i < N; i++)
        pthread_mutex_init(&forks[i], NULL);
    
    // Create philosopher threads
    for (i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&philosophers[i], NULL, philosopher, &ids[i]);
    }
    
    // Join philosopher threads (infinite loop; use Ctrl+C to stop)
    for (i = 0; i < N; i++)
        pthread_join(philosophers[i], NULL);
    
    // Destroy mutexes
    for (i = 0; i < N; i++)
        pthread_mutex_destroy(&forks[i]);
    
    return 0;
}
