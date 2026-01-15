#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t mutex;          // Protects readCount
sem_t wrt;            // Controls access to shared resource
sem_t serviceQueue;   // Maintains arrival order

int readCount = 0;

void* reader(void* arg) {
    int id = *(int*)arg;

    // Arrival order
    sem_wait(&serviceQueue);

    sem_wait(&mutex);
    readCount++;
    if (readCount == 1)
        sem_wait(&wrt);
    sem_post(&mutex);

    sem_post(&serviceQueue);

    // Critical Section
    printf("Reader %d is READING\n", id);
    sleep(1);

    sem_wait(&mutex);
    readCount--;
    if (readCount == 0)
        sem_post(&wrt);
    sem_post(&mutex);

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    // Arrival order
    sem_wait(&serviceQueue);
    sem_wait(&wrt);
    sem_post(&serviceQueue);

    // Critical Section
    printf("Writer %d is WRITING\n", id);
    sleep(1);

    sem_post(&wrt);
    return NULL;
}

int main() {
    pthread_t r[5], w[3];
    int id[8] = {1,2,3,4,5,6,7,8};

    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);
    sem_init(&serviceQueue, 0, 1);

    // Create reader threads
    for (int i = 0; i < 5; i++)
        pthread_create(&r[i], NULL, reader, &id[i]);

    // Create writer threads
    for (int i = 0; i < 3; i++)
        pthread_create(&w[i], NULL, writer, &id[i]);

    for (int i = 0; i < 5; i++)
        pthread_join(r[i], NULL);
    for (int i = 0; i < 3; i++)
        pthread_join(w[i], NULL);

    return 0;
}
