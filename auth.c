#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <direct.h>
#include "auth.h"

#define FILENAME "users.txt"
#define KEY 'X' // XOR key for simple encryption
#define MAX_ATTEMPTS 3
#define MAX_CMD_LEN 256

void getMaskedPassword(char *password, int maxLen) {
    int index = 0;
    char ch;
    while ((ch = getch()) != '\r' && index < maxLen - 1) {
        if (ch == '\b' && index > 0) {
            printf("\b \b");
            index--;
        } else if (ch != '\b') {
            password[index++] = ch;
            printf("*");
        }
    }
    password[index] = '\0';
    printf("\n");
}

void encrypt(const char *password, char *output, char key) {
    int i;
    for (i = 0; password[i] != '\0'; i++) {
        output[i] = password[i] ^ key;
    }
    output[i] = '\0';
}

int userExists(const char *username) {
    FILE *file = fopen(FILENAME, "r");
    if (!file) return 0;

    char line[100];
    while (fgets(line, sizeof(line), file)) {
        char fileUser[50];
        sscanf(line, "%[^:]:", fileUser);
        if (strcmp(fileUser, username) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

int verifyPassword(const char *username, const char *password) {
    FILE *file = fopen(FILENAME, "r");
    if (!file) return 0;

    char line[100];
    char encInput[100];
    encrypt(password, encInput, KEY);

    while (fgets(line, sizeof(line), file)) {
        char fileUser[50], filePass[100];
        sscanf(line, "%[^:]:%s", fileUser, filePass);
        if (strcmp(fileUser, username) == 0 && strcmp(filePass, encInput) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

void updatePassword(const char *username, const char *encrypted) {
    FILE *file = fopen(FILENAME, "r");
    FILE *temp = fopen("temp.txt", "w");

    char line[100];
    while (fgets(line, sizeof(line), file)) {
        char fileUser[50], filePass[100];
        sscanf(line, "%[^:]:%s", fileUser, filePass);
        if (strcmp(fileUser, username) == 0) {
            fprintf(temp, "%s:%s\n", username, encrypted);
        } else {
            fprintf(temp, "%s", line);
        }
    }

    fclose(file);
    fclose(temp);

    remove(FILENAME);
    rename("temp.txt", FILENAME);
}

void forgotPassword() {
    char username[50], newPassword[50], encrypted[100];
    printf("Enter your username: ");
    scanf("%s", username);

    if (!userExists(username)) {
        printf("Username not found.\n");
        return;
    }

    printf("Enter new password: ");
    getMaskedPassword(newPassword, 50);
    encrypt(newPassword, encrypted, KEY);
    updatePassword(username, encrypted);
    printf("Password reset successfully.\n");
}

void registerUser() {
    char username[50], password[50], encrypted[100];

    printf("Enter new username: ");
    scanf("%s", username);

    if (userExists(username)) {
        printf("Username already exists. Try another.\n");
        return;
    }

    printf("Enter new password: ");
    getMaskedPassword(password, 50);
    encrypt(password, encrypted, KEY);

    FILE *file = fopen(FILENAME, "a");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    fprintf(file, "%s:%s\n", username, encrypted);
    fclose(file);

    printf("User registered successfully!\n");
}

void startShell() {
    char command[MAX_CMD_LEN];
    char cwd[1024];
    printf("Welcome to you secure terminal !!\n");
    while (1) {
        _getcwd(cwd, sizeof(cwd));
        printf("%s> ", cwd);

        fgets(command, MAX_CMD_LEN, stdin);
        command[strcspn(command, "\n")] = '\0'; // remove newline

        if (strcmp(command, "exit") == 0) break;

        if (strncmp(command, "cd ", 3) == 0) {
            char *path = command + 3;
            if (chdir(path) != 0) {
                perror("cd failed");
            }
        } else if (strcmp(command, "cd") == 0) {
            printf("%s\n", cwd); // show current dir
        } else {
            system(command);
        }
    }
}

void login() {
    char username[50], password[50];
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        getMaskedPassword(password, 50);

        if (verifyPassword(username, password)) {
            printf("Login successful!\n");
            getchar(); // clear input buffer
            startShell();
            return;
        } else {
            printf("Invalid credentials. Try again.\n");
            attempts++;
        }
    }
    printf("Too many failed attempts.\n");
}
