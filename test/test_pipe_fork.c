#include<unistd.h>
#include <fcntl.h>
#include <stdio.h>
int main (void) {
    int pipefd[2];
    char buffer[100];
   
    pipe(pipefd);
    pid_t id = fork();
    if (id == 0) {
        // 子プロセスの処理
        close(pipefd[1]);
        read(pipefd[0], buffer, sizeof(buffer));  // 筒から読み取り
        printf("%s\n", buffer);
        close(pipefd[0]);
    } else if (id > 0) {
        // 親プロセスの処理 
        close(pipefd[0]);
        write(pipefd[1], "hello", 6);    // 筒に書き込み
        close(pipefd[1]);
    } else if (id == -1){
        printf("fork err\n");
    }
}
