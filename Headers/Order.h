#pragma once
#include <vector>
#include "Product.h"
#include "Client.h"

class Order {
private:
    int orderId;
    Client client; 
    std::vector<Product*> items; 
    static int orderCounter;

public:
    Order(Client c);
    
    Order& operator+(Product* p);
    
    void printCheck() const;
};