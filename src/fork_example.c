#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t child_a, child_b;
    
    printf("parent: PID=%d, PPID=%d\n", getpid(), getppid());
    fflush(stdout);
    
    child_a = fork();
    
    if (child_a == 0) {
        printf("child_A: PID=%d, PPID=%d\n", getpid(), getppid());
        fflush(stdout);
        sleep(2);
        exit(0);
    } else if (child_a > 0) {
        child_b = fork();
        
        if (child_b == 0) {
            printf("child_B: PID=%d, PPID=%d\n", getpid(), getppid());
            fflush(stdout);
            sleep(1);
            exit(0);
        } else if (child_b > 0) {
            int status;
            waitpid(child_a, &status, 0);
            printf("child_A завершился с кодом: %d\n", WEXITSTATUS(status));
            
            waitpid(child_b, &status, 0);
            printf("child_B завершился с кодом: %d\n", WEXITSTATUS(status));
            
            printf("parent: все потомки завершены\n");
        }
    }
    
    return 0;
}
