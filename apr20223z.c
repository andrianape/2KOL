#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/ipc.h>

struct msg 
{
    long mtype;
    int broj;
};

int main(int argc, char* argv[])
{
    srand(time(0));
    int msqid;
    int N;
    struct msg m;
    m.mtype = 1;
    msqid = msgget(10000, 0666 | IPC_CREAT);
    if(fork() == 0)
    {
        //dete
        int p=0;
        int n=0;
        msgrcv(msqid, &m, sizeof(m.broj), 1, 0);
        while(m.broj != -1)
        {
            //msgrcv(msqid, &m, sizeof(m.broj), 1, 0);
            if(m.broj % 2 == 0)
                p++;
            else
                n++;
            printf("Primljen broj: %d\n", m.broj);
             msgrcv(msqid, &m, sizeof(m.broj), 1, 0);
        }
        printf("Broj parnih: %d, a broj neparnih: %d\n", p, n);
    
    }
    else
    {
        //roditelj
        N = rand() % 10 +1;
        for(int i=0; i<N; i++)
        {
            m.broj = rand() % 100 + 1;
            msgsnd(msqid, &m, sizeof(m.broj), 0);
        }
        m.broj = -1;
        msgsnd(msqid, &m, sizeof(m.broj), 0);
        wait(NULL);
        msgctl(msqid, IPC_RMID, NULL);
    }
    return 0;
}