#include <iostream>
#include <sqlite3.h>
using namespace std;

void createAccount(sqlite3* DB, string name) {
    string query = "INSERT INTO Customers(name) VALUES('" + name + "');";
    sqlite3_exec(DB, query.c_str(), 0, 0, 0);
    query = "INSERT INTO Accounts(customer_id,type,balance) VALUES(last_insert_rowid(),'Savings',0);";
    sqlite3_exec(DB, query.c_str(), 0, 0, 0);
    cout << "Account created successfully!" << endl;
}

void deposit(sqlite3* DB, int accountNo, double amount) {
    string query = "UPDATE Accounts SET balance = balance + " + to_string(amount) + " WHERE account_no=" + to_string(accountNo) + ";";
    sqlite3_exec(DB, query.c_str(), 0, 0, 0);
    query = "INSERT INTO Transactions(account_no,type,amount) VALUES(" + to_string(accountNo) + ",'Deposit'," + to_string(amount) + ");";
    sqlite3_exec(DB, query.c_str(), 0, 0, 0);
    cout << "Deposit successful!" << endl;
}

int main() {
    sqlite3* DB;
    sqlite3_open("bank.db", &DB);

    int choice;
    cout << "1. Create Account\n2. Deposit\nChoice: "; cin >> choice;

    if(choice == 1) {
        string name; cout << "Enter name: "; cin >> name;
        createAccount(DB, name);
    } else if(choice == 2) {
        int acc; double amt;
        cout << "Enter account no: "; cin >> acc;
        cout << "Enter amount: "; cin >> amt;
        deposit(DB, acc, amt);
    }

    sqlite3_close(DB);
    return 0;
}
