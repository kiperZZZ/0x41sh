/*
 * my_exec.c - Exécuteur de programmes avec fork/exec/wait
 * 
 * Prend n'importe quel programme et arguments en paramètre
 * Usage: ./my_exec /bin/ls -l /dev
 */

#include "libc/libc.h"

void my_exec(int argc, char **argv, char **envp) {
    if (argc < 2) {
        puts("Usage: my_exec <program> [args...]");
        return;
    }
    
    // Le programme est argv[1]
    char *program = argv[1];
    
    // Afficher les informations
    printf("Program name: %s\n", program);
    printf("Nb args: %d\n", argc - 2);
    printf("PID: %d\n", getpid());
    
    // Créer un processus enfant
    int child_pid = fork();
    
    if (child_pid == 0) {
        // Processus enfant: exécuter le programme
        execve(program, argv + 1, envp);
        // Si on arrive ici, execve a échoué
        printf("Echec execve\n");
        exit(1);
    }
    else if (child_pid > 0) {
        // Processus parent: afficher PID enfant et attendre
        printf("Child PID: %d\n", child_pid);
        
        int status;
        int waited_pid = waitpid(child_pid, &status, 0);
        
        if (waited_pid > 0) {
            printf("Program terminated.\n");
            
            // Vérifier le statut de sortie
            if ((status & 127) == 0) {
                // Sortie normale
                printf("Status: OK\n");
            }
            else if ((status & 127) == 11) {
                // SIGSEGV
                printf("Status: Segmentation fault\n");
            }
            else {
                printf("Status: Signal %d\n", status & 127);
            }
        }
        else {
            printf("Erreur waitpid\n");
        }
    }
    else {
        printf("Erreur fork\n");
    }
}

int main(int argc, char **argv, char **envp) {
    my_exec(argc, argv, envp);
    return 0;
}