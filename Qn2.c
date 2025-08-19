#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5          // Number of philosophers
#define EAT_COUNT 3  // Number of times each philosopher will eat

sem_t forks[N];         // Semaphore for each fork
pthread_t philosophers[N];

void* philosopher(void* num) {
    int id = *(int*)num;
    int eat;

    for (eat = 0; eat < EAT_COUNT; eat++) {  // definite loop
        printf("Philosopher %d is thinking.\n", id);
        sleep(1);  // Thinking

        printf("Philosopher %d is hungry.\n", id);

        // Pick up forks (avoid deadlock by ordering)
        if (id % 2 == 0) {
            sem_wait(&forks[id]);
            sem_wait(&forks[(id + 1) % N]);
        } else {
            sem_wait(&forks[(id + 1) % N]);
            sem_wait(&forks[id]);
        }

        // Eating
        printf("Philosopher %d is eating. (Round %d)\n", id, eat + 1);
        sleep(2);

        // Put down forks
        sem_post(&forks[id]);
        sem_post(&forks[(id + 1) % N]);

        printf("Philosopher %d finished eating and is thinking again.\n", id);
    }

    return NULL;
}

int main() {
    int ids[N];
    int i;

    // Initialize semaphores
    for (i = 0; i < N; i++) {
        sem_init(&forks[i], 0, 1);
        ids[i] = i;
    }

    // Create philosopher threads
    for (i = 0; i < N; i++) {
        pthread_create(&philosophers[i], NULL, philosopher, &ids[i]);
    }

    // Wait for all threads to finish
    for (i = 0; i < N; i++) {
        pthread_join(philosophers[i], NULL);
    }

    // Destroy semaphores
    for (i = 0; i < N; i++) {
        sem_destroy(&forks[i]);
    }

    printf("Simulation finished.\n");
    return 0;
}

