#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define SIZE 5 // Size of the buffer

int buffer[SIZE];
int in = 0, out = 0;

sem_t empty, full;
pthread_mutex_t mutex;

// Producer function
void* producer(void* arg) {
    int item;
    int i;
    
    for (i = 1; i <= 10; i++) {
        item = rand() % 100;
        
        sem_wait(&empty);    // Wait for empty slot
        pthread_mutex_lock(&mutex);    // Enter critical section
        
        buffer[in] = item;
        printf("Producer produced: %d at %d\n", item, in);
        in = (in + 1) % SIZE;
        
        pthread_mutex_unlock(&mutex);    // Exit critical section
        sem_post(&full);    // Signal that buffer has data
        
        sleep(1);
    }
    return NULL;
}

// Consumer function
void* consumer(void* arg) {
    int item;
    int i;
    
    for (i = 1; i <= 10; i++) {
        sem_wait(&full);    // Wait for filled slot
        pthread_mutex_lock(&mutex);    // Enter critical section
        
        item = buffer[out];
        printf("\tConsumer consumed: %d from %d\n", item, out);
        out = (out + 1) % SIZE;
        
        pthread_mutex_unlock(&mutex);    // Exit critical section
        sem_post(&empty);    // Signal that buffer has space
        
        sleep(2);
    }
    return NULL;
}

int main() {
    pthread_t prod, cons;
    
    // Initialize semaphores and mutex
    sem_init(&empty, 0, SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);
    
    // Create producer and consumer threads
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);
    
    // Wait for threads to finish
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);
    
    // Destroy semaphores and mutex
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);
    
    return 0;
}
