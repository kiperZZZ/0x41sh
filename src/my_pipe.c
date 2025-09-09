/*
 * my_pipe.c - Redirection par pipe entre deux commandes
 * 
 * Usage: ./my_pipe <cmd1> [args1...] -- <cmd2> [args2...]
 * Exemple: ./my_pipe /bin/ls -l /dev -- /bin/grep tty
 */

#include "libc/libc.h"

int find_separator(int argc, char **argv) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--") == 0) {
            return i;
        }
    }
    return -1;
}

void my_pipe_exec(int argc, char **argv, char **envp) {
    if (argc < 4) {
        puts("Usage: my_pipe <cmd1> [args1...] -- <cmd2> [args2...]");
        return;
    }
    
    // Trouver le séparateur "--"
    int sep_pos = find_separator(argc, argv);
    if (sep_pos == -1) {
        puts("Error: missing '--' separator");
        return;
    }
    
    // Créer le pipe
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        puts("Error: pipe failed");
        return;
    }
    
    // Fork pour le premier processus
    int pid1 = fork();
    if (pid1 == 0) {
        // Processus enfant 1: exécuter cmd1
        // Rediriger stdout vers le pipe
        dup2(pipefd[1], 1);
        
        // Fermer les descripteurs inutiles
        close(pipefd[0]);
        close(pipefd[1]);
        
        // Préparer argv pour cmd1 (de 1 à sep_pos-1)
        argv[sep_pos] = (void *)0; // Terminer la liste
        execve(argv[1], argv + 1, envp);
        
        puts("Error: execve cmd1 failed");
        exit(1);
    }
    else if (pid1 > 0) {
        // Fork pour le second processus
        int pid2 = fork();
        if (pid2 == 0) {
            // Processus enfant 2: exécuter cmd2
            // Rediriger stdin depuis le pipe
            dup2(pipefd[0], 0);
            
            // Fermer les descripteurs inutiles
            close(pipefd[0]);
            close(pipefd[1]);
            
            // Préparer argv pour cmd2 (de sep_pos+1 à fin)
            execve(argv[sep_pos + 1], argv + sep_pos + 1, envp);
            
            puts("Error: execve cmd2 failed");
            exit(1);
        }
        else if (pid2 > 0) {
            // Processus parent: fermer le pipe et attendre
            close(pipefd[0]);
            close(pipefd[1]);
            
            int status1, status2;
            waitpid(pid1, &status1, 0);
            waitpid(pid2, &status2, 0);
            
            printf("Commands completed\n");
        }
        else {
            puts("Error: fork cmd2 failed");
        }
    }
    else {
        puts("Error: fork cmd1 failed");
    }
}

int main(int argc, char **argv, char **envp) {
    my_pipe_exec(argc, argv, envp);
    return 0;
}