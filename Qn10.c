// Simulation of producer - consumer problem using semaphore

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

sem_t empty;  // counts empty slots
sem_t full;   // counts filled slots
pthread_mutex_t mutex;  // to protect buffer

void* producer(void* arg) {
    int item;
    int i;
    for(i = 0; i < 10; i++) {  // produce 10 items
        item = i + 1;
        sem_wait(&empty);  // wait for empty slot
        pthread_mutex_lock(&mutex);

        buffer[in] = item;
        printf("Producer produced: %d at index %d\n", item, in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);  // signal a full slot

        sleep(1); // simulate production time
    }
    return NULL;
}

void* consumer(void* arg) {
    int item;
    int i;
    for(i = 0; i < 10; i++) {  // consume 10 items
        sem_wait(&full);  // wait for full slot
        pthread_mutex_lock(&mutex);

        item = buffer[out];
        printf("Consumer consumed: %d from index %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);  // signal empty slot

        sleep(2); // simulate consumption time
    }
    return NULL;
}

int main() {
    pthread_t prod, cons;

    // Initialize semaphores
    sem_init(&empty, 0, BUFFER_SIZE);  // buffer empty slots = BUFFER_SIZE
    sem_init(&full, 0, 0);             // buffer full slots = 0
    pthread_mutex_init(&mutex, NULL);

    // Create threads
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

