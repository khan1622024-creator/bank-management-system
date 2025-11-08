#include<stdio.h>
#include<string.h>
const char* FILE_NAME = "file.dat";

typedef struct{
    int acc_no;
    char  name[30];
    float balance;
}Account;
void create_account();
void Deposit_money();
void withdraw_money();
void Check_account();

int main(){
    int option;
    while(1){
        printf("\n\nWelcome to bank");
        printf("\n1. Create account");
        printf("\n2. Deposit money");
        printf("\n3. Withdraw money");
        printf("\n4. Check account");
        printf("\n5. Exit");
        printf("\nEnter your option: ");
        scanf("%d", &option);
        switch(option){
            case 1:
            create_account();
            break;
            case 2:
            Deposit_money();
            break;
            case 3:
            withdraw_money();
            break;
            case 4:
            Check_account();
            break;
            case 5:
            printf("\nThanks for visiting.");
            return 0;
            break;
            default:
            printf("\nInvalid option");
            break;

        }
    }
    return 0;
}
void create_account(){
    FILE *file = fopen(FILE_NAME, "ab+");
    if(file == NULL){
        printf("\nUnable to open file");
        return ;
    }
    Account acc;
    char c;
    do{
        c = getchar();
    }
    while(c != '\n' && c != EOF);
    printf("\nEnter your name: ");
    fgets(acc.name, sizeof(acc.name), stdin);
    int ind = strcspn(acc.name, "\n");
    acc.name[ind] = '\0';
    printf("\nEnter your account no: ");
    scanf("%d", &acc.acc_no);
    acc.balance = 0;
    fwrite(&acc, sizeof(acc), 1, file);
    fclose(file);
    printf("\nAccount created successfully. ");
}
void Deposit_money(){
    FILE *file = fopen(FILE_NAME, "rb+");
    if(file == NULL){
        printf("\nUnable to open file");
        return ;
    }
    Account accd;
    int acc_no;
    float money;
    printf("\nEnter your account number: ");
    scanf("%d", &acc_no);
    printf("\nEnter your amount: ");
    scanf("%f", &money);
    while(fread(&accd, sizeof(accd), 1, file)){
        if(accd.acc_no == acc_no){
            accd.balance += money;
            fseek(file, -sizeof(accd), SEEK_CUR);
            fwrite(&accd, sizeof(accd), 1, file);
            fclose(file);
            printf("\nSuccessfully deposited RS.%.2f and new balance is Rs.%.2f. ", money, accd.balance);
            return;
        }
    }
    fclose(file);
    printf("\nAccount number %d not found in records. ", acc_no);
}
void withdraw_money(){
    FILE *file = fopen(FILE_NAME, "rb+");
    if(file == NULL){
        printf("\nUnable to open file");
        return ;
    }
    Account accw;
    int acc_no;
    float money;
    printf("\nEnter your account number : ");
    scanf("%d", &acc_no);
    printf("\nEnter your amount: ");
    scanf("%f", &money);
    while(fread(&accw, sizeof(accw), 1, file)){
        if(accw.acc_no == acc_no){
            if(accw.balance > money){
                accw.balance -= money;
                fseek(file, -sizeof(accw), SEEK_CUR);
                fwrite(&accw, sizeof(accw), 1, file);
                fclose(file);
                printf("\nSuccessfully withdrawn Rs.%.2f and current balance is Rs.%.2f. ", money,  accw.balance);
            }
        }

    }
    fclose(file);
    printf("\nInvalid %d saccount number. ", acc_no);
    

}
void Check_account(){
    FILE *file = fopen(FILE_NAME, "rb");
    if(file == NULL){
        printf("\nUnable to open file");
        return ;
    }
    Account accread;
    int acc_no;
    printf("\nEnter your account no: ");
    scanf("%d", &acc_no);
    while(fread(&accread, sizeof(accread), 1, file)){
        if(accread.acc_no == acc_no){
            printf("\nYour current account balance is %.2f. ", accread.balance);
            fclose(file);
            return;
        }
    }
    fclose(file);
    printf("\nAccount number %d not found. ", acc_no);
}