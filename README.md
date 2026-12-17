# lr6v2 — обчислення системи виразів (варіант 2)

Лабораторна робота 6, Безощук П. А., група КН-726.

Програма обчислює

```
       { sum_{i=1}^{n-1} sum_{j=1}^{n} (x - i + j),  x < 0
  y =  {
       { sum_{i=0}^{n-1} x / i,                      x >= 0
```

для всіх x з діапазону [start; end] з кроком h і записує результати у `results.txt`.
Доданок x / i при i = 0 не визначений (ділення на нуль), тому друга сума рахується з i = 1.
Обмеження: n — ціле, n >= 2; h > 0; start <= end.

## Структура

- `lr6v2/` — консольна програма C++ (функції `checkValidInput`, `checkValidParams`, `checkValidRange`, `calculate`, `calculateRange`, `saveResults`, обробка винятків).
- `UnitTests.lr6v2/` — модульні тести (Native Unit Test Project, Microsoft CppUnitTestFramework), 14 тестів.
- `lr6v2.sln` — рішення Visual Studio.

## Запуск

Відкрити `lr6v2.sln` у Visual Studio → Build Solution (Ctrl+Shift+B) → запустити проєкт `lr6v2`.
Тести: Test → Test Explorer → Run All.
