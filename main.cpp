#include <bits/stdc++.h>

using namespace std;

struct Expense {
    int id;
    string date;
    string category;
    string description;
    double amount;
};

vector<Expense> expenses;
int nextId = 1;
const string DATA_FILE = "expenses.csv";

// Trim spaces from string
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Save expenses to CSV
void saveCSV() {
    ofstream out(DATA_FILE);
    out << "id,date,category,description,amount\n";
    for (const auto& e : expenses) {
        out << e.id << "," << e.date << "," << e.category << "," << e.description << "," << fixed << setprecision(2) << e.amount << "\n";
    }
    out.close();
}

// Load expenses from CSV
void loadCSV() {
    ifstream in(DATA_FILE);
    string line;
    if (!in.is_open()) return;

    getline(in, line); // skip header
    while (getline(in, line)) {
        stringstream ss(line);
        string idStr, date, category, description, amountStr;
        getline(ss, idStr, ',');
        getline(ss, date, ',');
        getline(ss, category, ',');
        getline(ss, description, ',');
        getline(ss, amountStr, ',');

        Expense e;
        e.id = stoi(idStr);
        e.date = trim(date);
        e.category = trim(category);
        e.description = trim(description);
        e.amount = stod(amountStr);
        expenses.push_back(e);
        nextId = max(nextId, e.id + 1);
    }
    in.close();
}

// Print one expense
void printExpense(const Expense& e) {
    cout << "[" << e.id << "] " << e.date << " | " << e.category << " | " << e.description << " | " << fixed << setprecision(2) << e.amount << "\n";
}

// List all expenses
void listAll() {
    if (expenses.empty()) {
        cout << "No expenses yet.\n";
        return;
    }
    double total = 0;
    for (auto& e : expenses) {
        printExpense(e);
        total += e.amount;
    }
    cout << "---------------------------\n";
    cout << "Total: " << fixed << setprecision(2) << total << "\n";
}

// Add new expense
void addExpense() {
    Expense e;
    e.id = nextId++;

    cout << "Enter date (YYYY-MM-DD): ";
    getline(cin, e.date);

    cout << "Enter category: ";
    getline(cin, e.category);

    cout << "Enter description: ";
    getline(cin, e.description);

    cout << "Enter amount: ";
    string amt;
    getline(cin, amt);
    e.amount = stod(amt);

    expenses.push_back(e);
    saveCSV();
    cout << "Expense added!\n";
}

// Simple menu
void menu() {
    cout << "\n==== EXPENSE TRACKER ====\n";
    cout << "1) Add Expense\n";
    cout << "2) List All Expenses\n";
    cout << "3) Exit\n";
    cout << "Choose an option: ";
}

int main() {
    loadCSV();
    cout << "Welcome to Expense Tracker!\n";
    cout << expenses.size() << " previous expenses loaded.\n";

    while (true) {
        menu();
        string choice;
        getline(cin, choice);

        if (choice == "1") addExpense();
        else if (choice == "2") listAll();
        else if (choice == "3") {
            cout << "Exiting... Goodbye!\n";
            break;
        }
        else cout << "Invalid option. Try again.\n";
    }

    return 0;
}
