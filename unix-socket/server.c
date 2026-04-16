#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

int main()
       {
		   //unlink("aman.socket");
           struct sockaddr_un name;
           int ret;
           int connection_socket;
           int data_socket;
           int result;
           char buffer[128];

           /* Create local socket. */

           connection_socket = socket(AF_UNIX, SOCK_SEQPACKET, 0);


           if (connection_socket == -1) {
               perror("socket");
               exit(EXIT_FAILURE);
           }

           memset(&name, 0, sizeof(name));

           name.sun_family = AF_UNIX;
           strncpy(name.sun_path, "aman.socket", sizeof(name.sun_path) - 1);

           ret = bind(connection_socket, (const struct sockaddr *) &name,sizeof(name));


           if (ret == -1) {
               perror("bind");
               exit(EXIT_FAILURE);
           }

           ret = listen(connection_socket, 20);


           if (ret == -1) {
               perror("listen");
               exit(EXIT_FAILURE);
           }


               data_socket = accept(connection_socket, NULL, NULL);

               if (data_socket == -1) {
                   perror("accept");
                   exit(EXIT_FAILURE);
               }

               result = 0;

			   int start = 0;
			   int itr1=0;
			   char data[5][11];

               while(itr1<10) {
				   	itr1++;
				

                   ret = read(data_socket, data, sizeof(buffer));

                   if (ret == -1) {
                       perror("read");
                       exit(EXIT_FAILURE);
                   }

				   for(int i = 0 ; i < 5; i++)
				   printf("%s\n",data[i]);

					start += 5;

                   buffer[sizeof(buffer) - 1] = 0;


                   if (!strncmp(buffer, "DOWN", sizeof(buffer))) {
                       break;
                   }

                   if (!strncmp(buffer, "END", sizeof(buffer))) {
                       break;
                   }


                   result += atoi(buffer);
               


               sprintf(buffer, "%d", result);

			   char x = start;

               ret = write(data_socket, &x , sizeof(char));

               if (ret == -1) {
                   perror("write");
                   exit(EXIT_FAILURE);
               }

			

			sleep(1);
			
			}

            close(data_socket);

           close(connection_socket);

           unlink("aman.socket");

           exit(42);
       }
