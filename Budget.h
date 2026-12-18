#pragma once
#include <string>
#include <vector>

struct Expense {
    std::string category;
    std::string description;
    long long cents;
};

// One account represents one month. All money is stored in cents.
class Budget {
    std::string name;
    long long income = 0;
    std::vector<Expense> expenses;
public:
    Budget(const std::string& account, long long monthlyIncome);
    void add(const Expense& item);
    void summary() const;
    void save() const;
    static Budget load();
};
