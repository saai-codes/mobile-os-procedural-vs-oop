/****************************************************
 * SAAI OS – OOP Terminal Based OS Simulator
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

/* ================= PROCESS ================= */
struct Process {
    int pid;
    string name;
    string state;
    int memory;
};

class ProcessManager {
    vector<Process> processes;
    int pidCounter = 100;

public:
    void start(string name, int memory) {
        processes.push_back({pidCounter++, name, "Running", memory});
    }

    void stop(string name) {
        for (auto &p : processes) {
            if (p.name == name && p.state == "Running") {
                p.state = "Stopped";
                break;
            }
        }
    }

    void showTaskManager() {
        clearScreen();
        header("TASK MANAGER");

        cout << "PID   NAME             STATE     MEMORY\n";
        cout << "----------------------------------------\n";
        for (auto &p : processes) {
            cout << p.pid << "   "
                 << p.name << "       "
                 << p.state << "     "
                 << p.memory << "MB\n";
        }
        waitKey();
    }
};

/* ================= USER ================= */
class UserManager {
public:
    string currentUser;

    bool userExists(string u) {
        ifstream f("users.txt");
        string x, y;
        while (f >> x >> y)
            if (x == u) return true;
        return false;
    }

    void registerUser() {
        clearScreen();
        header("USER REGISTRATION");

        string u, p;
        cout << "Username : ";
        cin >> u;

        if (userExists(u)) {
            cout << RED << "User already exists!" << RESET;
            waitKey();
            return;
        }

        cout << "Password : ";
        cin >> p;

        ofstream f("users.txt", ios::app);
        f << u << " " << p << endl;
        cout << GREEN << "Registration successful!" << RESET;
        waitKey();
    }

    bool login() {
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

        cout << RED << "Invalid login!" << RESET;
        waitKey();
        return false;
    }
};

/* ================= APP BASE ================= */
class App {
public:
    virtual void run() = 0;
    virtual string name() = 0;
    virtual int memory() = 0;
    virtual ~App() {}
};

/* ================= CALCULATOR ================= */
class CalculatorApp : public App {
public:
    string name() { return "Calculator"; }
    int memory() { return 50; }

    void run() {
        int ch;
        double a, b;

        while (true) {
            clearScreen();
            header("CALCULATOR");
            cout << "1. Add\n2. Sub\n3. Mul\n4. Div\n0. Back\nChoice : ";
            cin >> ch;

            if (ch == 0) break;

            cout << "Enter two numbers: ";
            cin >> a >> b;

            if (ch == 1) cout << a + b;
            else if (ch == 2) cout << a - b;
            else if (ch == 3) cout << a * b;
            else if (ch == 4 && b != 0) cout << a / b;
            else cout << RED << "Error";
            waitKey();
        }
    }
};

/* ================= NOTES ================= */
class NotesApp : public App {
    string user;
public:
    NotesApp(string u) : user(u) {}

    string name() { return "Notes"; }
    int memory() { return 40; }

    void run() {
        string file = user + "_notes.txt";
        int ch;
        string line;

        while (true) {
            clearScreen();
            header("NOTES");
            cout << "1. Write\n2. View\n0. Back\nChoice : ";
            cin >> ch;
            cin.ignore();

            if (ch == 0) break;

            if (ch == 1) {
                ofstream f(file, ios::app);
                getline(cin, line);
                f << line << endl;
            } else if (ch == 2) {
                ifstream f(file);
                while (getline(f, line))
                    cout << "- " << line << endl;
                waitKey();
            }
        }
    }
};

/* ================= CLOCK ================= */
class ClockApp : public App {
public:
    string name() { return "Clock"; }
    int memory() { return 20; }

    void run() {
        clearScreen();
        header("CLOCK");
        time_t now = time(0);
        cout << ctime(&now);
        waitKey();
    }
};

/* ================= OS CONTROLLER ================= */
class SAAIOS {
    UserManager userManager;
    ProcessManager processManager;

public:
    void dashboard() {
        int ch;
        while (true) {
            clearScreen();
            header("DASHBOARD");
            cout << "User : " << userManager.currentUser << endl;
            cout << "1. Calculator\n2. Notes\n3. Clock\n4. Task Manager\n0. Logout\nChoice : ";
            cin >> ch;

            App *app = nullptr;

            if (ch == 1) app = new CalculatorApp();
            else if (ch == 2) app = new NotesApp(userManager.currentUser);
            else if (ch == 3) app = new ClockApp();
            else if (ch == 4) {
                processManager.showTaskManager();
                continue;
            }
            else if (ch == 0) return;

            if (app) {
                processManager.start(app->name(), app->memory());
                app->run();
                processManager.stop(app->name());
                delete app;
            }
        }
    }

    void boot() {
        int ch;
        while (true) {
            clearScreen();
            header("SAAI OS");
            cout << "1. Login\n2. Register\n0. Exit\nChoice : ";
            cin >> ch;

            if (ch == 1) {
                if (userManager.login())
                    dashboard();
            }
            else if (ch == 2)
                userManager.registerUser();
            else if (ch == 0)
                break;
        }
    }
};

/* ================= MAIN ================= */
int main() {
    SAAIOS os;
    os.boot();
    return 0;
}
