#include <bits/stdc++.h>
#include <vector>
#include <iostream>
#include <string>
#include <map>
#include <set>
#include <unordered_map>
#include <algorithm>
using namespace std;

// Custom struct for transaction
struct Transaction {
    string type;        // "deposit", "withdraw", "transfer"
    double amount;
    string timestamp;
    bool isPending;
    
    Transaction() : type(""), amount(0.0), timestamp(""), isPending(false) {}
    Transaction(string t, double a, string ts, bool pending = false) 
        : type(t), amount(a), timestamp(ts), isPending(pending) {}
};

// Custom class with complex branching logic
class BankAccount {
private:
    string accountNumber;
    string accountType;  // "savings", "checking", "premium"
    double balance;
    double dailyWithdrawalLimit;
    double dailyWithdrawnAmount;
    bool isActive;
    bool isVerified;
    int accountAge;      // in months
    vector<Transaction> transactionHistory;
    
public:
    BankAccount(string accNum, string accType, double initialBalance) {
        accountNumber = accNum;
        accountType = accType;
        balance = initialBalance;
        dailyWithdrawalLimit = (accType == "premium") ? 10000.0 : 
                               (accType == "checking") ? 5000.0 : 2000.0;
        dailyWithdrawnAmount = 0.0;
        isActive = true;
        isVerified = false;
        accountAge = 0;
    }
    
    // Complex function with multiple branches for MC/DC testing
    // Returns: 0=success, 1=insufficient funds, 2=limit exceeded, 3=account inactive, 4=invalid amount
    int withdraw(double amount, bool isEmergency = false, bool hasOverdraftProtection = false) {
        // Branch 1: Check if account is active
        if (!isActive) {
            cout << "Error: Account is not active" << endl;
            return 3;
        }
        
        // Branch 2: Check if amount is valid
        if (amount <= 0) {
            cout << "Error: Invalid withdrawal amount" << endl;
            return 4;
        }
        
        // Branch 3: Check if amount is too large (suspicious)
        if (amount > 50000 && !isVerified) {
            cout << "Error: Large withdrawal requires verified account" << endl;
            return 4;
        }
        
        // Branch 4: Complex condition - daily limit check with exceptions
        // MC/DC: (dailyWithdrawnAmount + amount > dailyWithdrawalLimit) AND (!isEmergency) AND (accountType != "premium")
        if ((dailyWithdrawnAmount + amount > dailyWithdrawalLimit) && 
            !isEmergency && 
            accountType != "premium") {
            cout << "Error: Daily withdrawal limit exceeded" << endl;
            return 2;
        }
        
        // Branch 5: Check balance with overdraft protection
        if (balance < amount) {
            // Branch 5a: Has overdraft protection
            if (hasOverdraftProtection && (amount - balance) <= 500.0) {
                cout << "Warning: Using overdraft protection" << endl;
                balance -= amount;
                dailyWithdrawnAmount += amount;
                transactionHistory.push_back(Transaction("withdraw_overdraft", amount, "now"));
                return 0;
            }
            // Branch 5b: No overdraft or exceeds overdraft limit
            else {
                cout << "Error: Insufficient funds" << endl;
                return 1;
            }
        }
        
        // Branch 6: Successful withdrawal
        balance -= amount;
        dailyWithdrawnAmount += amount;
        transactionHistory.push_back(Transaction("withdraw", amount, "now"));
        cout << "Success: Withdrew $" << amount << endl;
        return 0;
    }
    
