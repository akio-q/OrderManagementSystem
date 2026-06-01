#pragma once
#include <vector>
#include "Client.h"
#include "Product.h"
#include "Order.h"

class ShopManager {
private:
    std::vector<Client> clients;
    std::vector<Product*> catalog;
    std::vector<Order> orders;

public:
    ~ShopManager(); 
    void run();   
    
private:
    void initData();
    void addClientMenu();
    void addProductMenu();
    void createOrderMenu();
    void showOrderHistory();
};