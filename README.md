# Monthly Budget

A C++17 console app that splits one month's take-home pay into targets for needs (50%), wants (30%) and savings (20%). It compares actual entries against each target. The remaining balance subtracts all three categories, including money set aside for savings.

## Features

- Create a named monthly account and record expenses or savings.
- Review individual entries, overspending, savings progress and unallocated income.
- Save and reopen one snapshot in the current working directory.
- Reject invalid amounts and preserve the active account if loading fails.

## Build and run

Extract the ZIP first. In a terminal in this folder, use a modern C++17 compiler (GCC 9 or later).

Windows PowerShell with MinGW-w64

    g++ -std=c++17 -Wall -Wextra main.cpp Budget.cpp -o budget.exe
    .\budget.exe

Linux or macOS

    g++ -std=c++17 -Wall -Wextra main.cpp Budget.cpp -o budget
    ./budget

With Visual Studio, run the following in a Developer Command Prompt.

    cl /EHsc /std:c++17 main.cpp Budget.cpp /Fe:budget.exe
    budget.exe

## Try it

Choose 5 to load the sample, then 3. Income of $2,000 minus $850 rent, $15 for a game subscription and $300 savings leaves $835. Choose 2, then 3, enter Emergency fund and 100. Choose 3 again. Savings should reach $400 and the balance should fall to $735. Choose 4 and type YES to overwrite the sample. Restart, load and check the balance.

## Architecture

The menu in main.cpp holds an optional Budget until an account is created or loaded. Budget owns a vector of Expense records, each with a category, description and amount in cents. The summary builds maps keyed by category so totals reflect the current list. Amounts range from $0.01 to $9,999,999.99. Integer cents avoid floating-point drift. Any rounding remainder goes to the savings target.

Budget::save writes a temporary file before replacing budget.txt. The first line stores the quoted account name, monthly income in cents and entry count. Each remaining line stores a category, quoted description and cents. Budget::load checks the file by building a separate object before replacing the active account. The menu catches exceptions and reports errors.

Data is local plain text. Use sample data for demos. The app holds one month at a time and supports up to 10,000 entries. Keep a separate copy before starting a new month.
