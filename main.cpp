#include <iostream>
#include <vector>
#include <climits>
#include <string>
#include <iomanip>
#include <functional>

using namespace std;

// Структура для хранения результата
struct Result {
    long long operations;
    string bracketing;
};

// Жадный алгоритм: выбираем на каждом шаге пару соседних матриц,
// умножение которых требует минимального количества операций
Result greedyMatrixChain(vector<int> dims) {
    int n = dims.size() - 1; // количество матриц

    if (n == 1) {
        return {0, "A1"};
    }

    // Создаем массив для хранения текущих матриц
    vector<string> matrices;
    vector<int> currentDims = dims;

    // Инициализация названий матриц
    for (int i = 1; i <= n; i++) {
        matrices.push_back("A" + to_string(i));
    }

    long long totalOperations = 0;

    cout << "\n=== Процесс жадного алгоритма ===\n";

    // Пока есть что объединять
    while (matrices.size() > 1) {
        int minCost = INT_MAX;
        int minIndex = -1;

        // Находим пару соседних матриц с минимальной стоимостью умножения
        for (int i = 0; i < matrices.size() - 1; i++) {
            int cost = currentDims[i] * currentDims[i + 1] * currentDims[i + 2];

            cout << "Шаг " << (n - matrices.size() + 1) << ": ";
            cout << "Стоимость умножения (" << matrices[i] << " × " << matrices[i + 1] << ") = ";
            cout << currentDims[i] << " × " << currentDims[i + 1] << " × " << currentDims[i + 2];
            cout << " = " << cost << "\n";

            if (cost < minCost) {
                minCost = cost;
                minIndex = i;
            }
        }

        // Выполняем "умножение" матриц с минимальной стоимостью
        cout << "\n>>> Выбрано: (" << matrices[minIndex] << " × " << matrices[minIndex + 1]
             << ") с стоимостью " << minCost << "\n";

        totalOperations += minCost;

        // Объединяем две матрицы
        string newMatrix = "(" + matrices[minIndex] + " × " + matrices[minIndex + 1] + ")";

        // Обновляем массивы
        matrices[minIndex] = newMatrix;
        matrices.erase(matrices.begin() + minIndex + 1);
        currentDims.erase(currentDims.begin() + minIndex + 1);

        cout << "Результат: " << newMatrix << "\n";
        cout << "Накопленная стоимость: " << totalOperations << "\n\n";
    }

    return {totalOperations, matrices[0]};
}

