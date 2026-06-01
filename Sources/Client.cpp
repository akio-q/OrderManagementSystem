#include "../Headers/Client.h"

int Client::idCounter = 0;

Address::Address(std::string c, std::string s) : city(c), street(s) {}

void Address::printAddress() const {
    std::cout << "м. " << city << ", вул. " << street;
}

Client::Client(std::string n, std::string p, std::string city, std::string street)
    : name(n), phone(p), deliveryAddress(city, street) {
    clientId = ++idCounter;
}

int Client::getId() const { return clientId; }
std::string Client::getName() const { return name; }

void Client::printInfo() const {
    std::cout << "Клієнт ID: " << clientId << " | " << name << " | Тел: " << phone << "\nАдреса: ";
    deliveryAddress.printAddress();
    std::cout << "\n";
}