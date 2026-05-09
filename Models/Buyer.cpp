#include "Buyer.h"
#include "../Utils/Helper.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <iomanip>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

using namespace std;

Buyer::Buyer(string n, int i) : User(n, i) {}

bool Buyer::login() {
    return true;
}

void Buyer::addToCart(Product& p) {
    for (;;) {
        clearScreen();
        printHeader("ADD TO CART");
        
        cout << "\n  Product: " << p.productname << endl;
        cout << "  Price: Rs." << p.productprice << endl;
        cout << "  Available: " << p.productqty << " units\n";
        
        string input;
        cout << "\n  Enter quantity: ";
        cin >> input;

        bool ok = true;
        for (size_t i = 0; i < input.length(); i++)
            if (!isdigit(input[i])) ok = false;

        if (!ok) {
            printError("Invalid Input! Please enter a number.");
            waitForEnter();
            continue;
        }

        int q = 0;
        for (size_t i = 0; i < input.length(); i++)
            q = q * 10 + (input[i] - '0');

        if (q <= 0) {
            printError("Quantity must be greater than 0.");
            waitForEnter();
            continue;
        }

        if (p.productqty == 0) {
            printError("Out of Stock!");
            waitForEnter();
            return;
        }

        if (q > p.productqty) {
            printError("Only " + to_string(p.productqty) + " available!");
            waitForEnter();
            continue;
        }

        p.productqty -= q;
        cart.push_back(CartItem(p, q));
        printSuccess("Added to Cart!");
        waitForEnter();
        return;
    }
}

void Buyer::viewCart() const {
    clearScreen();
    printHeader("YOUR CART");
    
    if (cart.empty()) {
        printError("Cart is empty.");
        waitForEnter();
        return;
    }
    
    float total = 0;
    
    cout << "\n";
    printSeparator();
    cout << "  #  | Product Name                    | Qty | Price     | Total\n";
    printSeparator();
    
    for (size_t i = 0; i < cart.size(); i++) {
        float itemTotal = cart[i].prod.productprice * cart[i].qty;
        cout << "  " << left << setw(3) << i + 1
             << "| " << left << setw(32) << cart[i].prod.productname.substr(0, 32)
             << "| " << left << setw(4) << cart[i].qty
             << "| Rs." << left << setw(6) << cart[i].prod.productprice
             << "| Rs." << itemTotal << endl;
        total += itemTotal;
    }
    printSeparator();
    cout << "                                      GRAND TOTAL: Rs." << total << endl;
    printSeparator();
    
    waitForEnter();
}

void Buyer::removeFromCart(vector<Product>& products) {
    if (cart.empty()) {
        printError("Cart is Empty!");
        waitForEnter();
        return;
    }

    viewCart();

    int idx;
    cout << "\n  Enter Item Number to Remove: ";
    cin >> idx;

    if (idx < 1 || idx > (int)cart.size()) {
        printError("Invalid Choice!");
        waitForEnter();
        return;
    }

    int pid = cart[idx - 1].prod.productid;
    int qty = cart[idx - 1].qty;

    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].productid == pid) {
            products[i].productqty += qty;
            break;
        }
    }

    cart.erase(cart.begin() + (idx - 1));
    printSuccess("Removed from Cart!");
    waitForEnter();
}

void Buyer::checkout(vector<Product>& products) {
    if (cart.empty()) {
        printError("Cart is Empty!");
        waitForEnter();
        return;
    }

    #ifdef _WIN32
        _mkdir("Data");
    #else
        mkdir("Data", 0777);
    #endif

    float total = 0;
    for (size_t i = 0; i < cart.size(); i++)
        total += cart[i].prod.productprice * cart[i].qty;

    clearScreen();
    printHeader("ORDER RECEIPT");
    
    cout << "\n";
    printSeparator();
    cout << "  Product Name                    | Qty | Price     | Total\n";
    printSeparator();
    
    for (size_t i = 0; i < cart.size(); i++) {
        cout << "  " << left << setw(32) << cart[i].prod.productname.substr(0, 32)
             << "| " << left << setw(4) << cart[i].qty
             << "| Rs." << left << setw(6) << cart[i].prod.productprice
             << "| Rs." << cart[i].prod.productprice * cart[i].qty << endl;
    }
    printSeparator();
    cout << "                                      TOTAL: Rs." << total << endl;
    printSeparator();

    int pay;
    cout << "\n  Payment Method:\n";
    cout << "    1. Cash\n";
    cout << "    2. Card\n";
    cout << "\n  Choice: ";
    cin >> pay;

    if (pay == 1) {
        float paid;
        cout << "  Enter Cash: Rs.";
        cin >> paid;
        if (paid >= total) {
            printSuccess("Payment successful! Change: Rs." + to_string(paid - total));
        } else {
            printError("Insufficient Cash! Payment failed.");
            // Restore stock for all cart items since payment failed
            for (size_t i = 0; i < cart.size(); i++) {
                for (size_t j = 0; j < products.size(); j++) {
                    if (products[j].productid == cart[i].prod.productid) {
                        products[j].productqty += cart[i].qty;
                        break;
                    }
                }
            }
            cart.clear();
            waitForEnter();
            return;
        }
    } else if (pay == 2) {
        string cardNo;
        cout << "  Enter Card Number (last 4 digits): ";
        cin >> cardNo;
        printSuccess("Card payment processed successfully!");
    } else {
        printError("Invalid payment method!");
        // Restore stock since we're aborting
        for (size_t i = 0; i < cart.size(); i++) {
            for (size_t j = 0; j < products.size(); j++) {
                if (products[j].productid == cart[i].prod.productid) {
                    products[j].productqty += cart[i].qty;
                    break;
                }
            }
        }
        cart.clear();
        waitForEnter();
        return;
    }

    ofstream file("Data/orders.txt", ios::app);
    if (file.is_open()) {
        for (size_t i = 0; i < cart.size(); i++)
            file << cart[i].prod.productname << " x " << cart[i].qty << " = Rs." 
                 << cart[i].prod.productprice * cart[i].qty << endl;
        file << "Total: Rs." << total << "\n----------------\n";
        file.close();
        printSuccess("Order placed successfully!");
    } else {
        printError("Could not save order!");
        // Restore stock since order save failed
        for (size_t i = 0; i < cart.size(); i++) {
            for (size_t j = 0; j < products.size(); j++) {
                if (products[j].productid == cart[i].prod.productid) {
                    products[j].productqty += cart[i].qty;
                    break;
                }
            }
        }
        cart.clear();
        waitForEnter();
        return;
    }

    cart.clear();
    waitForEnter();
}

void Buyer::menu() {
    // Menu handled in main
}