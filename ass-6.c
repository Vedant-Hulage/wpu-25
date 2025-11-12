#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
sem_t mutex,wrt;
int sharedvar=99,readcount=0;
pthread_t writers[5],readers[5];
 

void writer(){ 
printf("\nWriter is trying to enter\n");
sem_wait(&wrt);
printf("Writer has entered CS\n");
sharedvar++;
printf("\nWriter CHANGED THE VALUE OF SHARED VAR TO %d",sharedvar);
sem_post(&wrt);
printf("\n Writer is out of CS");
}

void reader(){
sem_wait(&mutex);
readcount++;
if(readcount==1){
sem_wait(&wrt);
}
sem_post(&mutex);
printf("\n%d reader is reading sharedvar=%d\n",readcount,sharedvar);
printf("Reader is done\n");
sem_wait(&mutex);
readcount--;
if(readcount==0){
sem_post(&wrt);
}
sem_post(&mutex);
}

int main(){
int n2,i;
printf("Enter the number of readers and writers : ");
scanf("%d",&n2);
sem_init(&mutex,0,1);
sem_init(&wrt,0,1);
for(i=0;i<n2;i++){
pthread_create(&writers[i],NULL,(void *)writer,NULL);
pthread_create(&readers[i],NULL,(void *)reader,NULL);
}
for(i=0;i<n2;i++){
pthread_join(writers[i],NULL);
pthread_join(readers[i],NULL);
}
return 0;
}
