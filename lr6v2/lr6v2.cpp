// Лабораторна робота 6 (ЛР 6.5 — тестування коду), варіант 2
// Безощук П. А., група КН-726

#include "lr6v2.h"

#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>
#include <limits>
#include <cmath>
#include <cctype>

using namespace std;

void checkValidInput()
{
    // Помилка читання (наприклад, введено букву) або зайві символи після числа
    // (наприклад, "2.5" або "3abc" для цілого n).
    bool extraChars = false;
    if (!cin.fail()) {
        int next = cin.peek();
        extraChars = (next != EOF && next != '\n' && !isspace(next));
    }

    if (cin.fail() || extraChars) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Incorrect input: a number was expected");
    }
}

void checkValidParams(int n)
{
    if (n < 2) {
        throw invalid_argument("Input correct data: n must be >= 2");
    }
}

void checkValidRange(double start, double end, double step)
{
    if (step <= 0) {
        throw invalid_argument("Input correct data: step must be > 0");
    }
    if (start > end) {
        throw invalid_argument("Input correct data: start must be <= end");
    }
}

double calculate(double x, int n)
{
    checkValidParams(n);

    double y = 0.0;

    if (x < 0) {
        for (int i = 1; i <= n - 1; i++) {
            for (int j = 1; j <= n; j++) {
                y += x - i + j;
            }
        }
    }
    else {
        for (int i = 1; i <= n - 1; i++) {   // i = 0 пропущено: x / 0 не визначено
            y += x / i;
        }
    }

    return y;
}

vector<pair<double, double>> calculateRange(double start, double end, double step, int n)
{
    checkValidRange(start, end, step);
    checkValidParams(n);

    vector<pair<double, double>> results;
    // Кількість кроків рахуємо заздалегідь, щоб уникнути накопичення похибки double.
    int count = static_cast<int>(floor((end - start) / step + 1e-9));
    for (int k = 0; k <= count; k++) {
        double x = start + k * step;
        results.push_back(make_pair(x, calculate(x, n)));
    }
    return results;
}

void saveResults(const string& fileName, int n, const vector<pair<double, double>>& results)
{
    ofstream out(fileName);
    if (!out.is_open()) {
        throw runtime_error("Cannot open file " + fileName);
    }
    out << "n = " << n << "\n";
    out << fixed << setprecision(4);
    for (const auto& r : results) {
        out << "x = " << setw(10) << r.first << "   y = " << setw(14) << r.second << "\n";
    }
}

int main()
{
    int n;
    double start, end, step;

    try {
        cout << "Input n (n >= 2): ";
        cin >> n;
        checkValidInput();
        checkValidParams(n);

        cout << "Input start of range x: ";
        cin >> start;
        checkValidInput();

        cout << "Input end of range x: ";
        cin >> end;
        checkValidInput();

        cout << "Input step h (h > 0): ";
        cin >> step;
        checkValidInput();
        checkValidRange(start, end, step);

        vector<pair<double, double>> results = calculateRange(start, end, step, n);

        cout << fixed << setprecision(4);
        for (const auto& r : results) {
            cout << "x = " << setw(10) << r.first << "   y = " << setw(14) << r.second << endl;
        }

        saveResults("results.txt", n, results);
        cout << "Results saved to results.txt" << endl;
    }
    catch (const invalid_argument& ex) {
        cout << ex.what() << endl;
        return -1;
    }
    catch (const exception& ex) {
        cout << "Error: " << ex.what() << endl;
        return -2;
    }
    catch (...) {
        cout << "Unknown error" << endl;
        return -3;
    }

    return 0;
}
