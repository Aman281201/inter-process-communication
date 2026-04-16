#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
  

struct mesg_buffer {
    long mesg_type;
    char mesg_text[5][11];
	int indexes[5];
	int max;
} message, message1;

int main()
{
	//sleep(1);

    key_t key;
    int msgid;
  
    key = ftok("q1", 65);
    msgid = msgget(key, 0666 | IPC_CREAT);

	key_t key1;
    int msgid2;

  
    key1 = ftok("q2", 66);
    msgid2 = msgget(key1, 0666 | IPC_CREAT);

int itr1 = 1;

	while(itr1 < 11){

  
    while(message.indexes[4] != itr1*5 - 1)
	{
		if(msgrcv(msgid, &message, sizeof(message), 0, MSG_NOERROR|IPC_NOWAIT) == -1){}
		//printf("error\n");
	}

		itr1++;

    printf("Data Received is : \n");

	for(int i = 0; i < 5; i++)
		printf("%s\n",message.mesg_text[i]);

    message1.mesg_type = 1;
  
    // msgsnd to send message
	message1.max = message.indexes[4];
	
	sleep(1);

    
	msgsnd(msgid2, &message1, sizeof(message1), 0);

	}
	msgctl(msgid, IPC_RMID, NULL);
  
    return 0;
}
