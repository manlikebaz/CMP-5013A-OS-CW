#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH 4096

int is_user_executable(const char *path)
{
    struct stat info;

    if (stat(path, &info) != 0) {
        return 0;
    }

    if (!S_ISREG(info.st_mode)) {
        return 0;
    }

    if (info.st_mode & S_IXUSR) {
        return 1;
    }

    return 0;
}

void list_directory(const char *dirname)
{
    DIR *dir;
    struct dirent *entry;
    char fullpath[MAX_PATH];

    dir = opendir(dirname);
    if (dir == NULL) {
        perror(dirname);
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        snprintf(fullpath, sizeof(fullpath), "%s/%s", dirname, entry->d_name);

        if (is_user_executable(fullpath)) {
            printf("%s\n", fullpath);
        }
    }

    closedir(dir);
}

void list_path_list(char *arg)
{
    char *dirname;

    dirname = strtok(arg, ":");

    while (dirname != NULL) {
        list_directory(dirname);
        dirname = strtok(NULL, ":");
    }
}

int main(int argc, char *argv[])
{
    int i;

    if (argc == 1) {
        list_directory(".");
        return 0;
    }

    for (i = 1; i < argc; i++) {
        list_path_list(argv[i]);
    }

    return 0;
}
