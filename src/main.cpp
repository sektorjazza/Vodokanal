#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <windows.h> 

using namespace std;

class Client {
public:
    int clientID;
    string fullName;
    string inn;
    string address;

    Client(int id, string name, string i, string addr) {
        this->clientID = id;
        this->fullName = name;
        this->inn = i;
        this->address = addr;
    }
};

class AbonentDepartment {
private:
    vector<Client> clientsDB;
    int nextAccountID = 1001;

public:
    Client* registerClient(string name, string inn, string address) {
        cout << "\n--- Запит на реєстрацію клієнта: " << name << " ---" << endl;

        if (address.find("м. Одеса") == string::npos) {
            cout << "[Помилка]: Адреса '" << address << "' поза зоною обслуговування." << endl;
            return nullptr;
        }

        for (size_t i = 0; i < clientsDB.size(); i++) {
            if (clientsDB[i].inn == inn) {
                cout << "[Помилка]: Клієнт з ІПН " << inn << " вже зареєстрований!" << endl;
                return nullptr;
            }
        }

        clientsDB.push_back(Client(nextAccountID++, name, inn, address));
        cout << "[Успіх]: Клієнта зареєстровано! Рахунок #" << clientsDB.back().clientID << "." << endl;
        
        return &clientsDB.back(); 
    }
};

class Material {
private:
    int materialID;
    string name;
    double price;
    int stockQty;

public:
    Material(int id, string n, double p, int qty) {
        this->materialID = id;
        this->name = n;
        this->price = p;
        this->stockQty = qty;
    }

    string getName() const { return name; }
    double getPrice() const { return price; }
    int getStockQty() const { return stockQty; }

    bool checkAvailability(int quantityNeeded) {
        return this->stockQty >= quantityNeeded;
    }

    void reduceStock(int quantity) {
        if (checkAvailability(quantity)) {
            this->stockQty -= quantity;
            cout << "[Склад]: Списано " << quantity << " од. товару '" << name << "'." << endl;
        } else {
            cout << "[Помилка]: Недостатньо товару '" << name << "' на складі!" << endl;
        }
    }
};

class WorkOrder {
private:
    int orderID;
    string scheduledDate;
    string status;
    map<Material*, int> materialsList;

public:
    WorkOrder(int id, string date) {
        this->orderID = id;
        this->scheduledDate = date;
        this->status = "New";
    }

    int getOrderID() const { return orderID; }
    string getStatus() const { return status; }

    void addMaterial(Material* mat, int quantity) {
        if (mat->checkAvailability(quantity)) {
            materialsList[mat] += quantity;
            cout << "[Наряд #" << orderID << "]: Додано " << quantity << " од. '" << mat->getName() << "'." << endl;
        } else {
            cout << "[Наряд #" << orderID << "]: Помилка! Матеріалу '" << mat->getName() << "' немає в такій кількості." << endl;
        }
    }

    double calculateTotal() {
        double total = 0;
        for (map<Material*, int>::iterator it = materialsList.begin(); it != materialsList.end(); ++it) {
            Material* mat = it->first;
            int qty = it->second;
            total += mat->getPrice() * qty;
        }
        return total;
    }

    void closeOrder() {
        cout << "\n--- Закриття наряду #" << orderID << " ---" << endl;
        for (map<Material*, int>::iterator it = materialsList.begin(); it != materialsList.end(); ++it) {
            Material* mat = it->first;
            int qty = it->second;
            mat->reduceStock(qty);
        }
        this->status = "Done";
        cout << "Статус наряду змінено на 'Done'." << endl;
    }

    void printInfo() {
        cout << "\n===================================" << endl;
        cout << " Інформація про Наряд #" << orderID << endl;
        cout << " Дата: " << scheduledDate << endl;
        cout << " Статус: " << status << endl;
        cout << " Матеріали у замовленні:" << endl;
        
        for (map<Material*, int>::iterator it = materialsList.begin(); it != materialsList.end(); ++it) {
            cout << " - " << it->first->getName() << ": " << it->second << " шт. x " << it->first->getPrice() << " грн" << endl;
        }
        
        cout << " ЗАГАЛЬНА ВАРТІСТЬ: " << calculateTotal() << " грн" << endl;
        cout << "===================================\n" << endl;
    }
};

class AccountingSystem {
private:
    double brigadeServiceFee = 500.0;

public:
    void generateInvoice(WorkOrder* order, Client* client) {
        cout << "\n--- Формування рахунку для Наряду #" << order->getOrderID() << " ---" << endl;

        if (order->getStatus() != "Done") {
            cout << "[Бухгалтерія - Помилка]: Неможливо сформувати рахунок. Наряд ще не виконано!" << endl;
            return;
        }

        double totalToPay = order->calculateTotal() + brigadeServiceFee;

        cout << "============================================" << endl;
        cout << "               РАХУНОК-ФАКТУРА" << endl;
        cout << "============================================" << endl;
        cout << " Платник: " << client->fullName << " (Рахунок #" << client->clientID << ")" << endl;
        cout << " Адреса:  " << client->address << endl;
        cout << " Підстава: Наряд на підключення #" << order->getOrderID() << endl;
        cout << "--------------------------------------------" << endl;
        cout << " Вартість матеріалів:       " << order->calculateTotal() << " грн" << endl;
        cout << " Вартість послуг бригади:   " << brigadeServiceFee << " грн" << endl;
        cout << "--------------------------------------------" << endl;
        cout << " ДО СПЛАТИ:                 " << totalToPay << " грн" << endl;
        cout << "============================================\n" << endl;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "СИСТЕМА УПРАВЛІННЯ ВОДОКАНАЛОМ v2.0\n" << endl;

    AbonentDepartment abonDep;
    AccountingSystem accounting;

    Material mat1(101, "Труба пластикова 50мм", 120.50, 50);
    Material mat2(102, "Муфта з'єднувальна", 45.00, 20);
    Material mat3(103, "Лічильник води", 450.00, 5);

    Client* client1 = abonDep.registerClient("Шевченко Тарас", "1234567890", "м. Одеса, вул. Дерибасівська, 1");
    abonDep.registerClient("Шевченко Тарас", "1234567890", "м. Одеса, вул. Садова, 2");
    abonDep.registerClient("Франко Іван", "0987654321", "м. Київ, вул. Хрещатик, 10");

    if (client1 != nullptr) {
        WorkOrder order(1, "2026-10-20");

        order.addMaterial(&mat1, 10);
        order.addMaterial(&mat2, 2);
        order.addMaterial(&mat3, 6);
        order.addMaterial(&mat3, 1);

        order.printInfo();
        
        accounting.generateInvoice(&order, client1);

        order.closeOrder();

        accounting.generateInvoice(&order, client1);
    }

    cin.get();
    return 0;
}