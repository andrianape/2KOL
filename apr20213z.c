#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/msg.h>

struct broj
{
    long mtype;
    int br[2];
};

struct recenica
{
    long mtype;
    char msg[100];
};

int main(int argc, char* argv[])
{
    int msqid;
    msqid = msgget(10000, 0666 | IPC_CREAT);
    struct broj broj;
    struct recenica red;
    broj.mtype = 2;
    red.mtype = 1;
    broj.br[0] = 0;
    broj.br[1] = 0;

    if(fork() != 0)
    {
        //roditelj
        FILE* f = fopen(argv[1], "r");
        while(fgets(red.msg, 100, f) != NULL)
        {
            
            msgsnd(msqid, &red, sizeof(red.msg), 0);
            //+1 zbog \0 karaktera
            sleep(1);
            msgrcv(msqid, &broj, sizeof(broj) - sizeof(long), 2, 0);
            printf("Redni broj: %d, broj velikih slova: %d\n", broj.br[0], broj.br[1]);

        }
        fclose(f);
        strcpy(red.msg, "kraj");
        msgsnd(msqid, &red, sizeof(red.msg), 0);
        printf("KRAJ\n");
        wait(NULL);
        msgctl(msqid, IPC_RMID, 0);
    }
    else
    {
        //dete
        int br = 1;
        while(1)
        {
            msgrcv(msqid, &red, sizeof(red.msg), 1, 0);
            if(strcmp(red.msg, "kraj") == 0)
                break;
            int s = 0;
            for(int i=0; i<strlen(red.msg); i++)
            {
                if(red.msg[i] >= 'A' && red.msg[i] <= 'Z')
                    s++;

            }
            broj.br[0] = br;
            broj.br[1] = s;
            msgsnd(msqid, &broj, sizeof(broj) - sizeof(long), 0);
            br++;
        }
    }
    return 0;
}