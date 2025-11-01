#include <stdio.h>
#include <stdlib.h>
#include <sys/sysctl.h>
#include <unistd.h>

void print_process_tree(pid_t pid) {
    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PID, pid};
    struct kinfo_proc info;
    size_t len = sizeof(info);
    
    while (pid > 1) {
        if (sysctl(mib, 4, &info, &len, NULL, 0) == 0) {
            printf("%s(%d)", info.kp_proc.p_comm, pid);
            
            pid = info.kp_eproc.e_ppid;
            if (pid > 1) {
                printf(" ← ");
            }
            
            mib[3] = pid; // Устанавливаем PID родителя для следующей итерации
            len = sizeof(info);
        } else {
            break;
        }
    }
    printf(" ← launchd(1)\n");
}

int main(int argc, char *argv[]) {
    pid_t pid;
    
    if (argc == 2) {
        pid = atoi(argv[1]);
    } else {
        pid = getpid();
    }
    
    printf("Цепочка процессов для PID %d:\n", pid);
    print_process_tree(pid);
    
    return 0;
}
