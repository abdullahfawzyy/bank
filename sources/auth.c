#include "../header.h" 

int login(){
    FILE *fp = fopen("data/users.txt", "r"); 
    if(fp == NULL){
        printf(RED "Error: users database file not found\n" RESET);
        return 0; 
    }

    char fileuser[50], filepass[50];
    char userinput[50], passinput[50];
    int found = 0; 
    printf(BLUE   "\nCIB LOGIN\n" RESET);
    printf(GREEN  "Welcome to the Commercial International Bank\n" RESET);
    printf(YELLOW "Username: " RESET);
    if (fgets(userinput, sizeof(userinput), stdin) != NULL) {
        userinput[strcspn(userinput, "\n")] = 0;
    }
    printf(YELLOW "Password: " RESET);
    if (fgets(passinput, sizeof(passinput), stdin) != NULL) {
        passinput[strcspn(passinput, "\n")] = 0;
    }
    while(fscanf(fp, "%49s %49s", fileuser, filepass) == 2){
        if(strcmp(userinput, fileuser) == 0 && strcmp(passinput, filepass) == 0){
            found = 1; 
            break; 
        }
    }
    fclose(fp); 
    return found; 
}