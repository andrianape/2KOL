#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX 1024

void pronadjiDatoteku(char* path, char* datoteka);

int main(int argc, char* argv[])
{
    struct stat statbuf;

    if(argc < 3)
    {
        printf("Nedovoljno argumenata\n");
        return -1;
    }

    if(stat(argv[1], &statbuf) < 0 || !S_ISDIR(statbuf.st_mode))
    {
        printf("Prvi argument mora biti direktorijum\n");
        return -1;
    }
    pronadjiDatoteku(argv[1], argv[2]);
    return 0;
}

void pronadjiDatoteku(char* path, char* datoteka)
{
    DIR* dp;
    struct dirent* dirp;
    struct stat statbuf;
    char punaPutanja[MAX];

    dp = opendir(path);
    if(dp == NULL)
        return;

    while((dirp = readdir(dp)) != NULL)
    {
        if(strcmp(dirp->d_name, ".")==0 || strcmp(dirp->d_name, "..")==0)
            continue;

        strcpy(punaPutanja, path);
        strcat(punaPutanja, "/");
        strcat(punaPutanja, dirp->d_name);

        if(stat(punaPutanja, &statbuf) < 0)
            continue;

        //ako je dir, onda rekurzija
        if(S_ISDIR(statbuf.st_mode))
        {
            pronadjiDatoteku(punaPutanja, datoteka);
        }
        //ako je fajl provera imena
        else if(S_ISREG(statbuf.st_mode))
        {
            if(strcmp(dirp->d_name, datoteka) == 0)
            {
                printf("Pogodak:\n");
                printf("Putanja je: %s\n", punaPutanja);
                printf("Velicina je: %ld bajtova\n", statbuf.st_size);
            }
        }
    }
    closedir(dp);
}