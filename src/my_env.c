/*
 * my_env.c - Affiche les variables d'environnement
 * 
 * Parcourt envp et affiche chaque variable d'environnement
 */

#include "libc/libc.h"

void print_env(char **envp) {
    while (*envp != (void *)0) {
        puts(*envp);
        envp++;
    }
}

int main(int argc, char **argv, char **envp) {
    print_env(envp);
    return 0;
}