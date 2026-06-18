#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <iostream>

class Transaction {
protected:
    int id;
    std::string date;     // YYYY-MM-DD
    double amount;        // Non-negative
    std::string note;     // Memo/description

public:
    Transaction(int id, const std::string& date, double amount, const std::string& note);
    virtual ~Transaction() = default;

    virtual void display() = 0;
    virtual std::string getType() = 0;
    virtual std::string toCsvString() const = 0;

    int getId() const { return id; }
    void setId(int newId) { id = newId; }

    std::string getDate() const { return date; }
    void setDate(const std::string& d) { date = d; }

    double getAmount() const { return amount; }
    void setAmount(double amt) { amount = amt; }

    std::string getNote() const { return note; }
    void setNote(const std::string& n) { note = n; }
};

class Income : public Transaction {
private:
    std::string source; // Income source (e.g. Salary)

public:
    Income(int id, const std::string& date, double amount, const std::string& note, const std::string& source);

    std::string getType() override { return "Income"; }
    void display() override;
    std::string toCsvString() const override;

    std::string getSource() const { return source; }
    void setSource(const std::string& src) { source = src; }
};

class Expense : public Transaction {
private:
    std::string category;      // Expense category (e.g. Food)
    std::string paymentMethod; // Payment method (e.g. Cash)

public:
    Expense(int id, const std::string& date, double amount, const std::string& note, const std::string& category, const std::string& paymentMethod);

    std::string getType() override { return "Expense"; }
    void display() override;
    std::string toCsvString() const override;

    std::string getCategory() const { return category; }
    void setCategory(const std::string& cat) { category = cat; }

    std::string getPaymentMethod() const { return paymentMethod; }
    void setPaymentMethod(const std::string& pm) { paymentMethod = pm; }
};

#endif // TRANSACTION_H
