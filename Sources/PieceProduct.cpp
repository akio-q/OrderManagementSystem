#include "../Headers/PieceProduct.h"
#include "../Headers/Exceptions.h"
#include <iostream>

PieceProduct::PieceProduct(std::string t, double bp, int q) : Product(t, bp) {
    if (q < 0) {
        throw InvalidQuantityException("Кількість товару не може бути від'ємною!");
    }
    quantity = q;
}

double PieceProduct::calculateCost() const { 
    return basePrice * quantity; 
}

PieceProduct& PieceProduct::operator++() {
    ++quantity;
    return *this;
}

void PieceProduct::printInfo() const {
    Product::printInfo();
    std::cout << " | К-сть: " << quantity << " шт. | Вартість: " << calculateCost() << " грн\n";
}