// Динамическое программирование для сравнения (оптимальное решение)
Result optimalMatrixChain(vector<int> dims) {
    int n = dims.size() - 1;

    if (n == 1) {
        return {0, "A1"};
    }

    // dp[i][j] - минимальное количество операций для умножения матриц от i до j
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
    // split[i][j] - оптимальная точка разбиения для матриц от i до j
    vector<vector<int>> split(n + 1, vector<int>(n + 1, 0));

    // Длина цепочки
    for (int len = 2; len <= n; len++) {
        for (int i = 1; i <= n - len + 1; i++) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;

            // Пробуем все возможные точки разбиения
            for (int k = i; k < j; k++) {
                long long cost = dp[i][k] + dp[k + 1][j] +
                                 (long long)dims[i - 1] * dims[k] * dims[j];

                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }

    // Восстановление расстановки скобок
    function<string(int, int)> buildBracketing = [&](int i, int j) -> string {
        if (i == j) {
            return "A" + to_string(i);
        }

        int k = split[i][j];
        string left = buildBracketing(i, k);
        string right = buildBracketing(k + 1, j);

        return "(" + left + " × " + right + ")";
    };

    return {dp[1][n], buildBracketing(1, n)};
}

// Вывод информации о матрицах
void printMatrixInfo(const vector<int>& dims) {
    cout << "Размерности матриц:\n";
    for (int i = 0; i < dims.size() - 1; i++) {
        cout << "A" << (i + 1) << ": " << dims[i] << " × " << dims[i + 1] << "\n";
    }
    cout << "\n";
}

// Функция тестирования
void runTest(const string& testName, vector<int> dims) {
    cout << "\n";
    cout << "╔═══════════════════════════════════════════════════════════╗\n";
    cout << "║  " << left << setw(55) << testName << "  ║\n";
    cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    printMatrixInfo(dims);

    // Жадный алгоритм
    cout << "┌─────────────────────────────────┐\n";
    cout << "│   ЖАДНЫЙ АЛГОРИТМ              │\n";
    cout << "└─────────────────────────────────┘\n";
    Result greedyResult = greedyMatrixChain(dims);

    cout << "\n┌─────────────────────────────────┐\n";
    cout << "│   ОПТИМАЛЬНОЕ РЕШЕНИЕ (ДП)     │\n";
    cout << "└─────────────────────────────────┘\n";
    Result optimalResult = optimalMatrixChain(dims);

    // Вывод результатов
    cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    cout << "║                      РЕЗУЛЬТАТЫ                           ║\n";
    cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    cout << "Жадный алгоритм:\n";
    cout << "  Расстановка скобок: " << greedyResult.bracketing << "\n";
    cout << "  Количество операций: " << greedyResult.operations << "\n\n";

    cout << "Оптимальное решение:\n";
    cout << "  Расстановка скобок: " << optimalResult.bracketing << "\n";
    cout << "  Количество операций: " << optimalResult.operations << "\n\n";

    double ratio = (double)greedyResult.operations / optimalResult.operations * 100;
    cout << "Качество жадного алгоритма: " << fixed << setprecision(2) << ratio << "%";

    if (greedyResult.operations == optimalResult.operations) {
        cout << " ✓ ОПТИМАЛЬНО!\n";
    } else {
        cout << " (отклонение: +" << fixed << setprecision(2)
             << (ratio - 100) << "%)\n";
    }

    cout << "\n" << string(63, '=') << "\n";
}

int main() {
    cout << "╔═══════════════════════════════════════════════════════════╗\n";
    cout << "║      ЖАДНЫЙ АЛГОРИТМ РАССТАНОВКИ СКОБОК В МАТРИЦАХ       ║\n";
    cout << "║              (Умножение цепочки матриц)                   ║\n";
    cout << "╚═══════════════════════════════════════════════════════════╝\n";

    // Тест 1: Простой случай
    runTest("ТЕСТ 1: Простая цепочка из 4 матриц",
            {10, 20, 30, 40, 30});

    // Тест 2: Случай, где жадный алгоритм дает оптимум
    runTest("ТЕСТ 2: Монотонно убывающие размеры",
            {100, 50, 25, 10, 5});

    // Тест 3: Случай, где жадный алгоритм не оптимален
    runTest("ТЕСТ 3: Неблагоприятный случай для жадного алгоритма",
            {5, 50, 3, 50, 5});

    // Тест 4: Длинная цепочка
    runTest("ТЕСТ 4: Длинная цепочка матриц",
            {10, 5, 20, 15, 10, 25, 5});

    // Тест 5: Две матрицы
    runTest("ТЕСТ 5: Минимальный случай (2 матрицы)",
            {10, 20, 30});

    // Интерактивный режим
    cout << "\n╔═══════════════════════════════════════════════════════════╗\n";
    cout << "║              ИНТЕРАКТИВНЫЙ РЕЖИМ                          ║\n";
    cout << "╚═══════════════════════════════════════════════════════════╝\n\n";

    char choice;
    cout << "Хотите ввести свои размерности? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        int n;
        cout << "Введите количество матриц: ";
        cin >> n;

        vector<int> dims(n + 1);
        cout << "Введите " << (n + 1) << " размерностей:\n";
        cout << "(для n матриц нужно n+1 число: p0, p1, ..., pn,\n";
        cout << " где матрица Ai имеет размер p(i-1) × pi)\n";

        for (int i = 0; i <= n; i++) {
            cout << "p" << i << ": ";
            cin >> dims[i];
        }

        runTest("ПОЛЬЗОВАТЕЛЬСКИЙ ТЕСТ", dims);
    }

    cout << "\nПрограмма завершена.\n";

    return 0;
}