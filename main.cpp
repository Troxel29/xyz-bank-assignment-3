
#include <string>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <iostream>

using std::string;
using std::vector;
using std::cout;
using std::endl;
using std::ofstream;
using std::exception;



/* XYZ Bank continued,
   Assignment 3 
*/

// Transaction Class
class Transaction {
    private:
        double amount;
        string type;

    public:
        // Parameterized constructor
        Transaction(double amt, string kind)
        {
            amount = amt;
            type = kind;
        }

        // Report function
        string report()
        {
            string result = type + ": $" + std::to_string(amount);
            return result;
        }
};

// Base Class
class Account {
    protected:
        double balance;
        vector<Transaction> log;

    public:
        // Constructor
        Account(double init_balance)
        {
            try
            {
                if (init_balance >= 1000.00)
                {
                    balance = init_balance;
                }
                else
                {
                    balance = 0;
                    cout << "Invalid initial balance. Balance set to $0.00" << endl;
                }
            }
            catch (exception &e)
            {
                cout << "Error creating account: " << e.what() << endl;
            }
        }

        void setBalance(double newBalance)
        {
            balance = newBalance;
        }

        double getBalance()
        {
            return balance;
        }

        // Add transaction to log
        void addTransaction(Transaction t)
        {
            log.push_back(t);
        }

        // Deposit
        bool deposit(double amount)
        {
            if (amount > 0)
            {
                balance = balance + amount;
                cout << "Deposit successful." << endl;
                addTransaction(Transaction(amount, "Deposit"));
                return true;
            }
            else
            {
                cout << "Invalid deposit amount." << endl;
                return false;
            }
        }

        // Withdraw
        virtual bool withdraw(double amount)
        {
            if (amount <= 0)
            {
                cout << "Invalid debit amount." << endl;
                return false;
            }
            else if (amount > balance)
            {
                cout << "Debit amount exceeded account balance." << endl;
                return false;
            }
            else
            {
                balance = balance - amount;
                cout << "Debit successful." << endl;
                addTransaction(Transaction(amount, "Withdrawal"));
                return true;
            }
        }

        // Account Report
        string report()
        {
            string fullReport = "Account Transaction History\n";
            for (int i = 0; i < log.size(); i++)
            {
                fullReport = fullReport + log[i].report() + "\n";
            }
            return fullReport;
        }
};

// Class 1
class SavingsAccount : public Account {
    private:
        float interestRate;

    public:
        SavingsAccount(double init_balance, float rate) : Account(init_balance)
        {
            interestRate = rate;
        }

        double calcInterest()
        {
            return balance * interestRate;
        }
};

//Class 2
class ChequingAccount : public Account {
    private:
        double transactionFee;

    public:
        ChequingAccount(double init_balance, double fee) : Account(init_balance)
        {
            transactionFee = fee;
        }

        bool withdraw(double amount) override
        {
            if (amount <= 0)
            {
                cout << "Invalid debit amount." << endl;
                return false;
            }
            else if (amount > balance)
            {
                cout << "Debit amount exceeded account balance." << endl;
                return false;
            }
            else
            {
                balance = balance - amount - transactionFee;
                cout << "Debit successful. $" << transactionFee << " transaction fee applied." << endl;
                addTransaction(Transaction(amount, "Withdrawal (Chequing)"));
                return true;
            }
        }
};

int main()
{
    
    cout << "Test Transactions & Logging" << endl;
   
    // Savings Account
    SavingsAccount savings(1500.00, 0.05);
    
    // perform transactions
    savings.deposit(500.00);
    savings.withdraw(200.00);
    savings.withdraw(5000.00); // Should fail and NOT add to log

    // Print the log to the screen
    cout << "\n" << savings.report() << endl;

    //Cheq Account
    ChequingAccount chequing(2000.00, 2.50);
    chequing.withdraw(100.00);
    chequing.deposit(300.00);

    cout << "\n" << chequing.report() << endl;


    //SAVE FILE 
    
    cout << "Saving report..." << endl;
   
    try
    {
        ofstream outFile;
       outFile.open("C:\\Users\\Troxel\\transactions.txt");

        if (!outFile.is_open())
        {
            throw std::runtime_error("Could not open file on C: drive.");
        }

        outFile << savings.report();
        outFile << chequing.report();
        outFile.close();
        
        cout << "File was saved successfully!" << endl;
    }
    catch (exception &e)
    {
        cout << "File Error: " << e.what() << endl;
    }

    return 0;
}