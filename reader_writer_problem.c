#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t wrt;
pthread_mutex_t mutex;

int readcount = 0;

// Reader function
void* reader(void* arg)
{
    int id = *(int*)arg;

    // Entry Section
    pthread_mutex_lock(&mutex);
    readcount++;

    if(readcount == 1)
    {
        sem_wait(&wrt);
    }

    pthread_mutex_unlock(&mutex);

    // Critical Section
    printf("Reader %d is reading\n", id);
    sleep(1);

    // Exit Section
    pthread_mutex_lock(&mutex);

    readcount--;

    if(readcount == 0)
    {
        sem_post(&wrt);
    }

    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Writer function
void* writer(void* arg)
{
    int id = *(int*)arg;

    sem_wait(&wrt);

    // Critical Section
    printf("Writer %d is writing\n", id);
    sleep(2);

    sem_post(&wrt);

    return NULL;
}

int main()
{
    int nr, nw;

    printf("Enter number of readers: ");
    scanf("%d", &nr);

    printf("Enter number of writers: ");
    scanf("%d", &nw);

    pthread_t r[nr], w[nw];
    int rid[nr], wid[nw];

    // Initialize mutex and semaphore
    pthread_mutex_init(&mutex, NULL);
    sem_init(&wrt, 0, 1);

    // Create reader threads
    for(int i = 0; i < nr; i++)
    {
        rid[i] = i + 1;
        pthread_create(&r[i], NULL, reader, &rid[i]);
    }

    // Create writer threads
    for(int i = 0; i < nw; i++)
    {
        wid[i] = i + 1;
        pthread_create(&w[i], NULL, writer, &wid[i]);
    }

    // Join reader threads
    for(int i = 0; i < nr; i++)
    {
        pthread_join(r[i], NULL);
    }

    // Join writer threads
    for(int i = 0; i < nw; i++)
    {
        pthread_join(w[i], NULL);
    }

    // Destroy mutex and semaphore
    pthread_mutex_destroy(&mutex);
    sem_destroy(&wrt);

    return 0;
}