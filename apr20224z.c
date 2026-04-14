#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

#define MAX_NAME 1024
//velicina putanje

int main(int argc, char* argv[])
{
    DIR *dp1, *dp2;
    struct dirent *dirp1, *dirp2;
    struct stat statbuf1, statbuf2;
    char path1[MAX_NAME], path2[MAX_NAME];

    if(argc < 3)
    {
        printf("Nedovoljan broj argumenata\n");
        exit(1);
    }

    dp1 = opendir(argv[1]);
    if(dp1 == NULL)
    {
        printf("Greska pri otvaranju direktorijuma\n");
        return -1;
    }

    while((dirp1 = readdir(dp1)) != NULL)
    {
        if(strcmp(dirp1->d_name, ".") == 0 || strcmp(dirp1->d_name, "..")==0)
            continue;

        strcpy(path1, argv[1]);
        strcat(path1, "/");
        strcat(path1, dirp1->d_name);

        stat(path1, &statbuf1);
        
        if(S_ISREG(statbuf1.st_mode))
        {
            //ovde sad za svaki fajl iz prvog dir
            //poredimo sa svakim fajlom iz drugog dir
            dp2 = opendir(argv[2]);

            while((dirp2 = readdir(dp2)) != NULL)
            {
                if(strcmp(dirp2->d_name, ".") == 0 || strcmp(dirp2->d_name, "..")==0)
                    continue;

                    if(strcmp(dirp1->d_name, dirp2->d_name) == 0)
                    {
                        strcpy(path2, argv[2]);
                        strcat(path2, "/");
                        strcat(path2, dirp2->d_name);

                        stat(path2, &statbuf2);

                        if(statbuf1.st_size == statbuf2.st_size)
                        {
                            printf("%s\n", dirp1->d_name);
                        }
                    }
            }
            closedir(dp2);
        }
    }
    closedir(dp1);
    return 0;
}