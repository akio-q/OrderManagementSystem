#include "../Headers/ShopManager.h"
#include "../Headers/PieceProduct.h"
#include "../Headers/WeightProduct.h"
#include "../Headers/Exceptions.h"
#include <iostream>
#include <limits> 

ShopManager::~ShopManager() {
    for (Product* p : catalog) {
        delete p; 
    }
}

void ShopManager::initData() {
    clients.push_back(Client("Олександр Коваль", "0981234567", "Івано-Франківськ", "Вовчинецька"));
    clients.push_back(Client("Марія Петрівна", "0509998877", "Львів", "Стрийська"));
    clients.push_back(Client("Іван Франко", "0631112233", "Київ", "Хрещатик")); 

    catalog.push_back(new PieceProduct("Ноутбук Dell", 25000.0, 1));
    catalog.push_back(new PieceProduct("Смартфон Samsung", 18500.0, 2));
    catalog.push_back(new PieceProduct("Бездротові навушники", 1200.0, 1));

    catalog.push_back(new WeightProduct("Яблука Голден", 35.5, 1.5)); 
    catalog.push_back(new WeightProduct("Цукерки Шоколадні", 240.0, 0.5)); 
    catalog.push_back(new WeightProduct("Сир Голландський", 320.0, 0.3)); 
}

void ShopManager::run() {
    initData();
    int choice;
    do {
        std::cout << "\n=== СИСТЕМА УПРАВЛІННЯ ЗАМОВЛЕННЯМИ ===\n";
        std::cout << "1. Показати всіх клієнтів\n";
        std::cout << "2. Показати каталог товарів\n";
        std::cout << "3. Додати нового клієнта\n";
        std::cout << "4. Додати новий товар у каталог\n";
        std::cout << "5. Створити замовлення\n";
        std::cout << "6. Показати історію замовлень\n";
        std::cout << "0. Вихід\n";
        std::cout << "Оберіть дію: ";
        std::cin >> choice;

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "\n----------------------------------------\n";

        switch (choice) {
            case 1:
                for (const auto& c : clients) c.printInfo();
                break;
            case 2:
                for (const auto& p : catalog) p->printInfo();
                break;
            case 3:
                addClientMenu();
                break;
            case 4:
                addProductMenu();
                break;
            case 5:
                createOrderMenu();
                break;
            case 6:
                showOrderHistory();
                break;
            case 0:
                std::cout << "Завершення роботи...\n";
                break;
            default:
                std::cout << "Невірна команда!\n";
        }

        std::cout << "----------------------------------------\n";
        std::cout << "[Натисніть Enter, щоб повернутися в меню...]";
        std::cin.get(); 
        std::cout << "\n\n";
    } while (choice != 0);
}

void ShopManager::addClientMenu() {
    std::string name, phone, city, street;
    std::cout << "Введіть ПІБ клієнта: ";
    std::getline(std::cin, name);
    std::cout << "Введіть номер телефону: ";
    std::getline(std::cin, phone);
    std::cout << "Введіть місто: ";
    std::getline(std::cin, city);
    std::cout << "Введіть вулицю: ";
    std::getline(std::cin, street);

    clients.push_back(Client(name, phone, city, street));
    std::cout << "[+] Клієнта успішно додано!\n";
}

void ShopManager::addProductMenu() {
    int type;
    std::string title;
    double price;

    std::cout << "Який товар додати?\n1 - Штучний\n2 - Ваговий\nВибір: ";
    std::cin >> type;
    std::cin.ignore(); 

    std::cout << "Назва товару: ";
    std::getline(std::cin, title);
    std::cout << "Базова ціна: ";
    std::cin >> price;

    try {
        if (type == 1) {
            int q;
            std::cout << "Кількість (шт): ";
            std::cin >> q;
            catalog.push_back(new PieceProduct(title, price, q));
            std::cout << "[+] Штучний товар додано в каталог!\n";
        } else if (type == 2) {
            double w;
            std::cout << "Вага (кг): ";
            std::cin >> w;
            catalog.push_back(new WeightProduct(title, price, w));
            std::cout << "[+] Ваговий товар додано в каталог!\n";
        } else {
            std::cout << "[-] Помилка: невідомий тип товару.\n";
        }
    } catch (const std::exception& e) {
        std::cout << "[-] Помилка створення товару: " << e.what() << "\n";
    }
}

void ShopManager::createOrderMenu() {
    if (clients.empty()) {
        std::cout << "[-] База клієнтів порожня! Спочатку додайте клієнта.\n";
        return;
    }
    if (catalog.empty()) {
        std::cout << "[-] Каталог товарів порожній! Спочатку додайте товари.\n";
        return;
    }

    int clientId;
    std::cout << "\n--- Формування замовлення ---\n";
    std::cout << "Введіть ID клієнта (щоб побачити ID, оберіть пункт 1 у гол. меню): ";
    std::cin >> clientId;

    bool clientFound = false;
    Client selectedClient = clients[0]; 
    for (const auto& c : clients) {
        if (c.getId() == clientId) {
            selectedClient = c;
            clientFound = true;
            break;
        }
    }

    if (!clientFound) {
        std::cout << "[-] Клієнта з таким ID не знайдено!\n";
        return;
    }

    Order newOrder(selectedClient);
    int productId;

    std::cout << "Додавання товарів у кошик. Введіть ID товару (або 0 для завершення):\n";
    while (true) {
        std::cout << "ID товару: ";
        std::cin >> productId;
        
        if (productId == 0) break;

        bool productFound = false;
        for (Product* p : catalog) {
            if (p->getId() == productId) {
                newOrder = newOrder + p; 
                std::cout << "  -> " << p->getTitle() << " додано у кошик.\n";
                productFound = true;
                break;
            }
        }
        if (!productFound) {
            std::cout << "  [-] Товар з таким ID не знайдено.\n";
        }
    }

    newOrder.printCheck();
    orders.push_back(newOrder);
    std::cout << "[+] Замовлення успішно збережено в історії!\n";
}

void ShopManager::showOrderHistory() {
    if (orders.empty()) {
        std::cout << "[-] Історія замовлень порожня.\n";
        return;
    }
    for (const auto& order : orders) {
        order.printCheck();
    }
}