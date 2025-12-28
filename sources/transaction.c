#include "../header.h"
int confirm_transaction_save() {
    char choice[50];
    
    while(1) {
        printf(YELLOW "\nconfirm transaction and save? (yes/no): " RESET);
        scanf(" %49s", choice);
        int c;
        while ((c = getchar()) != '\n' && c != EOF); 
        if (strcmp(choice, "yes") == 0 || strcmp(choice, "Yes") == 0) {
            savechanges();
            return 1; 
        } else if(strcmp(choice, "no") == 0 || strcmp(choice, "No") == 0){
            printf(RED "Transaction cancelled\n" RESET);
            accountCount = 0; 
            loadaccounts(); 
            return 0; 
        }
        else {
            printf(RED "INVALID CHOICE. Please type 'yes' or 'no'\n" RESET);
        }
    }
}
void reset_daily_limits() {
    time_t t = time(NULL);
    struct tm now = *localtime(&t);
    int today_day = now.tm_mday;
    int today_month = now.tm_mon + 1;
    int today_year = now.tm_year + 1900;
    int reset_count = 0;
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].last_trans_date.day != today_day ||
            accounts[i].last_trans_date.month != today_month ||
            accounts[i].last_trans_date.year != today_year) {
            accounts[i].daily_withdrawal = 0.0;
            accounts[i].last_trans_date.day = today_day;
            accounts[i].last_trans_date.month = today_month;
            accounts[i].last_trans_date.year = today_year;

            reset_count++;
        }
    }

    if (reset_count > 0) {

        savechanges(); 
        printf(GREEN "Updated date & limit for %d accounts.\n" RESET, reset_count);
    } else {
        printf(GREEN "All accounts are already up to date.\n" RESET);
    }
}

void withdraw(){
    char userid[20];
    double amount;
    int index = -1; 
    reset_daily_limits();
    printf(BLUE "\nWithdraw\n" RESET);
    printf(YELLOW "enter account number: " RESET);
    scanf("%19s", userid);
    
    index = accountexists(userid);
    if(index == -1){
        printf(RED "account not found\n" RESET);
        return ;
    }
    if(strcmp(accounts[index].status, "inactive") == 0){
        printf(RED "you can not withdraw from an inactive account\n" RESET);
        return ;
    }
    
    printf(YELLOW "enter amount: " RESET);
    if(scanf("%lf", &amount) != 1){
        printf(RED "This is a very large number (invalid)\n" RESET);
        return ;
    }
    
    if(amount < 0){
        printf(RED "you cannot withdraw a negative number\n" RESET);
        return;
    }
    
    if(amount > TRANS_LIMIT){
        printf(RED "you can not exceed %.0f per single transaction\n" RESET, TRANS_LIMIT);
        return ; 
    }
    

    if(accounts[index].daily_withdrawal + amount > DAILY_LIMIT){
        printf(RED "you exceeded the daily limit of %.0f\n" RESET, DAILY_LIMIT);
        return ;
    }
    
    if(amount > accounts[index].balance){
        printf(RED "insufficient balance\n" RESET);
        return ;
    }

    

    accounts[index].balance = accounts[index].balance - amount;

    accounts[index].daily_withdrawal = accounts[index].daily_withdrawal + amount;
    
    time_t t = time(NULL);
    struct tm now = *localtime(&t);
    accounts[index].last_trans_date.day = now.tm_mday;      
    accounts[index].last_trans_date.month = now.tm_mon + 1; 
    accounts[index].last_trans_date.year = now.tm_year + 1900;
    
    if(confirm_transaction_save()) {
      
        savetransaction(userid, "Withdraw", amount);
       
        printf(GREEN "transaction successful the new balance: %.2f $\n" RESET, accounts[index].balance);
    }
}

//feature 11 deposit
void deposit(){
    char id[20];
    double amount;
    int index = -1;
    printf(BLUE "\nDeposit\n" RESET);
 
    printf(YELLOW "enter account number: " RESET);
    scanf("%19s", id);

    index = accountexists(id);
 
    if(index == -1){
        printf(RED "account not found\n" RESET);
        return ;
    }
    if(strcmp(accounts[index].status, "inactive") == 0){
        printf(RED "can not deposit in an inactive account \n" RESET);
        return ;
    }
    printf(YELLOW "enter amount: " RESET);
    scanf("%lf", &amount);
    if(amount > TRANS_LIMIT){
        printf(RED "ERROR: max limit is %.0f $ per transaction.\n" RESET, TRANS_LIMIT);
        return ; 
    }
    if(amount < 0){
        printf(RED "you cannot deposit a negative number\n");
        return;
    }
    accounts[index].balance = accounts[index].balance + amount;
    
    if(confirm_transaction_save()) {
        savetransaction(id, "Deposit", amount); 
        printf(GREEN "transaction successful. The new balance: %.2f $\n" RESET, accounts[index].balance);
    }
}

void transfer(){
    char sender_id[20], receiver_id[20];
    double amount;
    int sender_idx = -1, receiver_idx = -1;
    printf(BLUE "\nTransfer\n" RESET);
    printf(YELLOW "enter sender account number: " RESET);
    scanf("%19s", sender_id);
    printf(YELLOW "enter receiver account number: " RESET);
    scanf("%19s", receiver_id);
    sender_idx = accountexists(sender_id);
    if(sender_idx == -1 || receiver_idx == -1){
        printf(RED "one or both accounts not found.\n" RESET);
        return ;
    }
    if(strcmp(accounts[sender_idx].status, "inactive") == 0 || 
       strcmp(accounts[receiver_idx].status, "inactive") == 0){
        printf(RED "warning: cannot transfer. one or both accounts are inactive.\n" RESET);
        return ;
    }
    //intake transfer amount 
    printf(YELLOW "enter amount to transfer: " RESET);
    scanf("%lf", &amount);
    //make sure that the sender has that type of money 
    if(accounts[sender_idx].balance < amount){
        printf(RED "sender has insufficient funds.\n" RESET);
        return ;
    }
    if(amount < 0){
        printf(RED "you cannot transfer a negative number.\n");
        return ;
    }
    accounts[sender_idx].balance -= amount;
    accounts[receiver_idx].balance += amount;
    
    if(confirm_transaction_save()) {
        savetransaction(sender_id, "Transfer Sent", amount);
        savetransaction(receiver_id, "Transfer Received", amount);
        printf(GREEN "transfer successful!\n" RESET);
    }
}

void report(){
    char id[20];
    char history[100][100];
    int transamount = 0;
    printf(BLUE "\nAccount Report\n" RESET);
    printf(YELLOW "enter account number: " RESET);
    scanf("%19s", id);
    int index = accountexists(id);
    if(index == -1){
        printf(RED "account not found.\n" RESET);
        return ; 
    }
    char filename[50]; 
    sprintf(filename, "data/%s.txt", id);
    FILE *fp = fopen(filename, "r");

    if(fp == NULL){
        printf(RED "no transactions found for this account\n" RESET);
        return ; 
    }
    while(fgets(history[transamount], 100, fp) != NULL){
        transamount++; 
        if(transamount >= 100) break; 
    }
    fclose(fp);
    printf(CYAN "\nLast 5 Transactions for %s\n" RESET, accounts[index].name);
    int start = transamount - 5;
    if(start < 0) start = 0; 
    for(int i = start; i < transamount; i++){
        printf("%s", history[i]);
    }
}