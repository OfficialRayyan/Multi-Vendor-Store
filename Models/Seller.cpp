#include "Seller.h"
#include "../Utils/Helper.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <iomanip>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

using namespace std;

Seller::Seller(string n, int i, string pass) 
    : User(n, i), sellerpass(pass) {
    loadPasswordFromFile();
    loadProductsFromFile();
}

bool Seller::login() {
    loadPasswordFromFile();
    
    clearScreen();
    printHeader("SELLER LOGIN");
    
    string p;
    cout << "\n  Enter Seller Password: ";
    cin >> p;
    
    if (p == sellerpass) {
        printSuccess("Login successful!");
        waitForEnter();
        return true;
    }
    
    printError("Wrong password!");
    waitForEnter();
    return false;
}

void Seller::setPassword(string p) {
    sellerpass = p;
    savePasswordToFile();
}

void Seller::savePasswordToFile() {
    #ifdef _WIN32
        _mkdir("Data");
    #else
        mkdir("Data", 0777);
    #endif
    
    ifstream readFile("Data/passwords.txt");
    string adminPass = "";
    string line;
    while (getline(readFile, line)) {
        if (line.substr(0, 6) == "ADMIN:") {
            adminPass = line.substr(6);
            break;
        }
    }
    readFile.close();
    
    ofstream file("Data/passwords.txt");
    if (file.is_open()) {
        file << "ADMIN:" << adminPass << endl;
        file << "SELLER:" << sellerpass << endl;
        file.close();
    }
}

void Seller::loadPasswordFromFile() {
    ifstream file("Data/passwords.txt");
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            if (line.substr(0, 7) == "SELLER:") {
                sellerpass = line.substr(7);
                break;
            }
        }
        file.close();
    }
}

void Seller::addProduct() {
    clearScreen();
    printHeader("ADD NEW PRODUCT");
    
    int id, qty;
    string n;
    float price;

    cout << "\n  Enter Product ID: "; 
    cin >> id;
    cout << "  Enter Product Name: ";
    cin.ignore();
    getline(cin, n);
    cout << "  Enter Price: Rs. "; 
    cin >> price;
    cout << "  Enter Quantity: "; 
    cin >> qty;

    productlist.push_back(Product(id, n, price, qty));
    saveProductsToFile();
    printSuccess("Product added successfully!");
    waitForEnter();
}

void Seller::viewProducts() const {
    clearScreen();
    printHeader("SELLER PRODUCTS");
    
    if (productlist.empty()) {
        printError("No products available.");
        waitForEnter();
        return;
    }
    
    cout << "\n";
    printSeparator();
    cout << "  ID  | Product Name                 | Price     | Stock\n";
    printSeparator();
    
    for (size_t i = 0; i < productlist.size(); i++) {
        cout << "  " << left << setw(4) << productlist[i].productid
             << "| " << left << setw(28) << productlist[i].productname.substr(0, 28)
             << "| Rs." << left << setw(7) << productlist[i].productprice;
        
        if (productlist[i].productqty <= 0)
            cout << "| OUT OF STOCK\n";
        else
            cout << "| " << productlist[i].productqty << " units\n";
    }
    printSeparator();
    
    waitForEnter();
}

void Seller::searchProduct() const {
    clearScreen();
    printHeader("SEARCH PRODUCT");
    
    string s;
    cout << "\n  Enter product name to search: ";
    cin.ignore();
    getline(cin, s);

    for (size_t i = 0; i < s.length(); i++)
        s[i] = tolower(s[i]);

    bool found = false;
    
    cout << "\n";
    printSeparator();
    
    for (size_t i = 0; i < productlist.size(); i++) {
        string temp = productlist[i].productname;
        for (size_t j = 0; j < temp.length(); j++)
            temp[j] = tolower(temp[j]);

        if (temp.find(s) != string::npos) {
            productlist[i].display();
            found = true;
        }
    }
    
    if (!found)
        printError("Product not found!");
    
    printSeparator();
    waitForEnter();
}

void Seller::sortProducts() {
    clearScreen();
    printHeader("SORT PRODUCTS");
    
    int c;
    cout << "\n  1. Price: Low to High\n";
    cout << "  2. Price: High to Low\n";
    cout << "\n  Choice: ";
    cin >> c;

    for (size_t i = 0; i < productlist.size(); i++) {
        for (size_t j = 0; j < productlist.size() - 1; j++) {
            if ((c == 1 && productlist[j].productprice > productlist[j + 1].productprice) ||
                (c == 2 && productlist[j].productprice < productlist[j + 1].productprice)) {
                swap(productlist[j], productlist[j + 1]);
            }
        }
    }
    printSuccess("Products sorted successfully!");
    waitForEnter();
}

void Seller::saveProductsToFile() {
    #ifdef _WIN32
        _mkdir("Data");
    #else
        mkdir("Data", 0777);
    #endif

    ofstream file("Data/products.txt");
    if (file.is_open()) {
        for (size_t i = 0; i < productlist.size(); i++) {
            file << productlist[i].productid << ","
                 << productlist[i].productname << ","
                 << productlist[i].productprice << ","
                 << productlist[i].productqty << "\n";
        }
        file.close();
    }
}

void Seller::loadProductsFromFile() {
    #ifdef _WIN32
        _mkdir("Data");
    #else
        mkdir("Data", 0777);
    #endif

    ifstream file("Data/products.txt");
    if (!file.is_open()) return;

    productlist.clear();
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        // format: id,name,price,qty
        size_t p1 = line.find(',');
        size_t p2 = line.find(',', p1 + 1);
        size_t p3 = line.find(',', p2 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;

        int    id    = stoi(line.substr(0, p1));
        string name  = line.substr(p1 + 1, p2 - p1 - 1);
        float  price = stof(line.substr(p2 + 1, p3 - p2 - 1));
        int    qty   = stoi(line.substr(p3 + 1));
        productlist.push_back(Product(id, name, price, qty));
    }
    file.close();
}


    return productlist; 
}

void Seller::setProducts(const vector<Product>& products) {
    productlist = products;
}

void Seller::menu() {
    int c;
    do {
        clearScreen();
        printHeader("SELLER DASHBOARD");
        cout << "\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "  |                   SELLER MENU                    |\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "  |                                                  |\n";
        cout << "  |   1. Add Product                                 |\n";
        cout << "  |   2. View Products                               |\n";
        cout << "  |   3. Search Product                              |\n";
        cout << "  |   4. Sort Products                               |\n";
        cout << "  |   0. Exit                                        |\n";
        cout << "  |                                                  |\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "\n  Choice: ";
        cin >> c;

        if (c == 1) addProduct();
        else if (c == 2) viewProducts();
        else if (c == 3) searchProduct();
        else if (c == 4) sortProducts();
        else if (c != 0) printError("Invalid choice!");
        
    } while (c != 0);
}