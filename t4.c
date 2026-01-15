#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_READERS 5

sem_t mutex;
sem_t wrt;
sem_t readerLimit;

int readerCount = 0;
int readersInBatch = 0;

void* reader(void* arg) {
    int id = *(int*)arg;

    // Allow only 5 readers at a time
    sem_wait(&readerLimit);

    sem_wait(&mutex);
    readerCount++;
    readersInBatch++;

    if (readerCount == 1)
        sem_wait(&wrt);
    sem_post(&mutex);

    // Critical Section
    printf("Reader %d is READING\n", id);
    sleep(1);

    sem_wait(&mutex);
    readerCount--;

    if (readerCount == 0) {
        sem_post(&wrt);
        if (readersInBatch == MAX_READERS)
            readersInBatch = 0;
    }

    sem_post(&mutex);
    sem_post(&readerLimit);

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    sem_wait(&wrt);

    // Critical Section
    printf("Writer %d is WRITING\n", id);
    sleep(1);

    sem_post(&wrt);
    return NULL;
}

int main() {
    pthread_t r[8], w[3];
    int id[11] = {1,2,3,4,5,6,7,8,9,10,11};

    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);
    sem_init(&readerLimit, 0, MAX_READERS);

    // Create 8 readers
    for (int i = 0; i < 8; i++)
        pthread_create(&r[i], NULL, reader, &id[i]);

    // Create 3 writers
    for (int i = 0; i < 3; i++)
        pthread_create(&w[i], NULL, writer, &id[i+8]);

    for (int i = 0; i < 8; i++)
        pthread_join(r[i], NULL);
    for (int i = 0; i < 3; i++)
        pthread_join(w[i], NULL);

    return 0;
}
