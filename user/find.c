#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"

void
findFNameInPath(char* path, char* filename, char*** precord_ptr) {
    // get path's file name
    char *ptr = path + strlen(path) - 1;
    while (*ptr != '/' && ptr != path) {
        ptr = ptr - 1;
    }
    if (ptr != path) {
        ptr = ptr + 1;
    }
    // find FName
    if (!strcmp(ptr, filename)) {
        // if record, save path
        if (precord_ptr) {
            char *copy = malloc(strlen(path));
            if (copy) {
                strcpy(copy, path);
                *(*precord_ptr)++ = copy;
            }
        } else {
            // else just print
            printf("%s\n", path);
        }
    }
}

void
find(char* path, char* filename, char*** precord_ptr) {
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(path, O_RDONLY)) < 0){
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }

    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return;
    }
    
    switch(st.type){
    case T_DEVICE:
    case T_FILE:
        // compare the file's name with filename
        findFNameInPath(path, filename, precord_ptr);
        break;
    case T_DIR:
        if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
            printf("find: path too long\n");
            break;
        }
        strcpy(buf, path);
        p = buf+strlen(buf);
        *p++ = '/';
        while(read(fd, &de, sizeof(de)) == sizeof(de)){
            if(de.inum == 0)
                continue;
            char * name = de.name;
            memmove(p, name, DIRSIZ);
            p[DIRSIZ] = 0;
            if(stat(buf, &st) < 0){
                printf("find: cannot stat %s\n", buf);
                continue;
            }
            if (st.type == T_FILE) {
                // compare
                findFNameInPath(buf, filename, precord_ptr);
            }
            if (st.type == T_DIR) {
                // recursion to find (if not . or ..)
                if (!strcmp(name, ".") || !strcmp(name, "..")) {
                    continue;
                }
                find(buf, filename, precord_ptr);
            }
        }
        break;
    }
    close(fd);
}

int
main(int argc, char* argv[]) {
    switch (argc) {
    case 1:
        printf("usage: find [dir] <filename>\n");
        exit(1);
    case 2:
        find(".", argv[1], 0);
        break;
    default:
    {
        int flag = 0;
        char *exec_args[MAXARG];
        char ** record_ptr = exec_args;
        // check whether use -exec
        for (int i = 1; i < argc; i++) {
            if (!strcmp("-exec", argv[i])) {
                // do exec mod
                flag = i - 1;
                continue;
            }
            // add exec args
            if (flag) {
                *record_ptr++ = argv[i];
            }
        }
        // find in all the pathes
        for (int i = 1; i < argc - 1; i++) {
            if (!flag) {
                find(argv[i], argv[argc - 1], 0);
            } else if (i < flag) {
                // do exec mod
                find(argv[i], argv[flag], &record_ptr);
            } else {
                if (i == 1) {
                    find(".", argv[flag], &record_ptr);
                }
                // handle -exec command
                if (fork() == 0) {
                    *record_ptr = 0;
                    exec(exec_args[0], exec_args);
                    exit(1);
                } else {
                    wait(0);
                }
                // char ** ptr = exec_args;
                // while(ptr != record_ptr) {
                //     printf("%s\n", *ptr);
                //     ptr = ptr + 1;
                // }
                break;
            }
        }
    }   
    }

    return 0;
}