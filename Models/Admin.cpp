#include "Admin.h"
#include "../Utils/Helper.h"
#include <iostream>
#include <fstream>
#include <iomanip>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

using namespace std;

Admin::Admin(string n, int i, string p) 
    : User(n, i), adminpass(p) {
    loadPasswordFromFile();
}

bool Admin::login() {
    loadPasswordFromFile();
    
    clearScreen();
    printHeader("ADMIN LOGIN");
    
    for (;;) {
        string inputPass;
        cout << "\n  Enter Admin Password: ";
        cin >> inputPass;

        if (inputPass == adminpass) {
            printSuccess("Login successful!");
            waitForEnter();
            return true;
        }

        printError("Wrong Password!");
        int choice;
        cout << "\n  Press 1 to Retry, 0 to Go Back: ";
        cin >> choice;
        if (choice != 1)
            return false;
        clearScreen();
        printHeader("ADMIN LOGIN");
    }
}

void Admin::savePasswordToFile() {
    #ifdef _WIN32
        _mkdir("Data");
    #else
        mkdir("Data", 0777);
    #endif

    // Read existing seller password so we don't overwrite it
    string sellerPass = "";
    ifstream readFile("Data/passwords.txt");
    if (readFile.is_open()) {
        string line;
        while (getline(readFile, line)) {
            if (line.substr(0, 7) == "SELLER:") {
                sellerPass = line.substr(7);
                break;
            }
        }
        readFile.close();
    }

    ofstream file("Data/passwords.txt");
    if (file.is_open()) {
        file << "ADMIN:" << adminpass << endl;
        if (!sellerPass.empty())
            file << "SELLER:" << sellerPass << endl;
        file.close();
    }
}

void Admin::loadPasswordFromFile() {
    ifstream file("Data/passwords.txt");
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            if (line.substr(0, 6) == "ADMIN:") {
                adminpass = line.substr(6);
                break;
            }
        }
        file.close();
    }
}

void Admin::changePassword(Seller& s) {
    clearScreen();
    printHeader("CHANGE PASSWORD");
    
    int choice;
    cout << "\n  1. Change Seller Password\n";
    cout << "  2. Change Admin Password\n";
    cout << "\n  Choice: ";
    cin >> choice;

    if (choice == 1) {
        string newpass;
        cout << "\n  Enter New Seller Password: ";
        cin >> newpass;
        s.setPassword(newpass);
        printSuccess("Seller Password Updated!");
    }
    else if (choice == 2) {
        for (;;) {
            string oldpass;
            cout << "\n  Enter Old Admin Password: ";
            cin >> oldpass;
            
            if (oldpass != adminpass) {
                int retry;
                printError("Wrong Password!");
                cout << "  Press 1 to Retry, 0 to Cancel: ";
                cin >> retry;
                if (retry != 1) return;
            } else {
                cout << "  Enter New Admin Password: ";
                cin >> adminpass;
                savePasswordToFile();
                printSuccess("Admin Password Updated!");
                return;
            }
        }
    } else {
        printError("Invalid choice!");
    }
    waitForEnter();
}

void Admin::viewOrders() const {
    clearScreen();
    printHeader("ALL ORDERS");
    
    #ifdef _WIN32
        _mkdir("Data");
    #else
        mkdir("Data", 0777);
    #endif

    ifstream file("Data/orders.txt");
    
    if (!file.is_open()) {
        printError("No orders placed yet.");
        waitForEnter();
        return;
    }
    
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        printInfo("No orders placed yet.");
        file.close();
        waitForEnter();
        return;
    }
    file.seekg(0, ios::beg);
    
    string line;
    int orderNum = 1;
    cout << "\n";
    printSeparator();
    
    while (getline(file, line)) {
        if (line == "----------------") {
            cout << "----------------------------------------\n";
            orderNum++;
        } else {
            cout << "  " << line << endl;
        }
    }
    printSeparator();
    file.close();
    
    printInfo("End of orders.");
    waitForEnter();
}

void Admin::clearOrders() {
    clearScreen();
    printHeader("CLEAR ORDERS");
    
    char confirm;
    cout << "\n  WARNING: This will delete ALL orders!\n";
    cout << "  Are you sure? (y/n): ";
    cin >> confirm;
    
    if (confirm == 'y' || confirm == 'Y') {
        ofstream file("Data/orders.txt");
        if (file.is_open()) {
            file.close();
            printSuccess("All Orders Cleared!");
        } else {
            printError("Could not clear orders!");
        }
    } else {
        printInfo("Operation cancelled.");
    }
    waitForEnter();
}

void Admin::menu() {
    // Menu handled in main
}

void Admin::menu(Buyer& b, Seller& s) {
    int c;
    do {
        clearScreen();
        printHeader("ADMIN DASHBOARD");
        cout << "\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "  |                   ADMIN MENU                     |\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "  |                                                  |\n";
        cout << "  |   1. View Orders                                 |\n";
        cout << "  |   2. Clear Orders                                |\n";
        cout << "  |   3. Change Password                             |\n";
        cout << "  |   0. Exit                                        |\n";
        cout << "  |                                                  |\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "\n  Choice: ";
        cin >> c;

        if (c == 1) {
            viewOrders();
        }
        else if (c == 2) {
            clearOrders();
        }
        else if (c == 3) {
            changePassword(s);
        }
        else if (c != 0) {
            printError("Invalid choice!");
            waitForEnter();
        }
        
    } while (c != 0);
}