#include "FileHandler.h"
#include <fstream>
#include <iostream>

void FileHandler::saveOrders(const string& orderData) {
    ofstream file("Data/orders.txt", ios::app);
    if (file.is_open()) {
        file << orderData << endl;
        file.close();
    }
}

void FileHandler::loadOrders(vector<string>& orders) {
    ifstream file("Data/orders.txt");
    string line;
    while (getline(file, line)) {
        orders.push_back(line);
    }
    file.close();
}

void FileHandler::clearOrders() {
    ofstream file("Data/orders.txt");
    file.close();
}