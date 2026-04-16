#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>

int main()
{
    int num,fp, index=0;

    char ind;
    
    while(index != 50){
        printf("in P2\n");

        sleep(1);

        char inpt[5][11];index = index + 5;
        
		fp = open("fifo", O_RDONLY);
		do{
            read(fp, inpt, sizeof(inpt));
            }while(strlen(inpt[0])!=10);
            
        close(fp); 

        for(int i = 0; i < 5; i++)
            {for(int j = 0; j < 10; j++)
                printf("%c",inpt[i][j]);//,i);
                
                printf("\n");
            }
    
    fp = open("fifo", O_WRONLY);
    
    //if(index == 0)
    // {
    //     ind[0] = '0';
    //     ind[1] = '0';
    //     ind[2] = '\0';
    // }
    // else if (index == 5)
    // {
    //     ind[0] = '0';
    //     ind[1] = '5';
    //     ind[2] = '\0';
    // }
    // else{
    //sprintf(ind,"%d",index);
    // }
    //strcat(ind,"\0");
    ind = index;
    //printf("%s.\n",ind);
    for(int i = 0; i < 5; i++)
        {write(fp, &ind, sizeof(char));
        }
            
    close(fp);

   
	// time_t start,end;
	// time (&start);
	// do time(&end);
	// while(difftime(start,end)<=0.01);
    }
    return 0;
}
