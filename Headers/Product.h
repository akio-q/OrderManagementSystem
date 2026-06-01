#pragma once
#include <string>
#include <iostream>

class Product {
protected:
    int productId;
    std::string title;
    double basePrice;
    static int idCounter;

public:
    Product(std::string t, double bp);
    virtual ~Product();

    int getId() const;
    std::string getTitle() const;

    bool operator==(const Product& other) const;

    virtual double calculateCost() const = 0;
    virtual void printInfo() const;
};