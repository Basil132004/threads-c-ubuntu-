#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t mutex, wrt;
int readCount = 0;

void* reader(void* arg) {
    int id = *(int*)arg;

    sem_wait(&mutex);
    readCount++;
    if (readCount == 1)
        sem_wait(&wrt);
    sem_post(&mutex);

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

    sem_wait(&wrt);
    printf("Writer %d is WRITING\n", id);
    sleep(1);
    sem_post(&wrt);

    return NULL;
}

int main() {
    pthread_t r[5], w[2];
    int id[5] = {1,2,3,4,5};

    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);

    for (int i=0;i<5;i++)
        pthread_create(&r[i], NULL, reader, &id[i]);

    for (int i=0;i<2;i++)
        pthread_create(&w[i], NULL, writer, &id[i]);

    for (int i=0;i<5;i++)
        pthread_join(r[i], NULL);
    for (int i=0;i<2;i++)
        pthread_join(w[i], NULL);

    return 0;
}
