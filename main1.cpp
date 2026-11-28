#include <iostream>
#include <cmath>
#include <iomanip>
#include <windows.h> // Для SetConsoleCP и SetConsoleOutputCP

using namespace std;

// Задание 1: Сумма чисел от 1 до n, кратных 5 и не кратных m
void task1() {
    int n = 0, m = 0;
    cout << "\n--- Задание 1 ---\n";
    cout << "Введите натуральные числа n и m (m < n): ";
    cin >> n >> m;

    if (m >= n || n <= 0 || m <= 0) {
        cout << "Ошибка: должны выполняться условия n > 0, m > 0 и m < n.\n";
        return;
    }

    long long sum = 0;
    for (int i = 1; i <= n; ++i) {
        if (i % 5 == 0 && i % m != 0) {
            sum += i;
        }
    }
    cout << "Сумма чисел от 1 до " << n << ", кратных 5 и не кратных " << m << ": " << sum << "\n";
}

// Задание 2: Вычисление выражения S
void task2() {
    double a = 0.0;
    cout << "\n--- Задание 2 ---\n";
    cout << "Введите вещественное значение a: ";
    cin >> a;

    double s = 0.0;
    if (a >= 0.0) {
        double prod = 1.0;
        // Ветвь a >= 0: i = 2, 4, 6, 8
        for (int i = 2; i <= 8; i += 2) {
            prod *= (i * i);
        }
        s = prod - a;
    } else {
        double prod = 1.0;
        // Ветвь a < 0: i = 3, 6, 9
        for (int i = 3; i <= 9; i += 3) {
            prod *= (i - 2.0);
        }
        s = prod;
    }

    cout << "Результат S = " << fixed << setprecision(6) << s << "\n";
}

// Задание 3: Табулирование функции и суммы ряда
void task3() {
    cout << "\n--- Задание 3 ---\n";
    const double x_start = 0.0;
    const double x_end = 1.0;
    const double h = 0.2;
    const double eps = 1e-6;

    // Шапка таблицы
    cout << left 
         << setw(10) << "x" 
         << setw(16) << "Y(x)" 
         << setw(16) << "S(x)" 
         << setw(8) << "N" << "\n";

    int steps = static_cast<int>(round((x_end - x_start) / h));

    for (int step = 0; step <= steps; ++step) {
        double x = x_start + step * h;

        // Точное значение Y(x) = cos(2x)
        double y_val = cos(2.0 * x);

        // Расчет ряда Тейлора: S(x) = 1 - (2x)^2/2! + (2x)^4/4! - ...
        double prev_term = 1.0; // A_0
        double sum = prev_term;
        int n = 0;

        if (x > 0.0) {
            while (true) {
                n++;
                // Коэффициент перехода k = - (2x)^2 / ((2n-1)*(2n))
                double k = -1.0 * (2.0 * x * 2.0 * x) / ((2.0 * n - 1.0) * (2.0 * n));
                double current_term = prev_term * k;

                if (fabs(current_term) < eps) {
                    break;
                }
                sum += current_term;
                prev_term = current_term;
            }
        }

        cout << left << fixed
             << setw(10) << setprecision(2) << x
             << setw(16) << setprecision(6) << y_val
             << setw(16) << setprecision(6) << sum
             << setw(8) << n << "\n";
    }
}

// Вспомогательная функция для Задания 4
double calcSeries(double x, int k) {
    double sum = 1.0; // Первый член (i=0)
    double term = 1.0;
    
    for (int i = 1; i <= k; ++i) {
        // A_i = A_{i-1} * (-x^2) / ((2i-1)*(2i))
        term *= (-1.0 * x * x) / ((2.0 * i - 1.0) * (2.0 * i));
        sum += term;
    }
    return sum;
}

// Задание 4: Вычисление y для нескольких n
void task4() {
    cout << "\n--- Задание 4 ---\n";
    char repeat_n = 'y';
    
    while (repeat_n == 'y' || repeat_n == 'Y') {
        int n = 0;
        double x = 0.0;
        
        cout << "\nВведите натуральное число n (количество слагаемых): ";
        cin >> n;
        cout << "Введите значение x: ";
        cin >> x;

        if (n <= 0) {
            cout << "Ошибка: число n должно быть натуральным (n > 0).\n";
        } else {
            if (n >= 3) {
                cout << "Промежуточное значение (3 слагаемых): "
                     << fixed << setprecision(6) << calcSeries(x, 3) << "\n";
            }
            if (n >= 5) {
                cout << "Промежуточное значение (5 слагаемых): "
                     << fixed << setprecision(6) << calcSeries(x, 5) << "\n";
            }
            if (n >= 10) {
                cout << "Промежуточное значение (10 слагаемых): "
                     << fixed << setprecision(6) << calcSeries(x, 10) << "\n";
            }

            double y = calcSeries(x, n);
            cout << "Итоговое значение y для n = " << n << ": " 
                 << fixed << setprecision(6) << y << "\n";
        }

        cout << "Вычислить для других значений? (y/n): ";
        cin >> repeat_n;
    }
}

int main() {
    // Принудительно устанавливаем кодировку UTF-8 для консоли Windows
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char cont = 'y';

    while (cont == 'y' || cont == 'Y') {
        int choice = 0;
        cout << "\n===================================================\n";
        cout << "Лабораторная работа №2 (Вариант 12)\n";
        cout << "Выберите номер задания (1, 2, 3 или 4): ";
        cin >> choice;

        switch (choice) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 4: task4(); break;
            default: cout << "Неверный номер задания! Введите число от 1 до 4.\n"; break;
        }

        cout << "\nПродолжить работу с программой? (y/n): ";
        cin >> cont;
    }

    cout << "Работа программы завершена.\n";
    return 0;
}
