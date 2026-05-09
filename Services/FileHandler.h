#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include <vector>

using namespace std;

class FileHandler {
public:
    static void saveOrders(const string& orderData);
    static void loadOrders(vector<string>& orders);
    static void clearOrders();
};

#endif