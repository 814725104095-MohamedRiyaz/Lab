#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

class BankAccount {
private:
    string accountNumber;
    string accountHolderName;
    double balance;
    
public:
    BankAccount(string accNum, string holderName, double initialBalance) {
        accountNumber = accNum;
        accountHolderName = holderName;
        balance = initialBalance;
    }
    
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Successfully deposited $" << fixed << setprecision(2) << amount << endl;
        } else {
            cout << "Invalid amount! Please enter a positive number." << endl;
        }
    }
    
    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Successfully withdrew $" << fixed << setprecision(2) << amount << endl;
        } else if (amount > balance) {
            cout << "Insufficient balance!" << endl;
        } else {
            cout << "Invalid amount! Please enter a positive number." << endl;
        }
    }
    
    void displayAccountInfo() {
        cout << "\n=== Account Information ===" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Current Balance: $" << fixed << setprecision(2) << balance << endl;
        cout << "===========================\n" << endl;
    }
    
    string getAccountNumber() {
        return accountNumber;
    }
    
    
    double getBalance() {
        return balance;
    }
};

class BankingSystem {
private:
    vector<BankAccount> accounts;
    
public:
   
    void createAccount() {
        string accNum, holderName;
        double initialDeposit;
        
        cout << "\n=== Create New Account ===" << endl;
        cout << "Enter Account Number: ";
        cin >> accNum;
        
        if (findAccount(accNum) != -1) {
            cout << "Account number already exists! Please use a different number." << endl;
            return;
        }
        
        cout << "Enter Account Holder Name: ";
        cin.ignore();
        getline(cin, holderName);
        
        cout << "Enter Initial Deposit: $";
        cin >> initialDeposit;
        
        if (initialDeposit < 0) {
            cout << "Initial deposit cannot be negative!" << endl;
            return;
        }
        
        BankAccount newAccount(accNum, holderName, initialDeposit);
        accounts.push_back(newAccount);
        cout << "Account created successfully!" << endl;
    }
    

    int findAccount(string accNum) {
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNum) {
                return i;
            }
        }
        return -1;
    }
        void depositToAccount() {
        string accNum;
        double amount;
        
        cout << "\n=== Deposit Money ===" << endl;
        cout << "Enter Account Number: ";
        cin >> accNum;
        
        int index = findAccount(accNum);
        if (index != -1) {
            cout << "Enter amount to deposit: $";
            cin >> amount;
            accounts[index].deposit(amount);
        } else {
            cout << "Account not found!" << endl;
        }
    }
    

    void withdrawFromAccount() {
        string accNum;
        double amount;
        
        cout << "\n=== Withdraw Money ===" << endl;
        cout << "Enter Account Number: ";
        cin >> accNum;
        
        int index = findAccount(accNum);
        if (index != -1) {
            cout << "Enter amount to withdraw: $";
            cin >> amount;
            accounts[index].withdraw(amount);
        } else {
            cout << "Account not found!" << endl;
        }
    }

    void checkBalance() {
        string accNum;
        
        cout << "\n=== Check Balance ===" << endl;
        cout << "Enter Account Number: ";
        cin >> accNum;
        
        int index = findAccount(accNum);
        if (index != -1) {
            cout << "Current Balance: $" << fixed << setprecision(2) 
                 << accounts[index].getBalance() << endl;
        } else {
            cout << "Account not found!" << endl;
        }
    }
    
    
    void displayAllAccounts() {
        if (accounts.empty()) {
            cout << "\nNo accounts in the system." << endl;
            return;
        }
        
        cout << "\n=== All Accounts ===" << endl;
        for (int i = 0; i < accounts.size(); i++) {
            accounts[i].displayAccountInfo();
        }
    }
    void transferMoney() {
        string fromAcc, toAcc;
        double amount;
        cout << "\n=== Transfer Money ===" << endl;
        cout << "Enter Source Account Number: ";
        cin >> fromAcc;
        cout << "Enter Destination Account Number: ";
        cin >> toAcc;
        int fromIndex = findAccount(fromAcc);
        int toIndex = findAccount(toAcc);
        
        if (fromIndex == -1 || toIndex == -1) {
            cout << "One or both accounts not found!" << endl;
            return;
        }
        if (fromIndex == toIndex) {
            cout << "Cannot transfer to the same account!" << endl;
            return;
        }
        cout << "Enter amount to transfer: $";
        cin >> amount;
        if (amount <= 0) {
            cout << "Invalid amount!" << endl;
            return;
        }
        
        if (accounts[fromIndex].getBalance() >= amount) {
            accounts[fromIndex].withdraw(amount);
            accounts[toIndex].deposit(amount);
            cout << "Transfer completed successfully!" << endl;
        } else {
            cout << "Insufficient balance in source account!" << endl;
        }
    }
};
int main() {
    BankingSystem bank;
    int choice;
    
    cout << "=================================" << endl;
    cout << "  SIMPLE BANKING MANAGEMENT SYSTEM" << endl;
    cout << "=================================" << endl;
    
    do {
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Check Balance" << endl;
        cout << "5. Display All Accounts" << endl;
        cout << "6. Transfer Money" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter your choice (1-7): ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                bank.createAccount();
                break;
            case 2:
                bank.depositToAccount();
                break;
            case 3:
                bank.withdrawFromAccount();
                break;
            case 4:
                bank.checkBalance();
                break;
            case 5:
                bank.displayAllAccounts();
                break;
            case 6:
                bank.transferMoney();
                break;
            case 7:
                cout << "\nThank you for using our banking system. Goodbye!" << endl;
                break;
            default:
                cout << "\nInvalid choice! Please enter a number between 1 and 7." << endl;
        }
    } while (choice != 7);
    
    return 0;
}