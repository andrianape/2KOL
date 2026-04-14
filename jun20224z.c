#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <string.h>
#define MAX_NAME 1024

void processdir(char* path, int level);

int main(int argc, char* argv[])
{
    struct stat statbuf;

    if(argc < 2)
    {
        printf("Nedovoljno argumenata\n");
        exit(1);
    }

    if(stat(argv[1], &statbuf) < 0)
    {
        printf("Greska pri putanji\n");
        return -1;
    }

    if(!S_ISDIR(statbuf.st_mode))
    {
        printf("Nije direktorijum");
        return -1;
    }
    processdir(argv[1], 1);
    return 0;
}

void processdir(char* path, int level)
{
    DIR* dp;
    struct dirent *dirp;
    struct stat statbuf;
    char path1[MAX_NAME];

    dp = opendir(path);
    if(dp == NULL)
    {
        printf("Greska pri otvaranju\n");
        return;
    }
    while((dirp = readdir(dp)) != NULL)
    {
        if(strcmp(dirp->d_name, ".") == 0 || strcmp(dirp->d_name, "..")==0)
            continue;

        strcpy(path1, path);
        strcat(path1, "/");
        strcat(path1, dirp->d_name);

        if(stat(path1, &statbuf) < 0)
            continue;

        //ako je fajl
        if(S_ISREG(statbuf.st_mode))
        {
            //sadrzi log i veca od 15KB
            if(strstr(dirp->d_name, "log") != NULL &&
            statbuf.st_size > 2 * 1024) //treba 15 * 1024
            {
                if(fork() == 0)
                {
                    printf("Brisem: %s\n", path1);
                    execlp("rm", "rm", path1, NULL);
                }
                else
                {
                    wait(NULL);
                }
            }
        }
        else if (S_ISDIR(statbuf.st_mode) && level < 3)
        {
            processdir(path1, level +1);
        }

    }
    closedir(dp);
}