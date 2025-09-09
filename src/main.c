/*
 * main.c - Shell minimal 0x41sh avec allocateur mémoire custom
 * 
 * Modes d'exécution:
 * ./0x41sh --shell   : Lance le shell interactif (exit, echo)
 * ./0x41sh --test    : Lance les tests de l'allocateur mémoire
 * ./0x41sh --user nom : Affiche "Hello nom"
 */

#include "libc/libc.h"

void test_malloc() {
    printf("=== Tests malloc/free/realloc ===\n");
    
    // Test 1: malloc + free + reutilisation  
    void *ptr1 = malloc(16);
    printf("malloc(16): %p\n", ptr1);
    free(ptr1);
    printf("free(%p) OK\n", ptr1);
    
    void *ptr2 = malloc(16);
    printf("malloc(16): %p (reutilise %s)\n", ptr2, ptr1 == ptr2 ? "oui" : "non");
    
    // Test 2: realloc
    void *ptr3 = realloc(ptr2, 32);
    printf("realloc(%p, 32): %p\n", ptr2, ptr3);
    
    printf("=== Tests termines ===\n");
}


void shell() {
    char *line = (void *)0;
    size_t n = 0;
    
    while (1) {
        printf("> ");
        
        // Lire une ligne avec getline
        ssize_t len = getline(&line, &n, 0);
        if (len < 0) {
            break; // EOF ou erreur
        }
        
        // Si ligne vide, continuer
        if (len == 0) {
            continue;
        }
        
        // Supprimer le \n final (code 10)
        int i = 0;
        while (line[i] != 0) {
            if (line[i] == 10) { // \n
                line[i] = 0; // \0
                break;
            }
            i++;
        }
        
        // Si ligne vide après nettoyage, continuer
        if (line[0] == 0) {
            continue;
        }
        
        // Parser la commande (jusqu'à l'espace code 32)
        char *command = line;
        char *args = (void *)0;
        
        i = 0;
        while (line[i] != 0) {
            if (line[i] == 32) { // espace
                line[i] = 0; // terminer la commande
                args = &line[i + 1]; // arguments après l'espace
                break;
            }
            i++;
        }
        
        // Exécuter les commandes
        if (strcmp(command, "exit") == 0) {
            exit(0);
        }
        else if (strcmp(command, "echo") == 0) {
            if (args != (void *)0) {
                puts(args);
            } else {
                puts(""); // echo sans arguments
            }
        }
        else {
            puts("unknown command");
        }
    }
}

int main(int argc, char **argv, char **envp) {
    // Check if no arguments provided (only program name)
    if (argc == 1) {
        puts("Error: missing --user <username> argument");
        exit(1);
    }


    // Test malloc
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
      test_malloc();
      return 0;
    }

    // Shell interactif
    if (argc == 2 && strcmp(argv[1], "--shell") == 0) {
      shell();
      return 0;
    }



    // Check if exactly 3 arguments: program name, --user, username
    if (argc == 3) {
        // Validate first argument is --user
        if (strcmp(argv[1], "--user") == 0) {
            // Display greeting with username
            printf("Hello %s\n", argv[2]);
            return 0;
        } else {
            // Unrecognized flag
            printf("Error: unrecognized argument '%s'\n", argv[1]);
            exit(1);
        }
    }
    
    // Check if --user flag is provided but no username
    if (argc == 2 && strcmp(argv[1], "--user") == 0) {
        puts("Error: missing value for --user");
        exit(1);
    }
    
    // Check if --user flag is provided but too many arguments
    if (argc > 3) {
        if (strcmp(argv[1], "--user") == 0) {
            // Too many arguments after --user username
            puts("Error: too many arguments");
            exit(1);
        } else {
            // Unrecognized first argument
            printf("Error: unrecognized argument '%s'\n", argv[1]);
            exit(1);
        }
    }
    
    // Handle case where argc == 2 but argument is not --user
    if (argc == 2) {
        printf("Error: unrecognized argument '%s'\n", argv[1]);
        exit(1);
    }
    
    // Should never reach here
    puts("Error: invalid arguments");
    exit(1);
}