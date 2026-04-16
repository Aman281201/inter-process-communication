#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET "aman.socket"

int main(){

	//unlink("aman.socket");

	char ar[50][11], send[5][11];

    srand(1000);

    //generating 50 random strings
    //printf("hi");
int itr=0;

    char alph[26]={'a','b','c','d','e','f',
    'g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};

    int num,fp;

    for(int i = 0 ; i < 50; i++)
    {
        for(int j = 0 ; j < 10 ; j++)
            {ar[i][j] = alph[(rand()%26)];}

           ar[i][10] = '\0';
		   //ar[i][11] = i;
    }

	sleep(1);
	
	struct sockaddr_un addr;
           int ret;
           int data_socket;
           char buffer[128];

           /* Create local socket. */

           data_socket = socket(AF_UNIX, SOCK_SEQPACKET, 0);

           if (data_socket == -1) {
               perror("socket");
               exit(42);
           }

           memset(&addr, 0, sizeof(addr));



           addr.sun_family = AF_UNIX;
           strncpy(addr.sun_path, "aman.socket", sizeof(addr.sun_path) - 1);

           ret = connect(data_socket, (const struct sockaddr *) &addr,sizeof(addr));
			
		// 	if (ret == -1) {
        //        fprintf(stderr, "The server is down.\n");
        //        exit(EXIT_FAILURE);
        //    }
			int start = 0, itr1 = 0;
			char sendData[5][11];

			while(itr1<10){
		   
           itr1++;

			for(int i = 0; i < 5; i++)
			strcpy(sendData[i],ar[start + i]);

           //for (int i = 1; i < argc; ++i) {
			   
               ret = write(data_socket, sendData, strlen(sendData[0])*5);

               if (ret == -1) {
                   perror("write");
                   break;
               }
			   

           strcpy(buffer, "END");

           ret = write(data_socket, buffer, strlen(buffer) + 1);
           if (ret == -1) {
               perror("write");
               exit(EXIT_FAILURE);
           }

			char num;
        	ret = read(data_socket, &num, sizeof(char));

			start += num;
			printf("highest ID recieved from P2 is :%d\n",num);

           if (ret == -1) {
               perror("read");
               exit(EXIT_FAILURE);
           }


           buffer[sizeof(buffer) - 1] = 0;

          // printf("Result = %s\n", buffer);
		}
           close(data_socket);

           exit(42);
}