#include <iostream>
#include <string>
using namespace std;


class BankAccount {
private:
    string owner;
    double balance;

public:
    BankAccount(string o, double initialBalance = 0) {
        owner = o;
        balance = initialBalance;
    }

    bool deposit(double amount) {
        if (amount <= 0) {
            return false;
        }
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;
        }
        balance -= amount;
        return true;
    }

    string getOwner() const { return owner; }
    double getBalance() const { return balance; }
};


class AccountView {
public:
    int showMenu() {
        int choice;
        cout << "1.Deposit 2.Withdraw 3.Balance 0.Exit\nChoice: ";
        cin >> choice;
        return choice;
    }

    double askAmount() {
        double amount;
        cout << "Amount: ";
        cin >> amount;
        return amount;
    }

    void showBalance(string owner, double balance) {
        cout << owner << " has Rs. " << balance << endl;
    }

    void showMessage(string msg) {
        cout << msg << endl;
    }
};


class AccountController {
private:
    BankAccount& model;
    AccountView& view;

public:
    AccountController(BankAccount& m, AccountView& v) : model(m), view(v) {}

    void run() {
        int choice = -1;
        while (choice != 0) {
            choice = view.showMenu();

            if (choice == 1) {
                double amount = view.askAmount();
                if (model.deposit(amount)) {
                    view.showMessage("Deposited Rs. " + to_string((int)amount));
                } else {
                    view.showMessage("Invalid amount");
                }
            } else if (choice == 2) {
                double amount = view.askAmount();
                if (model.withdraw(amount)) {
                    view.showMessage("Withdrew Rs. " + to_string((int)amount));
                } else {
                    view.showMessage("Invalid amount or not enough balance");
                }
            } else if (choice == 3) {
                view.showBalance(model.getOwner(), model.getBalance());
            }
        }
        view.showMessage("Goodbye");
    }
};

int main() {
    BankAccount model("Bashaar", 0);
    AccountView view;
    AccountController controller(model, view);
    controller.run();
    return 0;
}

