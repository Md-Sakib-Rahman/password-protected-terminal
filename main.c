#include <stdio.h>
#include <stdlib.h>
#include "auth.h"
#include <ctype.h>
int main() {
    int choice;
    while (1) {
        printf("\n=== Password Protected Terminal ===\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Forgot Password\n");
        printf("4. Exit\n");
        printf("Select option: ");
        scanf("%d", &choice);
        getchar(); 

        if(choice > 4){
            printf("Invalid choice.\n");
        }else{
            switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                login();
                break;
            case 3:
                forgotPassword();
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
        }
        
    }
    return 0;
}
