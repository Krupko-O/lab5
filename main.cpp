#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
using namespace std;

// Введення цілого числа в межах [minVal, maxVal]
int inputInt(const char* text, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << text;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Помилка! Введіть ціле число від " << minVal << " до " << maxVal << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Введення дійсного числа в межах [minVal, maxVal]
double inputDouble(const char* text, double minVal, double maxVal) {
    double value;
    while (true) {
        cout << text;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Помилка! Введіть число від " << minVal << " до " << maxVal << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Завдання 1: підрахунок точок у фігурі (варіант 20)
void task1() {
    double a = inputDouble("Введіть a (сторона квадрата, a > 0): ", 0.000001, 1e9);
    double r = inputDouble("Введіть r (радіус кола, 0 < r <= a/2): ", 0.000001, a / 2);
    int n = inputInt("Введіть кількість точок n: ", 1, 1000000);

    int count = 0;   // лічильник точок у фігурі
    for (int i = 1; i <= n; i++) {
        cout << "Точка " << i << ":" << endl;
        double x = inputDouble("  x = ", -1e9, 1e9);
        double y = inputDouble("  y = ", -1e9, 1e9);

        bool inCircle = (x * x + y * y <= r * r);                // у крузі
        bool inSquare = (fabs(x) <= a / 2 && fabs(y) <= a / 2);  // у квадраті

        if (inCircle) {
            if (x >= 0 && y >= 0 && y <= x) count++;   // частина в крузі
        }
        else if (inSquare) {
            if (x <= 0 && y >= -x) count++;            // частина поза кругом
        }
    }
    cout << "Кількість точок у фігурі: " << count << endl;
}

// Завдання 2: сума ряду (варіант 6), кожен третій елемент
void task2() {
    double x = inputDouble("Введіть x (0.5 <= x <= 2): ", 0.5, 2);
    int n = inputInt("Введіть n (n >= 1): ", 1, 1000000);

    double sum = 0;     // сума
    double xp = 1;      // x^(i-1)
    double sign = -1;   // (-1)^i
    double term;        // елемент ряду

    for (int i = 1; i <= n; i++) {
        term = log(xp) / (sign / x);
        if (term == 0) term = 0;        // прибираємо "-0" у виводі
        sum += term;
        if (i % 3 == 0)   // кожен третій
            cout << "Елемент " << i << " = " << term << endl;
        xp *= x;
        sign = -sign;
    }
    cout << "Сума = " << sum << endl;
}

// Завдання 3: збіжність ряду (варіант 3)
void task3() {
    double e = 1E-15;   // мала величина (збіжний ряд)
    double g = 1E+5;    // велика величина (розбіжний ряд)
    int n = 1;          // номер елемента
    double u = 0.5;     // перший елемент
    double sum = u;     // сума

    cout << fixed << setprecision(15);
    while (fabs(u) >= e && fabs(u) <= g) {
        cout << "n = " << n << "  u = " << u << "  сума = " << sum << endl;
        u = u * (n + 1) / (2.0 * n * (2 * n + 1));   // наступний елемент
        n++;
        sum += u;
    }
    cout << "n = " << n << "  u = " << u << "  сума = " << sum << endl;

    if (fabs(u) < e) cout << "Ряд збігається, сума = " << sum << endl;
    else cout << "Ряд розбігається" << endl;
    cout << defaultfloat << setprecision(6);
}

// Завдання 4: меню
int main() {

    int menu;
    do {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1 - Завдання 1 (точки у фігурі)" << endl;
        cout << "2 - Завдання 2 (сума ряду)" << endl;
        cout << "3 - Завдання 3 (збіжність ряду)" << endl;
        cout << "-1 - Вихід" << endl;
        menu = inputInt("Ваш вибір: ", -1, 3);

        switch (menu) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case -1: cout << "Вихід ..." << endl; break;
        default: cout << "Невірний номер завдання!" << endl;   // наприклад, 0
        }
    } while (menu != -1);
    return 0;
}