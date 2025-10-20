#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <stdexcept> // Додано для std::runtime_error
#define NOMINMAX
#include <windows.h> // Для MessageBoxA та налаштування консолі
using namespace std;

// Клас Book для зберігання інформації про книжку
class Book
{
private:
    string title;  
    float price;  
    int quantity;  

public:
    // Конструктор ініціалізації з параметрами 
    Book(string tt, float pe, int pr) : title(tt), price(pe), quantity(pr) { }

    // Метод для введення/зміни даних користувачем
    void Input()
    {
        // Очищення буфера перед введенням рядка 
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n\nВведіть назву книжки: ";
        getline(cin, title);

        // Введення ціни з обробкою винятків 
        while (true) {
            cout << "Введіть ціну (грн): ";
            try {
                cin >> price;
                if (cin.fail() || price <= 0) {
                    throw runtime_error("Ціна повинна бути додатнім дійсним числом.");
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаємо буфер
                break;
            }
            catch (const runtime_error& e) {
                cin.clear(); // Очищення помилки вводу
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищення буфера
                MessageBoxA(NULL, e.what(), "Помилка вводу", MB_OK | MB_ICONERROR);
            }
        }

        // Введення кількості з обробкою винятків 
        while (true) {
            cout << "Введіть кількість: ";
            try {
                cin >> quantity;
                if (cin.fail() || quantity < 0) {
                    throw runtime_error("Кількість повинна бути невід'ємним цілим числом.");
                }

                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаємо буфер
                break;
            }
            catch (const runtime_error& e) {
                cin.clear(); // Очищення помилки вводу
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищення буфера
                MessageBoxA(NULL, e.what(), "Помилка вводу", MB_OK | MB_ICONERROR);
            }
        }
    }

    // Метод для виведення вмісту об'єкту на екран 
    void Output() const
    {
        cout << fixed << setprecision(2); // Для форматування ціни та суми
        cout << "Назва - " << title
            << ", Ціна - " << price << " грн."
            << ", Кількість - " << quantity
            << ", Сума продажу - " << calculateTotalSale() << " грн."; // Виклик методу для суми
    }

    // Метод для обчислення загальної суми продажу 
    double calculateTotalSale() const
    {
        // Обчислення суми (Price * Quantity)
        return quantity * price;
    }

};

int main()
{
    // Налаштування кодування консолі для підтримки кирилиці
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Використовуємо дані для книжки
    Book first("Кобзар", 150.75, 10);

    cout << "Початкові дані об'єкта 'Книжка':" << endl;
    first.Output(); // Виводимо дані об'єкта 

    first.Input(); // Вводимо нові дані з консолі 

    cout << "\n\nОновлені дані об'єкта 'Книжка':" << endl;
    first.Output(); // Виводимо оновлені дані 

    cout << endl << endl;

    cout << endl << endl;
    system("pause"); // Затримка виконання програми до натискання клавіші 
    return 0;
}