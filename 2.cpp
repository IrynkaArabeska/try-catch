#include <iostream> // Додає підтримку стандартного вводу/виводу, таких як std::cin, std::cout, std::cerr
#include <string> // Додає підтримку стандартного класу рядків std::string
#include <iomanip> // Додає підтримку маніпуляторів вводу/виводу для форматування, таких як std::setprecision
#include <limits> // Додає підтримку числових меж, таких як std::numeric_limits
#include <stdexcept> // Для використання std::runtime_error
#define NOMINMAX // Запобігає конфлікту з макросами min і max
#include <windows.h> // Додає підтримку функцій Windows API, таких як MessageBoxA
using namespace std; // Дозволяє використовувати стандартні функції та типи без префіксу std::

// === Клас Computer (Комп'ютер) ===
class Computer {
public:
	// Поля класу (7+ полів різних типів)
	string Manufacturer;       // Виробник (string)
	string Model;              // Модель (string)
	int RAM_GB;                // Об'єм оперативної пам'яті (int)
	double ProcessorFrequency; // Тактова частота процесора (double)
	int SSD_Capacity_GB;       // Об'єм SSD (int)
	bool HasDedicatedGPU;      // Наявність дискретної відеокарти (bool)
	double PriceUSD;           // Ціна в доларах (double)
	float Weight_kg;           // Вага (float)

	// Конструктор за замовчуванням
	Computer()
		: Manufacturer(""), Model(""), RAM_GB(0),
		ProcessorFrequency(0.0), SSD_Capacity_GB(0), HasDedicatedGPU(false),
		PriceUSD(0.0), Weight_kg(0.0f) {
	}

	// Метод для обчислення кінцевої ціни з урахуванням ПДВ (VAT)
	double CalculatePriceWithVAT(double vatRate = 0.20) const {
		if (PriceUSD <= 0) {
			throw runtime_error("Ціна повинна бути більшою за нуль для розрахунку ПДВ.");
		}
		if (vatRate < 0 || vatRate >= 1) {
			throw runtime_error("Ставка ПДВ має бути у діапазоні від 0 до 1.");
		}
		// Кінцева ціна = Ціна * (1 + Ставка ПДВ)
		return PriceUSD * (1.0 + vatRate);
	}
};

// === Допоміжні функції ===
// Оголошення функцій перед main(), щоб компілятор знав про них.

// Функція для відображення повідомлення про помилку
void ShowErrorMessage(const string& message) {
	MessageBoxA(NULL, message.c_str(), "Помилка вводу/обробки", MB_OK | MB_ICONERROR);
}

// Функція для безпечного вводу цілого числа
int SafeInputInt(const string& prompt, bool nonNegative = true) {
	int value;
	while (true) {
		cout << prompt;
		cin >> value;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			ShowErrorMessage("Невірний ввід! Введіть коректне ціле число.");
		}
		else {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			if (nonNegative && value < 0) {
				ShowErrorMessage("Значення не може бути від'ємним.");
			}
			else {
				return value;
			}
		}
	}
}

// Функція для безпечного вводу числа з плаваючою комою
double SafeInputDouble(const string& prompt, bool positive = true) {
	double value;
	while (true) {
		cout << prompt;
		cin >> value;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			ShowErrorMessage("Невірний ввід! Введіть коректне число.");
		}
		else {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			if (positive && value <= 0.0) {
				ShowErrorMessage("Значення повинно бути позитивним.");
			}
			else {
				return value;
			}
		}
	}
}

// Функція для безпечного вводу булевого значення (1 або 0)
bool SafeInputBool(const string& prompt) {
	int value;
	while (true) {
		// Використовуємо SafeInputInt без перевірки на невід'ємність, щоб дозволити 0
		value = SafeInputInt(prompt, false);
		if (value == 1 || value == 0) {
			return static_cast<bool>(value);
		}
		else {
			ShowErrorMessage("Невірний ввід! Введіть 1 або 0.");
		}
	}
}

// === Головна функція ===
int main() {
	// Налаштування консолі для підтримки кирилиці
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	Computer myComputer; // Створюємо об'єкт класу Computer

	// Введення даних
	cout << " === Введення даних про комп'ютер ===\n";

	cout << " Введiть назву виробника: ";
	getline(cin, myComputer.Manufacturer);
	cout << " Введiть модель: ";
	getline(cin, myComputer.Model);

	// Використовуємо SafeInputInt
	myComputer.RAM_GB = SafeInputInt(" Введiть об'єм оперативної пам'яті (ГБ): ");
	myComputer.SSD_Capacity_GB = SafeInputInt(" Введiть об'єм SSD (ГБ): ");

	// Використовуємо SafeInputDouble
	myComputer.ProcessorFrequency = SafeInputDouble(" Введiть тактову частоту (ГГц): ");
	myComputer.PriceUSD = SafeInputDouble(" Введiть базову цiну ($): ");

	// Для float Weight_kg використовуємо SafeInputDouble і приводимо тип
	myComputer.Weight_kg = (float)SafeInputDouble(" Введiть вагу (кг): ", true);

	// Використовуємо SafeInputBool
	myComputer.HasDedicatedGPU = SafeInputBool(" Чи є дискретна вiдеокарта? (1-Так, 0-Нi): ");

	// --- Виведення результатів ---
	cout << "------------------------------------------------\n";
	cout << "\n Данi про об`єкт 'Комп'ютер':\n";
	cout << "------------------------------------------------\n";

	cout << " Виробник: " << myComputer.Manufacturer << '\n';
	cout << " Модель: " << myComputer.Model << '\n';
	cout << " RAM: " << myComputer.RAM_GB << " ГБ\n";

	// Виведення з форматуванням
	cout << " Частота процесора: " << fixed << setprecision(2) << myComputer.ProcessorFrequency << " ГГц\n";
	cout << " Об'єм SSD: " << myComputer.SSD_Capacity_GB << " ГБ\n";
	cout << " Вага: " << fixed << setprecision(2) << myComputer.Weight_kg << " кг\n";
	cout << " Дискретна GPU: " << (myComputer.HasDedicatedGPU ? "Так" : "Ні") << '\n';
	cout << " Базова ціна: " << fixed << setprecision(2) << myComputer.PriceUSD << " $\n";

	try {
		// Виклик методу та виведення результату з обробкою виключень
		cout << " Кінцева ціна (з ПДВ 20%): " << fixed << setprecision(2)
			<< myComputer.CalculatePriceWithVAT(0.20) << " $\n";
	}
	catch (const runtime_error& e) {
		// Обробка виключення і відображення повідомлення про помилку
		ShowErrorMessage(e.what());
	}

	cout << "------------------------------------------------\n";
	system("pause");
	return 0;
}