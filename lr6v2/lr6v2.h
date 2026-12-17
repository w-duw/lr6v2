#pragma once
// Лабораторна робота 6 (ЛР 6.5 — тестування коду), варіант 2
// Безощук П. А., група КН-726
//
//        { sum_{i=1}^{n-1} sum_{j=1}^{n} (x - i + j),  x < 0
//   y =  {
//        { sum_{i=0}^{n-1} x / i,                      x >= 0
//
// Доданок x / i при i = 0 не визначений (ділення на нуль),
// тому для x >= 0 підсумовування виконується з i = 1.
// Обмеження: n — ціле, n >= 2 (інакше сума за i від 1 до n-1 порожня).

#include <string>
#include <vector>
#include <utility>

// Перевіряє, що останнє введення з клавіатури коректне (число без зайвих символів).
void checkValidInput();

// Перевіряє обмеження на n: n >= 2.
void checkValidParams(int n);

// Перевіряє діапазон: start <= end, step > 0.
void checkValidRange(double start, double end, double step);

// Обчислює y для одного значення x.
double calculate(double x, int n);

// Обчислює y для кожного x від start до end з кроком step.
std::vector<std::pair<double, double>> calculateRange(double start, double end, double step, int n);

// Записує результати у текстовий файл.
void saveResults(const std::string& fileName, int n,
                 const std::vector<std::pair<double, double>>& results);
