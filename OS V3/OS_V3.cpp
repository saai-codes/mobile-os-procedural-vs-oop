/****************************************************
 * SAAI OS – Terminal Based OS Simulator
 * Developer : Saai
 * Language  : C++
 ****************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;

/* ================= COLORS ================= */
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

/* ================= GLOBAL ================= */
string currentUser;

/* ================= PROCESS SYSTEM ================= */
struct Process {
    int pid;
    string name;
    string state;
    int memory;
};

vector<Process> processList;
int pidCounter = 100;

/* ================= UTIL ================= */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitKey() {
    cout << YELLOW << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

void header(const string &title) {
    cout << CYAN;
    cout << "========================================\n";
    cout << " " << title << "\n";
    cout << "========================================\n";
    cout << RESET;
}

/* ================= PROCESS FUNCTIONS ================= */
void startProcess(string name, int memory) {
    Process p;
    p.pid = pidCounter++;
    p.name = name;
    p.state = "Running";
    p.memory = memory;
    processList.push_back(p);
}

void stopProcess(string name) {
    for (auto &p : processList) {
        if (p.name == name && p.state == "Running") {
            p.state = "Stopped";
            return;
        }
    }
}

/* ================= USER SYSTEM ================= */
bool userExists(const string &u) {
    ifstream f("users.txt");
    string x, y;
    while (f >> x >> y) {
        if (x == u) return true;
    }
    return false;
}

void registerUser() {
    clearScreen();
    header("USER REGISTRATION");

    string u, p;
    cout << "Username : ";
    cin >> u;

    if (userExists(u)) {
        cout << RED << "User already exists!\n" << RESET;
        waitKey();
        return;
    }

    cout << "Password : ";
    cin >> p;

    ofstream f("users.txt", ios::app);
    f << u << " " << p << endl;
    f.close();

    cout << GREEN << "Registration successful!\n" << RESET;
    waitKey();
}

bool loginUser() {
    clearScreen();
    header("LOGIN");

    string u, p, x, y;
    cout << "Username : ";
    cin >> u;
    cout << "Password : ";
    cin >> p;

    ifstream f("users.txt");
    while (f >> x >> y) {
        if (x == u && y == p) {
            currentUser = u;
            return true;
        }
    }

    cout << RED << "Invalid login!\n" << RESET;
    waitKey();
    return false;
}

/* ================= CALCULATOR ================= */
void calculatorApp() {
    startProcess("Calculator", 50);

    int ch;
    double a, b;

    while (true) {
        clearScreen();
        header("CALCULATOR");

        cout << "|1. Addition|\n|2. Subtraction|\n|3. Multiplication|\n|4. Division|\n|0.ce  Back|\nChoice: ";
        cin >> ch;

        if (ch == 0) break;

        cout << "Enter two numbers: ";
        cin >> a >> b;

        switch (ch) {
            case 1: cout << "Result: " << a + b; break;
            case 2: cout << "Result: " << a - b; break;
            case 3: cout << "Result: " << a * b; break;
            case 4:
                if (b != 0) cout << "Result: " << a / b;
                else cout << RED << "Cannot divide by zero";
                break;
            default: cout << RED << "Invalid option";
        }
        cout << RESET;
        waitKey();
    }

    stopProcess("Calculator");
}

/* ================= BANKING ================= */
void bankingApp() {
    startProcess("Banking", 80);

    string file = currentUser + "_bank.txt";
    double balance = 0;

    ifstream in(file);
    if (in) in >> balance;
    in.close();

    int ch;
    double amt;

    while (true) {
        clearScreen();
        header("BANKING SYSTEM");

        cout << "Balance : Rs " << balance << endl;
        cout << "1. Deposit\n2. Withdraw\n0. Back\nChoice : ";
        cin >> ch;

        if (ch == 0) break;

        if (ch == 1) {
            cout << "Amount: ";
            cin >> amt;
            balance += amt;
        } else if (ch == 2) {
            cout << "Amount: ";
            cin >> amt;
            if (amt <= balance) balance -= amt;
            else cout << RED << "Insufficient balance!";
        }

        ofstream out(file);
        out << balance;
        out.close();

        waitKey();
    }

    stopProcess("Banking");
}

/* ================= NOTES ================= */
void notesApp() {
    startProcess("Notes", 40);

    string file = currentUser + "_notes.txt";
    int ch;
    string line;

    while (true) {
        clearScreen();
        header("NOTES");

        cout << "1. Write Note\n2. View Notes\n0. Back\nChoice : ";
        cin >> ch;
        cin.ignore();

        if (ch == 0) break;

        if (ch == 1) {
            ofstream f(file, ios::app);
            cout << "Write: ";
            getline(cin, line);
            f << line << endl;
            f.close();
        } else if (ch == 2) {
            ifstream f(file);
            while (getline(f, line)) cout << "- " << line << endl;
            f.close();
        }
        waitKey();
    }

    stopProcess("Notes");
}

/* ================= STUDENT ================= */
void studentApp() {
    startProcess("StudentManager", 60);

    int ch;
    string name;

    while (true) {
        clearScreen();
        header("STUDENT MANAGEMENT");

        cout << "1. Add Student\n2. View Students\n0. Back\nChoice : ";
        cin >> ch;

        if (ch == 0) break;

        if (ch == 1) {
            cout << "Name: ";
            cin >> name;
            ofstream f("students.txt", ios::app);
            f << name << endl;
            f.close();
        } else if (ch == 2) {
            ifstream f("students.txt");
            while (f >> name) cout << name << endl;
            f.close();
        }
        waitKey();
    }

    stopProcess("StudentManager");
}

/* ================= CLOCK ================= */
void clockApp() {
    startProcess("Clock", 20);

    clearScreen();
    header("CLOCK");
    time_t now = time(0);
    cout << ctime(&now);
    waitKey();

    stopProcess("Clock");
}

/* ================= SYSTEM INFO ================= */
void systemInfo() {
    startProcess("SystemInfo", 10);

    clearScreen();
    header("SYSTEM INFO");
    cout << "OS Name   : SAAI OS\n";
    cout << "Version   : 1.0\n";
    cout << "Developer : Saai\n";
    cout << "Language  : C++\n";
    waitKey();

    stopProcess("SystemInfo");
}

/* ================= TASK MANAGER ================= */
void taskManagerApp() {
    clearScreen();
    header("TASK MANAGER");

    cout << "PID   NAME             STATE     MEMORY\n";
    cout << "----------------------------------------\n";

    for (auto &p : processList) {
        cout << p.pid << "   "
             << p.name << "       "
             << p.state << "     "
             << p.memory << "MB\n";
    }

    waitKey();
}

/* ================= APP MANAGER ================= */
void appManager() {
    int ch;
    while (true) {
        clearScreen();
        header("APPLICATIONS");

        cout << "1. Calculator\n2. Banking\n3. Notes\n4. Student Manager\n";
        cout << "5. Clock\n6. System Info\n7. Task Manager\n0. Back\nChoice : ";
        cin >> ch;

        switch (ch) {
            case 1: calculatorApp(); break;
            case 2: bankingApp(); break;
            case 3: notesApp(); break;
            case 4: studentApp(); break;
            case 5: clockApp(); break;
            case 6: systemInfo(); break;
            case 7: taskManagerApp(); break;
            case 0: return;
            default:
                cout << RED << "Invalid choice!";
                waitKey();
        }
    }
}

/* ================= DASHBOARD ================= */
void dashboard() {
    int ch;
    while (true) {
        clearScreen();
        header("DASHBOARD");

        cout << "User : " << currentUser << endl;
        cout << "1. Open Applications\n0. Logout\nChoice : ";
        cin >> ch;

        if (ch == 1) appManager();
        else if (ch == 0) return;
    }
}

/* ================= MAIN ================= */
int main() {
    int ch;

    while (true) {
        clearScreen();
        header("SAAI OS");

        cout << "1. Login\n2. Register\n0. Exit\nChoice : ";
        cin >> ch;

        if (ch == 1) {
            if (loginUser()) dashboard();
        } else if (ch == 2) {
            registerUser();
        } else if (ch == 0) {
            break;
        }
    }
    return 0;
}
