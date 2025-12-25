#include <iostream>
#include <cstring>  // for strcmp, strcpy
using namespace std;

// Account class
class Account {
public:
    int accountID;
    char name[50];
    double balance;
    Account* next;

    Account(int id, const char n[], double bal) {
        accountID = id;
        strcpy(name, n);
        balance = bal;
        next = nullptr;
    }

    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    void display() {
        cout << "ID: " << accountID << ", Name: " << name << ", Balance: " << balance << endl;
    }
};

// Bank class
class Bank {
private:
    Account* head;

public:
    Bank() { head = nullptr; }

    void addAccount(int id, const char name[], double bal) {
        Account* newAcc = new Account(id, name, bal);
        if (!head) {
            head = newAcc;
        } else {
            Account* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newAcc;
        }
        cout << "Account added successfully!\n";
    }

    bool deleteAccount(int id) {
        if (!head) return false;
        if (head->accountID == id) {
            Account* temp = head;
            head = head->next;
            delete temp;
            return true;
        }
        Account* curr = head;
        while (curr->next && curr->next->accountID != id) curr = curr->next;
        if (!curr->next) return false;
        Account* temp = curr->next;
        curr->next = curr->next->next;
        delete temp;
        return true;
    }

    Account* searchByID(int id) {
        Account* temp = head;
        while (temp) {
            if (temp->accountID == id) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    Account* searchByName(const char name[]) {
        Account* temp = head;
        while (temp) {
            if (strcmp(temp->name, name) == 0) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    void sortByID() {
        if (!head || !head->next) return;
        bool swapped;
        do {
            swapped = false;
            Account* temp = head;
            while (temp->next) {
                if (temp->accountID > temp->next->accountID) {
                    swap(temp->accountID, temp->next->accountID);
                    char tname[50];
                    strcpy(tname, temp->name);
                    strcpy(temp->name, temp->next->name);
                    strcpy(temp->next->name, tname);
                    swap(temp->balance, temp->next->balance);
                    swapped = true;
                }
                temp = temp->next;
            }
        } while (swapped);
        cout << "Accounts sorted by ID.\n";
    }

    void displayAll() {
        if (!head) {
            cout << "No accounts available!\n";
            return;
        }
        Account* temp = head;
        while (temp) {
            temp->display();
            temp = temp->next;
        }
    }

    void viewAccount(int id) {
        Account* acc = searchByID(id);
        if (acc)
            acc->display();  // shows ID, Name, Balance
        else
            cout << "Account not found.\n";
    }
};

// Main function
int main() {
    Bank bank;
    int choice, id;
    char name[50];
    double balance, amount;

    do {
        cout << "\n--- Banking System Menu ---\n";
        cout << "1. Add Account\n2. Delete Account\n3. Deposit\n4. Withdraw\n";
        cout << "5. Search by ID\n6. Search by Name\n7. Sort by ID\n8. Display All\n9. View Account\n0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(1000, '\n'); // clear buffer properly

        switch (choice) {
            case 1:
                cout << "Enter ID: ";
                cin >> id;
                cin.ignore(1000, '\n'); // clear newline
                cout << "Enter Name: ";
                cin.getline(name, 50);  // read full name properly
                cout << "Enter Balance: ";
                cin >> balance;
                cin.ignore(1000, '\n'); // clear newline
                bank.addAccount(id, name, balance);
                break;
            case 2:
                cout << "Enter ID to delete: ";
                cin >> id;
                cin.ignore(1000, '\n');
                if (bank.deleteAccount(id)) cout << "Deleted successfully.\n";
                else cout << "Account not found.\n";
                break;
            case 3:
                cout << "Enter ID to deposit: ";
                cin >> id;
                cin.ignore(1000, '\n');
                cout << "Enter amount: ";
                cin >> amount;
                cin.ignore(1000, '\n');
                {
                    Account* acc = bank.searchByID(id);
                    if (acc) { acc->deposit(amount); cout << "Deposited successfully.\n"; }
                    else cout << "Account not found.\n";
                }
                break;
            case 4:
                cout << "Enter ID to withdraw: ";
                cin >> id;
                cin.ignore(1000, '\n');
                cout << "Enter amount: ";
                cin >> amount;
                cin.ignore(1000, '\n');
                {
                    Account* acc = bank.searchByID(id);
                    if (acc) {
                        if (acc->withdraw(amount)) cout << "Withdrawn successfully.\n";
                        else cout << "Insufficient balance.\n";
                    } else cout << "Account not found.\n";
                }
                break;
            case 5:
                cout << "Enter ID to search: ";
                cin >> id;
                cin.ignore(1000, '\n');
                {
                    Account* acc = bank.searchByID(id);
                    if (acc) acc->display();
                    else cout << "Account not found.\n";
                }
                break;
            case 6:
                cout << "Enter Name to search: ";
                cin.getline(name, 50);  // read full name properly
                {
                    Account* acc = bank.searchByName(name);
                    if (acc) acc->display();
                    else cout << "Account not found.\n";
                }
                break;
            case 7:
                bank.sortByID();
                break;
            case 8:
                bank.displayAll();
                break;
            case 9:
                cout << "Enter ID to view account: ";
                cin >> id;
                cin.ignore(1000, '\n');
                bank.viewAccount(id);
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
