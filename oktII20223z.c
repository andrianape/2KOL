// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include <sys/wait.h>
// #include <sys/ipc.h>
// #include <sys/msg.h>
// #include <string.h>
// #include <sys/types.h>
// #include <ctype.h>

// #define MAX 100
// struct msg
// {
//     long mtype;
//     char poruka[100];
// };

// int main(int argc, char* argv[])
// {
//     int msqid;
//     struct msg m;
//     msqid = msgget(10005, 0666 | IPC_CREAT);
//     m.mtype = 3;
//     strcpy(m.poruka, "");

//     if(fork() == 0)
//     {
//         //2
//         do
//         {
//             msgrcv(msqid, &m, 100, 1, 0);
//             printf("Proces 2, poruka je: %s, velicina: %ld\n", m.poruka, strlen(m.poruka));

//         }while(strcmp(m.poruka, "kraj") != 0);
//     }
//     if(fork() == 0)
//     {
//         //3
       
//         do
//         {
//             msgrcv(msqid, &m, 100, 2, 0);
//            for(int i=0; m.poruka[i]; i++)
//                 m.poruka[i] = toupper(m.poruka[i]);

//             printf("Proces 3: Poruka je: %s\n", m.poruka);
//         }while(strcmp(m.poruka, "kraj") != 0);

//     }
    
//         //1
//         int br;
        
//        do
//         {
//             printf("Uneti broj(1 ili 2): ");
//             scanf("%d", &br);
//             getc(stdin);//cisti kad udarimo enter
//             if(br != 1 || br!=2)
//                 break;
//             printf("Unesi poruku: ");
//             fgets(m.poruka, MAX, stdin);
//             m.poruka[strcspn(m.poruka, "\n")]=0;
//             m.mtype = br;
//             msgsnd(msqid, &m, sizeof(m.poruka), 0);
            
            
//         } while(1);
//         m.mtype = 1;
//         strcpy(m.poruka, "kraj");
//         msgsnd(msqid, &m, sizeof(m.poruka), 0);

//         m.mtype = 2;
//         strcpy(m.poruka, "kraj");
//         msgsnd(msqid, &m, sizeof(m.poruka), 0);

//         wait(NULL);
//         wait(NULL);

//         msgctl(msqid, IPC_RMID, NULL);
//         return 0;
//     return 0;
// }
// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include <sys/wait.h>
// #include <sys/ipc.h>
// #include <sys/msg.h>
// #include <string.h>
// #include <ctype.h>

// #define MAX 100

// struct msg {
//     long mtype;
//     char poruka[MAX];
// };

// int main() {
//     int msqid;
//     struct msg m;

//     msqid = msgget(10005, 0666 | IPC_CREAT);

//     pid_t p1, p2;

//     // PROCES 2
//     p1 = fork();
//     if (p1 == 0) {
//         do {
//             msgrcv(msqid, &m, sizeof(m.poruka), 1, 0);
//             if(strcmp(m.poruka, "kraj") == 0)
//                 break;
//             printf("Proces 2: %s (vel: %ld)\n", m.poruka, strlen(m.poruka));
//             fflush(stdout);
//         } while (1);
//         //exit(0);
//     }

//     // PROCES 3
//     p2 = fork();
//     if (p2 == 0) {
//         do {
//             msgrcv(msqid, &m, sizeof(m.poruka), 2, 0);
//             if (strcmp(m.poruka, "kraj") == 0)
//                 break;

//             for (int i = 0; m.poruka[i]; i++)
//                 m.poruka[i] = toupper(m.poruka[i]);

//             printf("Proces 3: %s\n", m.poruka);
//             fflush(stdout);
//         } while (1);
//        // exit(0);
//     }

//     // PROCES 1
//     int br;

//     while (1) {
//         printf("Uneti broj (1 ili 2, ostalo = kraj): ");
//         scanf("%d", &br);
//         getchar();

//         if (br != 1 && br != 2)
//             break;

//         printf("Unesi poruku: ");
//         fgets(m.poruka, MAX, stdin);
//         m.poruka[strcspn(m.poruka, "\n")] = 0;

//         m.mtype = br;
//         msgsnd(msqid, &m, sizeof(m.poruka), 0);
//     }

//     // kraj
//     strcpy(m.poruka, "kraj");

//     m.mtype = 1;
//     msgsnd(msqid, &m, sizeof(m.poruka), 0);

//     m.mtype = 2;
//     msgsnd(msqid, &m, sizeof(m.poruka), 0);

//     wait(NULL);
//     wait(NULL);

//     msgctl(msqid, IPC_RMID, NULL);

//     return 0;
// }
