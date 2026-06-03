#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

// Структура товара
struct Product
{
    string name;
    int quantity;
    double price;
    double totalPrice;
};

// Проверка корректного ввода числа
int inputInt(string message)
{
    int value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (cin.fail() || value < 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Ошибка! Введите корректное число.\n";
        }
        else
        {
            cin.ignore();
            return value;
        }
    }
}

// Проверка корректного ввода decimal числа
double inputDouble(string message)
{
    double value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (cin.fail() || value < 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Ошибка! Введите корректное число.\n";
        }
        else
        {
            cin.ignore();
            return value;
        }
    }
}

// Добавление товара
void addProducts(vector<Product>& products)
{
    int n = inputInt("Сколько товаров добавить? ");

    for (int i = 0; i < n; i++)
    {
        Product p;

        cout << "\nТовар #" << i + 1 << endl;

        cout << "Введите название товара: ";
        getline(cin, p.name);

        p.quantity = inputInt("Введите количество: ");

        p.price = inputDouble("Введите цену за единицу: ");

        // Расчет стоимости
        p.totalPrice = p.quantity * p.price;

        products.push_back(p);

        cout << "Товар успешно добавлен!\n";
    }
}

// Вывод товаров
void showProducts(const vector<Product>& products)
{
    if (products.empty())
    {
        cout << "\nСписок товаров пуст.\n";
        return;
    }

    double warehouseTotal = 0;

    cout << "\n===== СПИСОК ТОВАРОВ =====\n";

    for (size_t i = 0; i < products.size(); i++)
    {
        cout << "\nТовар #" << i + 1 << endl;

        cout << "Название: " << products[i].name << endl;
        cout << "Количество: " << products[i].quantity << endl;
        cout << "Цена: " << products[i].price << endl;
        cout << "Стоимость: " << products[i].totalPrice << endl;

        warehouseTotal += products[i].totalPrice;
    }

    cout << "\nОбщая стоимость склада: "
        << warehouseTotal << endl;
}

// Поиск товара
void searchProduct(const vector<Product>& products)
{
    if (products.empty())
    {
        cout << "\nСписок товаров пуст.\n";
        return;
    }

    string searchName;

    cout << "\nВведите название товара для поиска: ";
    getline(cin, searchName);

    bool found = false;

    for (const auto& p : products)
    {
        if (p.name == searchName)
        {
            cout << "\nТовар найден!\n";

            cout << "Название: " << p.name << endl;
            cout << "Количество: " << p.quantity << endl;
            cout << "Цена: " << p.price << endl;
            cout << "Стоимость: " << p.totalPrice << endl;

            found = true;
        }
    }

    if (!found)
    {
        cout << "Товар не найден.\n";
    }
}

// Сохранение в файл
void saveToFile(const vector<Product>& products)
{
    ofstream file("warehouse.txt");

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла.\n";
        return;
    }

    double warehouseTotal = 0;

    file << "===== СПИСОК ТОВАРОВ =====\n";

    for (const auto& p : products)
    {
        file << "\nНазвание: " << p.name << endl;
        file << "Количество: " << p.quantity << endl;
        file << "Цена: " << p.price << endl;
        file << "Стоимость: " << p.totalPrice << endl;

        warehouseTotal += p.totalPrice;
    }

    file << "\nОбщая стоимость склада: "
        << warehouseTotal << endl;

    file.close();

    cout << "\nДанные успешно сохранены в файл warehouse.txt\n";
}

// Главное меню
void menu()
{
    vector<Product> products;

    int choice;

    do
    {
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Добавить товар\n";
        cout << "2. Показать все товары\n";
        cout << "3. Поиск товара\n";
        cout << "4. Сохранить в файл\n";
        cout << "5. Выход\n";

        choice = inputInt("Выберите пункт меню: ");

        switch (choice)
        {
        case 1:
            addProducts(products);
            break;

        case 2:
            showProducts(products);
            break;

        case 3:
            searchProduct(products);
            break;

        case 4:
            saveToFile(products);
            break;

        case 5:
            cout << "\nПрограмма завершена.\n";
            break;

        default:
            cout << "Неверный пункт меню.\n";
        }

    } while (choice != 5);
}

int main()
{
    setlocale(LC_ALL, "Russian");

    menu();

    return 0;
}