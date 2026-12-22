#include <iostream>
#include <iomanip>
#include <limits>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите количество элементов (1-1000): ";

    while (!(cin >> n)) {
        cout << "Ошибка ввода! Введите целое число: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    while (n < 1 || n > 1000) {
        cout << "Ошибка: количество должно быть от 1 до 1000." << endl;
        cout << "Повторите ввод: ";

        while (!(cin >> n)) {
            cout << "Ошибка ввода! Введите целое число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    long long a = 0, b = 1;

    cout << "Использовать начальные значения [0, 1]? (1 - да, 0 - свои): ";

    int choice;
    while (!(cin >> choice) || (choice != 0 && choice != 1)) {
        cout << "Ошибка! Введите 1 или 0: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (choice == 0) {
        cout << "Введите первое начальное значение: ";

        while (!(cin >> a)) {
            cout << "Ошибка ввода! Введите целое число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Введите второе начальное значение: ";

        while (!(cin >> b)) {
            cout << "Ошибка ввода! Введите целое число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    long long fib[1000];
    fib[0] = a;

    if (n > 1) {
        fib[1] = b;
    }

    bool overflow = false;

    long long maxVal = numeric_limits<long long>::max();
    long long minVal = numeric_limits<long long>::min();

    for (int i = 2; i < n; i++) {
        if ((fib[i - 1] > 0 && fib[i - 2] > maxVal - fib[i - 1]) ||
            (fib[i - 1] < 0 && fib[i - 2] < minVal - fib[i - 1])) {
            overflow = true;
            n = i;
            break;
        }

        fib[i] = fib[i - 1] + fib[i - 2];
    }

    double sum = 0;

    for (int i = 0; i < n; i++) {
        sum += static_cast<double>(fib[i]);
    }

    double avg = sum / n;

    cout << fixed;

    cout << "Последовательность: ";
    cout << setprecision(0);

    for (int i = 0; i < n; i++) {
        if (i > 0) {
            cout << ",";
        }
        cout << fib[i];
    }

    cout << endl;

    cout << "Сумма: " << setprecision(0) << sum << endl;
    cout << "Среднее: " << setprecision(2) << avg << endl;

    if (overflow) {
        cout << "Внимание: произошло переполнение, последовательность обрезана до "
             << n << " элементов." << endl;
    }

    return 0;
}
