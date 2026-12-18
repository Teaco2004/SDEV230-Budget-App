#include "Budget.h"
#include <iostream>
#include <optional>
#include <regex>
#include <stdexcept>
using namespace std;

string ask(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw runtime_error("Input ended.");
    return line;
}

long long dollars() {
    // Split decimal text directly to avoid floating-point rounding.
    string s = ask("Amount in dollars (e.g. 12.50): ");
    if (!regex_match(s, regex("[0-9]{1,7}([.][0-9]{1,2})?")))
        throw invalid_argument("Enter up to seven digits and at most two decimal places.");
    auto dot = s.find('.');
    string fraction = dot == string::npos ? "" : s.substr(dot + 1);
    fraction.resize(2, '0');
    long long cents = stoll(s.substr(0, dot)) * 100 + stoll(fraction);
    if (!cents) throw invalid_argument("Amount must be positive.");
    return cents;
}

int main() {
    optional<Budget> current;
    bool changed = false;
    while (cin) {
        try {
            cout << "\nMONTHLY BUDGET\n1 New account   2 Add expense or savings   3 Summary\n"
                 << "4 Save          5 Load                     0 Exit\n";
            string option = ask("Choose: ");
            if (changed && (option == "0" || option == "1" || option == "5")
                && ask("Discard unsaved changes? Type YES: ") != "YES") continue;
            if (option == "0") break;
            if (option == "1") {
                string name = ask("Account name (1-80 characters): ");
                cout << "Monthly take-home income. ";
                current = Budget(name, dollars());
                changed = true;
            } else if (option == "5") {
                current = Budget::load();
                changed = false;
                cout << "Loaded budget.txt.\n";
            } else if (option != "2" && option != "3" && option != "4") {
                cout << "Choose a menu number from 0 to 5.\n";
            } else if (!current) {
                cout << "Create or load an account first.\n";
            } else if (option == "2") {
                string code = ask("1 Needs   2 Wants   3 Savings: ");
                if (code != "1" && code != "2" && code != "3")
                    throw invalid_argument("Choose 1, 2 or 3.");
                string category = code == "1" ? "Needs" : code == "2" ? "Wants" : "Savings";
                string label = ask("Description (1-80 characters): ");
                current->add({category, label, dollars()});
                changed = true;
                cout << "Entry added.\n";
            } else if (option == "3") {
                current->summary();
            } else if (ask("Replace budget.txt with this account? Type YES: ") == "YES") {
                current->save();
                changed = false;
                cout << "Saved budget.txt.\n";
            }
        } catch (const exception& error) {
            cerr << "Error: " << error.what() << '\n';
        }
    }
}
