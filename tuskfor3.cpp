#include "tasks.h"
 
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
 
namespace {
 
// Максимальное число итераций: защита от зацикливания
constexpr std::int64_t kMaxIterations = 100000;
 
constexpr double kMachineTolerance = 1e-12;
 
// Исходное уравнение: f(x) = x - coef*cos(x) = 0
[[nodiscard]] double Function(double x, double coef) {
    return x - coef * std::cos(x);
}
 
// Производная f'(x) = 1 + coef*sin(x)
[[nodiscard]] double Derivative(double x, double coef) {
    return 1.0 + coef * std::sin(x);
}
 
// Уравнение в виде x = Phi(x) для метода простой итерации
[[nodiscard]] double Phi(double x, double coef) {
    return coef * std::cos(x);
}
 
// Проверка, что значения функции на концах отрезка разных знаков
[[nodiscard]] bool HasOppositeSigns(double f_left, double f_right) {
    return (f_left > 0.0 && f_right < 0.0) || (f_left < 0.0 && f_right > 0.0);
}
 
// Ввод вещественного числа с приглашением
[[nodiscard]] double ReadDouble(const std::string& prompt) {
    double value = 0.0;
    std::cout << prompt;
    std::cin >> value;
    return value;
}
 
// Ввод корректной погрешности
[[nodiscard]] double ReadEps() {
    double eps = ReadDouble("Введите погрешность eps (например, 1e-6): ");
    if (eps <= 0.0) {
        std::cout << "Ошибка: погрешность должна быть положительной.\n";
        eps = 0.0;
    }
    return eps;
}
 
}  
 
namespace lab3 {
 
void PrintMenu() {
    std::cout << "Лабораторная работа №3. Уравнение x - coef*cos(x) = 0\n";
    std::cout << "1 - метод простой итерации\n";
    std::cout << "2 - метод половинного деления\n";
    std::cout << "3 - метод Ньютона\n";
    std::cout << "0 - выход\n";
    std::cout << "Выберите пункт меню: ";
}
 
MenuItem ReadMenuItem() {
    int choice = 0;  // переменная низлежащего типа enum
    std::cin >> choice;
    return static_cast<MenuItem>(choice);
}
 
void RunIterationMethodTask() {
    const double coef = ReadDouble("Введите коэффициент при cos(x): ");
    const double x0 = ReadDouble("Введите начальное приближение x0: ");
    const double eps = ReadEps();
    if (eps <= 0.0) {
        return;
    }
 
    const RootResult result = SolveByIteration(coef, x0, eps);
 
    std::cout << std::fixed << std::setprecision(10);
    std::cout << "Найденный корень: x = " << result.root << "\n";
    if (result.iterations >= kMaxIterations) {
        std::cout << "Метод не сошелся за максимальное число итераций Nmax = "
                  << kMaxIterations << " (итерационный процесс расходится).\n";
    } else {
        std::cout << "Количество итераций: N = " << result.iterations << "\n";
    }
}
 
void RunBisectionMethodTask() {
    const double coef = ReadDouble("Введите коэффициент при cos(x): ");
    const double left = ReadDouble("Введите левую границу диапазона a: ");
    const double right = ReadDouble("Введите правую границу диапазона b: ");
    const double eps = ReadEps();
    if (eps <= 0.0) {
        return;
    }
 
    if (left >= right) {
        std::cout << "Ошибка: должно выполняться условие a < b.\n";
        return;
    }
    if (!HasOppositeSigns(Function(left, coef), Function(right, coef))) {
        std::cout << "Ошибка: на границах диапазона функция имеет одинаковые\n"
                  << "знаки, корень не гарантирован. Укажите другой диапазон.\n";
        return;
    }
 
    const RootResult result = SolveByBisection(coef, left, right, eps);
 
    std::cout << std::fixed << std::setprecision(10);
    std::cout << "Найденный корень: x = " << result.root << "\n";
    std::cout << "Количество итераций: N = " << result.iterations << "\n";
}
 
void RunNewtonMethodTask() {
    const double coef = ReadDouble("Введите коэффициент при cos(x): ");
    const double x0 = ReadDouble("Введите начальное приближение x0: ");
    const double eps = ReadEps();
    if (eps <= 0.0) {
        return;
    }
 
    const RootResult result = SolveByNewton(coef, x0, eps);
 
    std::cout << std::fixed << std::setprecision(10);
    std::cout << "Найденный корень: x = " << result.root << "\n";
    if (result.iterations >= kMaxIterations) {
        std::cout << "Метод не сошелся за максимальное число итераций Nmax = "
                  << kMaxIterations << ".\n";
    } else {
        std::cout << "Количество итераций: N = " << result.iterations << "\n";
    }
}
 
RootResult SolveByIteration(double coef, double x0, double eps) {
    double x = x0;
    double next = Phi(x, coef);
    std::int64_t iterations = 1;
 
    while (std::fabs(next - x) > eps && iterations < kMaxIterations) {
        x = next;
        next = Phi(x, coef);
        ++iterations;
    }
 
    return {next, iterations};
}
 
RootResult SolveByBisection(double coef, double left, double right, double eps) {
    double a = left;
    double b = right;
    std::int64_t iterations = 0;
 
    while ((b - a) > eps && iterations < kMaxIterations) {
        const double mid = 0.5 * (a + b);
        if (std::fabs(Function(mid, coef)) < kMachineTolerance) {
            a = mid;
            b = mid;
            break;
        }
        if (HasOppositeSigns(Function(a, coef), Function(mid, coef))) {
            b = mid;
        } else {
            a = mid;
        }
        ++iterations;
    }
 
    return {0.5 * (a + b), iterations};
}
 
RootResult SolveByNewton(double coef, double x0, double eps) {
    double x = x0;
    std::int64_t iterations = 0;
 
    while (iterations < kMaxIterations) {
        const double deriv = Derivative(x, coef);
        if (std::fabs(deriv) < kMachineTolerance) {
            break;
        }
        const double next = x - Function(x, coef) / deriv;
        ++iterations;
        if (std::fabs(next - x) < eps) {
            x = next;
            break;
        }
        x = next;
    }
 
    return {x, iterations};
}
 
void RunApplication() {
    bool running = true;
 
    while (running) {
        PrintMenu();
        const MenuItem item = ReadMenuItem();
 
        switch (item) {
            case MenuItem::kIterationMethod:
                RunIterationMethodTask();
                break;
            case MenuItem::kBisectionMethod:
                RunBisectionMethodTask();
                break;
            case MenuItem::kNewtonMethod:
                RunNewtonMethodTask();
                break;
            case MenuItem::kExit:
                running = false;
                break;
            default:
                std::cout << "Неверный пункт меню! Введите число от 0 до 3.\n";
                break;
        }
    }
 
    std::cout << "Работа программы завершена.\n";
}
 
}  
