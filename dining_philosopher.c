#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5          // Number of philosophers
#define ROUNDS 2     // Number of eating rounds

sem_t chopstick[N];
pthread_mutex_t mutex;

// Philosopher function
void* philosopher(void* arg)
{
    int id = *(int*)arg;

    for(int r = 0; r < ROUNDS; r++)
    {
        // Thinking
        printf("Philosopher %d is thinking\n", id);
        sleep(1);

        // Take chopsticks
        pthread_mutex_lock(&mutex);

        sem_wait(&chopstick[id]);
        sem_wait(&chopstick[(id + 1) % N]);

        pthread_mutex_unlock(&mutex);

        // Eating
        printf("Philosopher %d is eating\n", id);
        sleep(1);

        // Put down chopsticks
        sem_post(&chopstick[id]);
        sem_post(&chopstick[(id + 1) % N]);

        printf("Philosopher %d finished eating\n", id);
    }

    return NULL;
}

int main()
{
    pthread_t ph[N];
    int id[N];

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize semaphores for chopsticks
    for(int i = 0; i < N; i++)
    {
        sem_init(&chopstick[i], 0, 1);
    }

    // Create philosopher threads
    for(int i = 0; i < N; i++)
    {
        id[i] = i;
        pthread_create(&ph[i], NULL, philosopher, &id[i]);
    }

    // Wait for all philosophers
    for(int i = 0; i < N; i++)
    {
        pthread_join(ph[i], NULL);
    }

    // Destroy semaphores
    for(int i = 0; i < N; i++)
    {
        sem_destroy(&chopstick[i]);
    }

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}