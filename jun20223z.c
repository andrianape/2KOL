#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <sys/ipc.h>

struct msg
{
    long mtype;
    int broj;
};

int main(int argc, char* argv[])
{
    int msqid;
    struct msg m;
    m.mtype = 1;
    msqid = msgget(10001, 0666 | IPC_CREAT);
    if(fork() == 0)
    {
        //dete
        //int s = 0;
        for(int i=0; i<10; i++)
        {
            int s = 0;
            msgrcv(msqid, &m, sizeof(m.broj), 1, 0);
            int b = m.broj;
            while(b > 0)
            {
                s += b % 10;
                b = b / 10;
                
            }
            printf("Rezultat je: %d\n", s);
            fflush(stdout);
            
        }
    }
    else
    {
        //roditelj
        for(int i=0; i<10; i++)
        {
            printf("Uneti broj: ");
            fflush(stdout);
            scanf("%d", &m.broj);
            msgsnd(msqid, &m, sizeof(m.broj), 0);
            sleep(2);
        }
        wait(NULL);
        msgctl(msqid, IPC_RMID, NULL);
        
    }
    return 0;
}