    // Complex function for loan eligibility with nested conditions
    bool checkLoanEligibility(double loanAmount, int loanTermMonths, double creditScore, bool hasCollateral) {
        // Branch 1: Account must be active and verified
        if (!isActive || !isVerified) {
            cout << "Loan rejected: Account not active or verified" << endl;
            return false;
        }
        
        // Branch 2: Account age requirement
        if (accountAge < 6) {
            cout << "Loan rejected: Account too new (minimum 6 months)" << endl;
            return false;
        }
        
        // Branch 3: Complex credit score and collateral logic
        // MC/DC testing: creditScore >= 700 OR (creditScore >= 600 AND hasCollateral)
        bool creditEligible = (creditScore >= 700.0) || (creditScore >= 600.0 && hasCollateral);
        
        if (!creditEligible) {
            cout << "Loan rejected: Insufficient credit score" << endl;
            return false;
        }
        
        // Branch 4: Loan amount based on account type and balance
        double maxLoan = 0.0;
        if (accountType == "premium") {
            // Branch 4a: Premium accounts
            maxLoan = balance * 5.0;
            if (hasCollateral) {
                maxLoan *= 1.5;  // 50% bonus with collateral
            }
        } else if (accountType == "checking") {
            // Branch 4b: Checking accounts
            maxLoan = balance * 3.0;
            if (hasCollateral && creditScore >= 750.0) {
                maxLoan *= 1.3;
            }
        } else {
            // Branch 4c: Savings accounts
            maxLoan = balance * 2.0;
            if (creditScore >= 800.0) {
                maxLoan *= 1.2;
            }
        }
        
        // Branch 5: Check if requested loan is within limit
        if (loanAmount > maxLoan) {
            cout << "Loan rejected: Amount exceeds maximum ($" << maxLoan << ")" << endl;
            return false;
        }
        
        // Branch 6: Check loan term
        if (loanTermMonths < 12 || loanTermMonths > 360) {
            cout << "Loan rejected: Invalid loan term (12-360 months)" << endl;
            return false;
        }
        
        // Branch 7: Additional check for large loans
        if (loanAmount > 100000) {
            // Branch 7a: Very large loans need high credit or collateral
            if (creditScore < 750.0 && !hasCollateral) {
                cout << "Loan rejected: Large loans require credit score >= 750 or collateral" << endl;
                return false;
            }
        }
        
        cout << "Loan approved: $" << loanAmount << " for " << loanTermMonths << " months" << endl;
        return true;
    }
    
    // Complex function for fee calculation with multiple conditions
    double calculateMonthlyFee(bool hasDirectDeposit, int numTransactions, bool maintainsMinBalance) {
        double baseFee = 0.0;
        double transactionFee = 0.0;
        double maintenanceFee = 0.0;
        
        // Branch 1: Base fee by account type
        if (accountType == "premium") {
            baseFee = 25.0;
        } else if (accountType == "checking") {
            baseFee = 12.0;
        } else {
            baseFee = 5.0;
        }
        
        // Branch 2: Waive fee for premium accounts with conditions
        // MC/DC: (accountType == "premium") AND (hasDirectDeposit OR maintainsMinBalance)
        if (accountType == "premium" && (hasDirectDeposit || maintainsMinBalance)) {
            baseFee = 0.0;
            cout << "Premium fee waived" << endl;
        }
        
        // Branch 3: Transaction fee calculation
        if (numTransactions > 20) {
            // Branch 3a: Excessive transactions
            transactionFee = (numTransactions - 20) * 0.50;
            
            // Branch 3b: Cap fee for premium accounts
            if (accountType == "premium" && transactionFee > 10.0) {
                transactionFee = 10.0;
            }
        }
        
        // Branch 4: Maintenance fee for low balance
        if (!maintainsMinBalance) {
            // Branch 4a: Different penalties by account type
            if (accountType == "premium") {
                maintenanceFee = 35.0;
            } else if (accountType == "checking") {
                maintenanceFee = 15.0;
                
                // Branch 4b: Reduce fee if has direct deposit
                if (hasDirectDeposit) {
                    maintenanceFee *= 0.5;
                }
            } else {
                maintenanceFee = 8.0;
            }
        }
        
        // Branch 5: Total fee calculation with senior discount
        double totalFee = baseFee + transactionFee + maintenanceFee;
        
        // Branch 6: Fee waiver for verified accounts with good standing
        if (isVerified && accountAge >= 24 && maintainsMinBalance) {
            totalFee *= 0.8;  // 20% discount
            cout << "Applied loyalty discount" << endl;
        }
        
        return totalFee;
    }
    
    // Setters for testing
    void setActive(bool active) { isActive = active; }
    void setVerified(bool verified) { isVerified = verified; }
    void setAccountAge(int months) { accountAge = months; }
    void setDailyWithdrawnAmount(double amount) { dailyWithdrawnAmount = amount; }
    void setBalance(double bal) { balance = bal; }
    
    // Getters
    double getBalance() { return balance; }
    string getAccountType() { return accountType; }
    vector<Transaction> getTransactionHistory() { return transactionHistory; }
};
