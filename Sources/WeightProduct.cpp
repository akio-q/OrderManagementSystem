#include "../Headers/WeightProduct.h"
#include "../Headers/Exceptions.h"
#include <iostream>

WeightProduct::WeightProduct(std::string t, double bp, double w) : Product(t, bp) {
    if (w < 0) {
        throw InvalidQuantityException("Вага товару не може бути від'ємною!");
    }
    weight = w;
}

double WeightProduct::calculateCost() const { 
    return basePrice * weight; 
}

void WeightProduct::printInfo() const {
    Product::printInfo();
    std::cout << " | Вага: " << weight << " кг | Вартість: " << calculateCost() << " грн\n";
}