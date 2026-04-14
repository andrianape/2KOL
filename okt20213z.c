#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <string.h>
#include <time.h>

struct student
{
    char ime[20];
    char prezime[25];
    int indeks;
};
struct poruka
{
    long type;
    struct student stud;
};

void stampaj(struct student p)
{
    printf("Ime: %s, Prezime: %s, Indeks: %d\n", p.ime, p.prezime, p.indeks);
}

int main(int argc, char* argv[])
{
    int msqid;
    struct poruka p;
    p.type = 1;
    msqid = msgget(10000, 0666 | IPC_CREAT);
    if(fork() != 0)
    {
        //roditelj
        int n;
        struct student student;
        printf("Uneti broj studenata: ");
        scanf("%d", &n);
        for(int i=0; i<n; i++)
        {
            printf("Uneti ime: ");
            scanf("%s", student.ime);
            printf("Uneti prezime: ");
            scanf("%s", student.prezime);
            printf("Uneti indeks: ");
            scanf("%d", &student.indeks);

            p.stud = student;
            msgsnd(msqid, &p, sizeof(p.stud), 0);
        }
        strcpy(student.ime, "kraj");
        strcpy(student.prezime, "kraj");
        student.indeks = -1;
        p.stud = student;

        msgsnd(msqid, &p, sizeof(p.stud), 0);
        wait(NULL);
        msgctl(msqid, IPC_RMID, 0);
    }
    else
    {
        //dete
        struct student studenti[50];
        int i=0;
        do
        {
            msgrcv(msqid, &p, sizeof(p.stud), 1, 0);
            studenti[i++] = p.stud;

        }while(strcmp(p.stud.ime, "kraj") != 0 && strcmp(p.stud.prezime, "kraj")!= 0 && p.stud.indeks != -1);
        i--;//zbog do while petlje
        for(int j=0; j<i-1; j++)
        {
            for(int k=j+1; k<i; k++)
            {
                if(studenti[j].indeks > studenti[k].indeks)
                {
                    struct student pom = studenti[j];
                    studenti[j] = studenti[k];
                    studenti[k] = pom;
                }
            }
        }
        for(int j=0; j<i; j++)
            stampaj(studenti[j]);
    }
    return 0;
}
