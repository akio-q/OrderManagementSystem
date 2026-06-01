#pragma once
#include "Product.h"

class WeightProduct : public Product {
private:
    double weight;
public:
    WeightProduct(std::string t, double bp, double w);
    double calculateCost() const override;
    void printInfo() const override;
};