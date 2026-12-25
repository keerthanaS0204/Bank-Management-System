
#include <stdio.h>
#include <stdlib.h>

struct Account
{
    int accountNumber;
    char name[50];
    float balance;
};

// Check whether account exists
int accountExists(int accNo)
{
    FILE *fp;
    struct Account a;

    fp = fopen("bank.dat", "rb");

    if(fp == NULL)
        return 0;

    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accountNumber == accNo)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// 1. Create Account
void createAccount()
{
    FILE *fp;
    struct Account a;

    printf("\nEnter Account Number: ");
    scanf("%d", &a.accountNumber);

    if(accountExists(a.accountNumber))
    {
        printf("Account already exists!\n");
        return;
    }

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    if(a.balance < 0)
    {
        printf("Invalid balance!\n");
        return;
    }

    fp = fopen("bank.dat", "ab");

    if(fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("Account created successfully!\n");
}

// 2. Deposit Money
void depositMoney()
{
    FILE *fp;
    struct Account a;
    int accNo, found = 0;
    float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    if(amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    fp = fopen("bank.dat", "rb+");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accountNumber == accNo)
        {
            a.balance += amount;

            fseek(fp, -(long)sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if(found)
        printf("Money deposited successfully!\n");
    else
        printf("Account not found!\n");
}

// 3. Withdraw Money
void withdrawMoney()
{
    FILE *fp;
    struct Account a;
    int accNo, found = 0;
    float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Withdrawal Amount: ");
    scanf("%f", &amount);

    if(amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    fp = fopen("bank.dat", "rb+");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accountNumber == accNo)
        {
            found = 1;

            if(a.balance >= amount)
            {
                a.balance -= amount;

                fseek(fp, -(long)sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);

                printf("Withdrawal successful!\n");
            }
            else
            {
                printf("Insufficient balance!\n");
            }

            break;
        }
    }

    fclose(fp);

    if(!found)
        printf("Account not found!\n");
}

// 4. Transfer Funds
void transferMoney()
{
    FILE *fp;
    struct Account a;

    int from, to;
    int foundFrom = 0, foundTo = 0;
    float amount;

    printf("\nEnter Sender Account Number: ");
    scanf("%d", &from);

    printf("Enter Receiver Account Number: ");
    scanf("%d", &to);

    if(from == to)
    {
        printf("Cannot transfer to the same account!\n");
        return;
    }

    printf("Enter Transfer Amount: ");
    scanf("%f", &amount);

    if(amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    fp = fopen("bank.dat", "rb+");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accountNumber == from)
        {
            foundFrom = 1;

            if(a.balance < amount)
            {
                printf("Insufficient balance!\n");
                fclose(fp);
                return;
            }
        }

        if(a.accountNumber == to)
            foundTo = 1;
    }

    if(!foundFrom || !foundTo)
    {
        printf("Sender or receiver account not found!\n");
        fclose(fp);
        return;
    }

    // Deduct money from sender
    rewind(fp);

    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accountNumber == from)
        {
            a.balance -= amount;

            fseek(fp, -(long)sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);
            break;
        }
    }

    // Add money to receiver
    rewind(fp);

    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accountNumber == to)
        {
            a.balance += amount;

            fseek(fp, -(long)sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);
            break;
        }
    }

    fclose(fp);

    printf("Money transferred successfully!\n");
}

// 5. Check Balance
void checkBalance()
{
    FILE *fp;
    struct Account a;
    int accNo, found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen("bank.dat", "rb");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accountNumber == accNo)
        {
            printf("\nAccount Number: %d\n", a.accountNumber);
            printf("Customer Name: %s\n", a.name);
            printf("Current Balance: Rs. %.2f\n", a.balance);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if(!found)
        printf("Account not found!\n");
}

// 6. Display All Accounts
void displayAccounts()
{
    FILE *fp;
    struct Account a;
    int count = 0;

    fp = fopen("bank.dat", "rb");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    printf("\n========== ALL BANK ACCOUNTS ==========\n");

    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        printf("\nAccount Number: %d\n", a.accountNumber);
        printf("Customer Name: %s\n", a.name);
        printf("Balance: Rs. %.2f\n", a.balance);

        count++;
    }

    if(count == 0)
        printf("No accounts available!\n");

    printf("\nTotal Accounts: %d\n", count);

    fclose(fp);
}

// Main Function
int main()
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("       BANK ACCOUNT MANAGEMENT\n");
        printf("====================================\n");

        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transfer Funds\n");
        printf("5. Check Balance\n");
        printf("6. Display All Accounts\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                transferMoney();
                break;

            case 5:
                checkBalance();
                break;

            case 6:
                displayAccounts();
                break;

            case 7:
                printf("\nThank you for using our bank system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 7);

    return 0;
}
