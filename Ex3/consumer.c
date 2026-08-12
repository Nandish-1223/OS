#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/ipc.h>
#include<sys/shm.h>
#include<unistd.h>
#include<sys/wait.h>

int main(){
   int shmid,num,*buf,i;
   int size = 10;
   int out = 0;

   shmid = shmget(2462,sizeof(int)*size,IPC_CREAT|00600);

   if(shmid == -1){
      perror("shmget");
      return 1;
   }

   buf = (int*)shmat(shmid,NULL,0);

   if(buf == (int*)-1){
      perror("shmat");
      return 0;
   }
   else{
      printf("Consumed Data\n");
      for(i = 0; i<size; i++){
	 num = buf[out];
	 printf("%d ",num);
	 out = (out + 1) % size;
      }
      shmdt(buf);
      shmctl(shmid,IPC_RMID,NULL);
      return 0;
   }
}
