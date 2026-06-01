#include "../Headers/Order.h"

int Order::orderCounter = 0;

Order::Order(Client c) : client(c) {
    orderId = ++orderCounter;
}

Order& Order::operator+(Product* p) {
    items.push_back(p);
    return *this;
}

void Order::printCheck() const {
    std::cout << "\n================ ЧЕК №" << orderId << " ================\n";
    std::cout << "Покупець: ";
    client.printInfo();
    std::cout << "-------------------------------------\n";
    
    double totalSum = 0;
    for (const auto& item : items) {
        item->printInfo(); 
        totalSum += item->calculateCost();
    }
    std::cout << "-------------------------------------\n";
    std::cout << "ЗАГАЛЬНА СУМА: " << totalSum << " грн\n=====================================\n";
}