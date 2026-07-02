#include<unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
int main (void) {
    int pipefd[2];
    char buffer[100];
   
    pipe(pipefd);

    pid_t   id1;
    pid_t   id2;

    id1 = fork();
    if (id1 == -1){
        printf("id1 err\n");
    }else if (id1 == 0){//write
        size_t rt;

        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        rt = write(pipefd[1], "hello", 5);    // 筒に書き込み
        printf("id1:%i, rt:%zu, pipefd[1]:%i, buf:%s\n",
                id1, rt, pipefd[1], buffer);//表示されない
        close(pipefd[1]);
        exit(0);   
    }
    id2 = fork();
    if (id2 == -1){
        printf("id2 err\n");
    }else if (id2 == 0) {//read
        // 子プロセスの処理 
        ssize_t n;

        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);//pipefd[0]と0がおなじfdを指す。
        while ((n = read(pipefd[0], buffer, sizeof(buffer)-1)) > 0)
        {
            fprintf(stderr, "read bytes = %ld\n", n);
            for (int i = 0; i < n; i++)
                fprintf(stderr, "[%c]", (unsigned char)buffer[i]);
            fprintf(stderr, "\n");
        }
        close(pipefd[0]);
        exit(0);
    }

    // 親プロセスの処理 
    close(pipefd[0]);
    close(pipefd[1]);
    wait(NULL);
    wait(NULL);
}
