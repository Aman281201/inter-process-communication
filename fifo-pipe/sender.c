#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>

int main(void) {
    char ar[50][11], send[5][11];
    srand(1000);

    //generating 50 random strings
    //printf("hi");
	int itr1=1;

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
	
    for(int i = 0 ; i < 50; i++){printf(".");}
    //printf("%s\n",ar[i]);

    int retfifo;
    retfifo = mkfifo("fifo", 0777);

    int start = 0;


    while(start != 50){
    
    printf("in P1\n");
    

    //start = itr*5;

    //printf("%d\n",start);


    fp = open("fifo", O_WRONLY);

    if(fp < 0)
        {printf("error in opening file\n");
		exit(2);}

		for(int i = start; i < start +5 ; i++)
			strcpy(send[i - start],ar[i]);

        write(fp, send, 5*sizeof(ar[0]));
            
        close(fp);


	sleep(1);
	// 	time_t start,end;
	// time (&start);
	// do time(&end);
	// while(difftime(start,end)<=0.01);

        fp = open("fifo", O_RDONLY);
		

        if(fp < 0)
        printf("error in opening file\n");
        else{

        char inpt;
        
        while(start != itr1*5){
      		
        //for(int i = 0; i < 3; i++)
        read(fp, &inpt, sizeof(char));
        //printf("%c\n",inpt);
	
	
	start = inpt;}
	
        }

        printf("highest Id received\n");
       
        printf("%d\n",start);

        close(fp);
        itr1++;
        printf("\n");
        
        //printf("%d\n",start);
        
    
    //}
    }
    
    return 0;

}
