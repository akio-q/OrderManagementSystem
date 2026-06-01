#pragma once
#include "Product.h"

class PieceProduct : public Product {
private:
    int quantity;
public:
    PieceProduct(std::string t, double bp, int q);
    double calculateCost() const override;
    void printInfo() const override;
    
    PieceProduct& operator++();
};