#include "../Headers/Product.h"
#include "../Headers/Exceptions.h"
#include <iostream>

int Product::idCounter = 0;

Product::Product(std::string t, double bp) : title(t), basePrice(bp) {
    if (bp < 0) {
        throw InvalidQuantityException("Ціна не може бути від'ємною!");
    }
    productId = ++idCounter;
}

Product::~Product() {}

int Product::getId() const { 
    return productId; 
}

std::string Product::getTitle() const { 
    return title; 
}

bool Product::operator==(const Product& other) const {
    return this->productId == other.productId;
}

void Product::printInfo() const {
    std::cout << "ID: " << productId << " | " << title << " | Ціна: " << basePrice << " грн";
}