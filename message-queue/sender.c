#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
  
// structure for message queue
struct mesg_buffer {
    long mesg_type;
    char mesg_text[5][11];
	int indexes[5];
	int max;
} message, message1;
  
int main()
{

	char ar[50][20];
	srand(100);
    //generating 50 random strings
    //printf("hi");

    char alph[26]={'a','b','c','d','e','f',
    'g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};

    int num;

    for(int i = 0 ; i < 50; i++)
    {
        for(int j = 0 ; j < 10 ; j++)
            ar[i][j] = alph[(rand()%26)];

        ar[i][10] = '\0';
    }

	//sleep(1);
    key_t key;
    int msgid;
  
    key = ftok("q1", 65);
  

    msgid = msgget(key, 0666 | IPC_CREAT);

	key_t key1;
    int msgid2;
  
    key1 = ftok("q2", 66);

    msgid2 = msgget(key1, 0666 | IPC_CREAT);

	int start = 0;

int itr1 = 1;
	while(start < 50){
		
	
    message.mesg_type = 1;
	message.max = 0;
  
    // msgsnd to send message
	   for(int i = 0 ; i < 5; i++)
        {strcpy(message.mesg_text[i],ar[start + i]);
		message.indexes[i] = start + i;
		}
		
    msgsnd(msgid, &message, sizeof(message), 0);

	while(message1.max < (itr1*5 - 1)){
		msgrcv(msgid2, &message1, sizeof(message1), 0, MSG_NOERROR|IPC_NOWAIT);
	}
	
	itr1++;
	start = message1.max + 1;
    printf("Max index received is : %d \n", message1.max);
	//msgctl(msgid2, IPC_RMID, NULL);

	}
	
    return 0;
}
