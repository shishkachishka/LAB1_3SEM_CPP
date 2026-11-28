#ifndef TASKS_H
#define TASKS_H
 
#include <cstdint>
 
namespace lab3 {
 
// Пункты интерактивного меню
enum class MenuItem : int {
    kExit = 0,
    kIterationMethod = 1,
    kBisectionMethod = 2,
    kNewtonMethod = 3
};
 
// Результат работы численного метода: найденный корень и количество выполненных итераций цикла
struct RootResult {
    double root;
    std::int64_t iterations;
};
 
// Организация цикла работы всего приложения
void RunApplication();
 
// Вывод меню и чтение выбранного пункта
void PrintMenu();
[[nodiscard]] MenuItem ReadMenuItem();
 
// Задания: запрос данных, вызов метода, вывод результата
void RunIterationMethodTask();
void RunBisectionMethodTask();
void RunNewtonMethodTask();
 
// Численные методы (без ввода/вывода)
[[nodiscard]] RootResult SolveByIteration(double coef, double x0, double eps);
[[nodiscard]] RootResult SolveByBisection(double coef, double left, double right, double eps);
[[nodiscard]] RootResult SolveByNewton(double coef, double x0, double eps);
 
}  
