#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h> // za direktorijum struktura 
#include <sys/stat.h>

#define MAX_NAME 1024
//max duzina jedne putanje
#define MAX_FILES 10000
//max fajlova koliko moze da se sacuva

//stampa imena svih regularnih datoteka > 100KB
char paths[MAX_FILES][MAX_NAME]; // prvi fajl, drugi fajl itd
long sizes[MAX_FILES]; // velicina prvog fajla, drugog itd.
int fileCount = 0;

void processdir(char* path);

int main(int argc, char* argv[])
{
    struct stat statbuf;
    //za pribavljanje inf o datoteci

    if(argc < 2)
    {
        printf("Nema dovoljno argumenata\n");
        exit(1);
    }

    if(stat(argv[1], &statbuf) < 0)
    {
        printf("Greska pri ocitavanju putanje\n");
        return -1;
    }

    if(!S_ISDIR(statbuf.st_mode))
    {
        printf("Argument nije direktorijum\n");
        return -1;
    }

    processdir(argv[1]);

    printf("\nFajlovi veci od 100KB(sortirani po velicini):\n");
    for(int i=0; i<fileCount; i++)
    {
        printf("%ld KB - %s\n", sizes[i] / 1024, paths[i]);
    }
    return 0;
}

void processdir(char* path)
{
    DIR* dp;
    struct dirent* dirp;//za prolaz kroz direktorijum ceo
    char path1[MAX_NAME];
    struct stat statbuf;
    
    dp = opendir(path);

    if(dp == NULL)
    {
        printf("Greska pri otvaranju direktorijuma\n");
        return;
    }

    while((dirp = readdir(dp)) != NULL)
    {
        if(strcmp(dirp->d_name, ".") == 0 || strcmp(dirp->d_name, "..") == 0)
            continue;
        
        strcpy(path1, path);
        strcat(path1, "/");
        strcat(path1, dirp->d_name);

        if(stat(path1, &statbuf) < 0)
            continue;

        
            if(S_ISREG(statbuf.st_mode))
            {
                if(statbuf.st_size > 1024) //treba 100 * 1024 ali zbog velicine fajlova za probu sam namestila ovako 
                {
                    if(fileCount < MAX_FILES)
                    {
                        int i= fileCount -1;

                        //soritramo po velicini
                        //pomeramo udesno dok ne 
                        //dodjemo do manjeg faj;a

                        while(i>=0 && sizes[i] > statbuf.st_size)
                        {
                            sizes[i+1] = sizes[i];
                            strcpy(paths[i+1], paths[i]);
                            i--;
                        }
                        sizes[i+1] = statbuf.st_size;
                        strcpy(paths[i+1], path1);
                        fileCount++;
                    }
                }
            }
            else if(S_ISDIR(statbuf.st_mode))
            {
                processdir(path1);
            }
    }
    closedir(dp);
}