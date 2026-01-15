#include<stdio.h>
#include<sys/wait.h>
#include<unistd.h>
#include<stdlib.h>
#include<pthread.h>
int size=5;
pthread_mutex_t lock;
void* avg(void*ptr){
    for(int i=0 ;i <100000;i++){
        pthread_mutex_lock(&lock);
        size++;
        pthread_mutex_unlock(&lock);

    }
     


}






int main(){
 pthread_mutex_init(&lock,NULL);
 pthread_t id;
 pthread_t id2;
   pthread_create(&id,NULL,avg,NULL);
   pthread_create(&id2,NULL,&avg,NULL);
   pthread_join(id,NULL);
   pthread_join(id2,NULL);
printf("%d",size);
    return 0;
}