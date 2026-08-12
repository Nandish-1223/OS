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
   int in = 0;

   shmid = shmget(2462,sizeof(int)*size,IPC_CREAT|00600);

   if(shmid == -1){
      perror("shmget");
      return 1;
   }

   buf = (int*)shmat(shmid,NULL,0);

   if(buf == (int*)-1){
      perror("shmat");
      return 1;
   }
   else{
      for(i = 0; i<size; i++){
	 printf("Enter Data %d:",i+1);
	 scanf("%d",&num);
	 buf[in] = num;
	 in = (in + 1) % size;
      }
   }
   shmdt(buf);
   //shmctl(shmid,IPC_RMID,NULL);
   return 0;
}
