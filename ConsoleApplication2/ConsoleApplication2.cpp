#include <iostream>
#include <string>
#include <map>
#include <sstream>
#include <limits>
#include <windows.h>
using namespace std;

struct Product {
    string name;
    int quantity;
};

// Шаблон склада: K — тип артикула, T — тип товара.
template <typename K, typename T>
class Warehouse {
private:
    map<K, T> products;
public:
    bool create(K id, const T& product) {
        return products.insert({ id, product }).second;
    }

    T* find(K id) {
        auto it = products.find(id);
        if (it == products.end()) return nullptr;
        return &it->second;
    }

    void show() const {
        if (products.empty()) {
            cout << "Склад пустой.\n";
            return;
        }
        for (auto it = products.begin(); it != products.end(); ++it) {
            cout << "Артикул: " << it->first
                << "Название: " << it->second.name
                << "Количество: " << it->second.quantity << '\n';
        }
    }

    bool update(K id, const T& product) {
        T* current = find(id);
        if (current == nullptr) return false;
        *current = product;
        return true;
    }

    bool remove(K id) {
        return products.erase(id) != 0;
    }

    bool takeOne(K id) {
        T* product = find(id);
        if (product == nullptr || product->quantity == 0) return false;
        product->quantity--;
        return true;
    }

    bool addQuantity(K id, int amount) {
        T* product = find(id);
        if (product == nullptr || amount <= 0) return false;
        product->quantity += amount;
        return true;
    }
};

bool readInt(const string& prompt, int& value, int minimum) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return false;
        istringstream input(line);
        char extra;
        if (input >> value && !(input >> extra) && value >= minimum)
            return true;
        cout << "Введите целое число не меньше " << minimum << ".\n";
    }
}

bool readProduct(Product& product) {
    do {
        cout << "Название: ";
        if (!getline(cin, product.name)) return false;
        if (product.name.find_first_not_of(" \t") == string::npos)
            cout << "Название не может быть пустым.\n";
        else break;
    } while (true);
    return readInt("Количество: ", product.quantity, 0);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Warehouse<int, Product> warehouse;
    int choice, id, amount;
    Product product;

    while (true) {
        cout << "\nСклад комплектующих для механических клавиатур\n"
            << "1. Добавить товар\n"
            << "2. Показать все товары\n"
            << "3. Изменить товар\n"
            << "4. Удалить товар\n"
            << "5. Забрать одну единицу\n"
            << "6. Пополнить запас\n"
            << "0. Выход\n";
        if (!readInt("Выберите действие: ", choice, 0)) break;
        if (choice == 0) break;
        if (choice == 2) {
            warehouse.show();
            continue;
        }
        if (choice < 1 || choice > 6) {
            cout << "Выберите действие от 0 до 6\n";
            continue;
        }
        if (!readInt("Артикул: ", id, 1)) break;

        if (choice == 1) {
            if (warehouse.find(id) != nullptr) {
                cout << "Артикул уже существует.\n";
                continue;
            }
            if (!readProduct(product)) break;
            warehouse.create(id, product);
            cout << "Товар добавлен.\n";
            continue;
        }
        if (warehouse.find(id) == nullptr) {
            cout << "Товар не найден.\n";
            continue;
        }

        switch (choice) {
        case 3:
            if (!readProduct(product)) return 0;
            warehouse.update(id, product);
            cout << "Товар изменён.\n";
            break;
        case 4:
            warehouse.remove(id);
            cout << "Товар удалён.\n";
            break;
        case 5:
            if (warehouse.takeOne(id)) cout << "Одна единица выдана.\n";
            else cout << "Товар закончился.\n";
            break;
        case 6:
            if (!readInt("На сколько увеличить запас: ", amount, 1)) return 0;
            if (warehouse.addQuantity(id, amount)) cout << "Запас пополнен.\n";
            break;
        }
    }
    return 0;
}
