#pragma once
#include <string>
#include <iostream>

class Address {
private:
    std::string city;
    std::string street;
public:
    Address(std::string c = "Невідомо", std::string s = "Невідомо");
    void printAddress() const;
};

class Client {
private:
    int clientId;
    std::string name;
    std::string phone;
    Address deliveryAddress;
    static int idCounter;

public:
    Client(std::string n, std::string p, std::string city, std::string street);
    
    int getId() const;
    std::string getName() const;
    void printInfo() const;
};