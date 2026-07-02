#include<unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>


int main (int argc, char **argv, char **envp) {
    pid_t   id_read, id_write;
    int     pipefd[2];
    char *arg_write[] = {"ls", "-l", NULL};
    char *arg_read [] = {"wc", "-l", NULL}; 
    int   infilefd, outfilefd;

    pipe(pipefd);

    id_write = fork();
    if (id_write == -1){
        perror("id_write");
        exit(EXIT_FAILURE);
    }else if (id_write == 0){
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        infilefd = open("infile", O_RDONLY);
        if (infilefd == -1){
            perror("open_infile");
            exit(EXIT_FAILURE);
        }
        dup2(infilefd, STDIN_FILENO);
        close(infilefd);
        if (execve("/usr/bin/ls", arg_write, envp) == -1)
            exit(EXIT_FAILURE);
        
        exit(0);
    }
    id_read = fork();
    if (id_read == -1){
        perror("id_read");
        exit(EXIT_FAILURE);
    }else if (id_read == 0){
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        outfilefd = open("outfile", O_CREAT | O_WRONLY | O_TRUNC, 0644);
        if (outfilefd == -1){
            perror("open_outfile");
            exit(EXIT_FAILURE);
        }
        dup2(outfilefd, STDOUT_FILENO);
        close(outfilefd);
        close(pipefd[0]);
        if (execve("/usr/bin/wc", arg_read, envp) == -1)
            exit(EXIT_FAILURE);
        exit(0);
    }
    close(pipefd[0]);
    close(pipefd[1]);
    wait(NULL);
    wait(NULL);
    return 0;
}
