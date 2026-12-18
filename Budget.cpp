#include "Budget.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <stdexcept>
#include <filesystem>
using namespace std;

static bool validText(const string& s) {
    return s.size() <= 80 && s.find_first_not_of(" \t") != string::npos
        && s.find_first_of("\r\n") == string::npos;
}

Budget::Budget(const string& account, long long monthlyIncome)
    : name(account), income(monthlyIncome) {
    if (!validText(name) || income <= 0 || income > 999999999)
        throw invalid_argument("Check the account name and income.");
}

void Budget::add(const Expense& item) {
    if (item.category != "Needs" && item.category != "Wants" && item.category != "Savings")
        throw invalid_argument("Unknown category.");
    if (!validText(item.description) || item.cents <= 0 || item.cents > 999999999)
        throw invalid_argument("Invalid description or amount.");
    if (expenses.size() >= 10000) throw runtime_error("Monthly entry limit reached.");
    expenses.push_back(item);
}

static string money(long long cents) {
    ostringstream out;
    out << (cents < 0 ? "-$" : "$");
    if (cents < 0) cents = -cents;
    out << cents / 100 << '.' << setw(2) << setfill('0') << cents % 100;
    return out.str();
}

void Budget::summary() const {
    // Assign leftover pennies to savings so targets always sum to income.
    long long needs = income / 2, wants = income * 30 / 100;
    map<string, long long> target{{"Needs", needs}, {"Wants", wants},
                                  {"Savings", income - needs - wants}};
    map<string, long long> used;
    long long remaining = income;
    cout << "\n" << name << " | Monthly income " << money(income) << '\n';
    for (const auto& item : expenses) {
        used[item.category] += item.cents;
        remaining -= item.cents;
        cout << item.category << " / " << item.description << "  " << money(item.cents) << '\n';
    }
    cout << "\n50/30/20 plan\n";
    for (const auto& pair : target) {
        const string& category = pair.first;
        long long difference = pair.second - used[category];
        cout << category << ": " << money(used[category]) << " of " << money(pair.second);
        if (category == "Savings")
            cout << (difference > 0 ? " | Still to save " + money(difference) : " | Goal met");
        else if (difference < 0) cout << " | Over by " << money(-difference);
        cout << '\n';
    }
    cout << "Unallocated: " << money(remaining) << '\n';
}

void Budget::save() const {
    // Finish writing before replacing the existing snapshot.
    ofstream out;
    out.exceptions(ios::failbit | ios::badbit);
    out.open("budget.tmp");
    out << quoted(name) << ' ' << income << ' ' << expenses.size() << '\n';
    for (const auto& e : expenses)
        out << e.category << ' ' << quoted(e.description) << ' ' << e.cents << '\n';
    out.close();
    filesystem::rename("budget.tmp", "budget.txt");
}

Budget Budget::load() {
    ifstream in("budget.txt");
    if (!in) throw runtime_error("Cannot open budget.txt. Create and save an account first.");
    string account;
    long long amount;
    int count;
    if (!(in >> quoted(account) >> amount >> count) || count < 0 || count > 10000)
        throw runtime_error("Invalid budget header.");
    // Build a separate account so a damaged file cannot partially replace live data.
    Budget next(account, amount);
    for (int i = 0; i < count; ++i) {
        Expense e;
        if (!(in >> e.category >> quoted(e.description) >> e.cents))
            throw runtime_error("Incomplete transaction.");
        next.add(e);
    }
    in >> ws;
    if (!in.eof() || in.bad()) throw runtime_error("Unexpected file contents.");
    return next;
}
