#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <sys/wait.h>

#define brFajlova 1000
#define velicinaPutanje 1024

char paths[brFajlova][velicinaPutanje];
long sizes[brFajlova]; //velicina svakog fajla
int count = 0;

void processdir(char* path);
void zamena(int i, int j);

int main(int argc, char* argv[])
{
    struct stat st;
    if(argc < 2)
    {
        printf("Nedovoljno argumenata\n");
        return -1;
    }

    if(stat(argv[1], &st) <0 || !S_ISDIR(st.st_mode))
    {
        printf("Nije direktorijum\n");
        return -1;
    }

    processdir(argv[1]);
    //soritramo od najvece velicine do najmanje
    for(int i=0; i<count-1; i++)
        for(int j=i+1; j<count; j++)
            if(sizes[i] < sizes[j])
                zamena(i,j);
    
    //brisemo 5 najvecih
    int limit = (count < 5) ? count : 5;

    for(int i=0; i<limit; i++)
    {
        printf("Brisem: %s\n", paths[i]);
        if(fork() == 0)
        {
            execlp("rm", "rm", paths[i], NULL);
        }
        else
        {
            wait(NULL);
        }
    }
    return 0;

}

void processdir(char* path)
{
    DIR* dp;
    struct dirent* dirp;
    struct stat st;
    char fullName[velicinaPutanje];

    dp = opendir(path);
    if(dp == NULL)
        return;

    while((dirp = readdir(dp)) != NULL)
    {
        if(strcmp(dirp->d_name, ".") == 0 || strcmp(dirp->d_name, "..")==0)
            continue;

        strcpy(fullName, path);
        strcat(fullName, "/");
        strcat(fullName, dirp->d_name);

        if(stat(fullName, &st) < 0)
            continue;

        if(S_ISREG(st.st_mode))
        {
            strcpy(paths[count], fullName);
            sizes[count] = st.st_size;
            count++;
        }
    }
    closedir(dp);
}

void zamena(int i, int j)
{
    long tsize = sizes[i];
    sizes[i] = sizes[j];
    sizes[j] = tsize;

    char tpath[velicinaPutanje];
    strcpy(tpath, paths[i]);
    strcpy(paths[i], paths[j]);
    strcpy(paths[j], tpath);
}