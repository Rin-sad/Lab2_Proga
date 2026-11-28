#define NOMINMAX
#include <iostream>
#include <array>
#include <random>
#include <chrono>
#include <cmath>
#include <utility>
#include <limits>
#include <windows.h>
#include <clocale>

using namespace std;

constexpr int N = 100;
using Array = array<int, N>;
using Clock = chrono::steady_clock;

// Время в наносекундах.
double elapsed(Clock::time_point start) {
    return chrono::duration<double, nano>(Clock::now() - start).count();
}

// Очистка ошибочного ввода.
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Вывод массива.
void printArray(const Array& a) {
    for (int i = 0; i < N; i++) {
        cout << a[i] << ' ';
    }
    cout << '\n';
}

// Случайное заполнение от -99 до 99.
void fillRandom(Array& a, mt19937& gen) {
    uniform_int_distribution<int> dist(-99, 99);

    for (int i = 0; i < N; i++) {
        a[i] = dist(gen);
    }
}

// Ручное заполнение.
// Возвращает true, если удалось ввести все 100 чисел.
bool fillManual(Array& a) {
    cout << "Введите " << N << " целых чисел:\n";

    for (int i = 0; i < N; i++) {
        if (!(cin >> a[i])) {
            cout << "Ошибка ввода. Массив не изменён.\n";
            clearInput();
            return false;
        }
    }

    return true;
}

// 1. Пузырьковая сортировка.
void bubbleSort(Array& a) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
            }
        }
    }
}

// 2. Сортировка вставками.
void insertionSort(Array& a) {
    for (int i = 1; i < N; i++) {
        int value = a[i];
        int j = i - 1;

        while (j >= 0 && a[j] > value) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = value;
    }
}

// 3. Сортировка выбором.
void selectionSort(Array& a) {
    for (int i = 0; i < N - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < N; j++) {
            if (a[j] < a[minIndex]) {
                minIndex = j;
            }
        }

        swap(a[i], a[minIndex]);
    }
}

// 4. Гномья сортировка.
void gnomeSort(Array& a) {
    int i = 0;

    while (i < N) {
        if (i == 0 || a[i] >= a[i - 1]) {
            i++;
        }
        else {
            swap(a[i], a[i - 1]);
            i--;
        }
    }
}

// 5. Быстрая сортировка.
void quickSort(Array& a, int left, int right) {
    if (left >= right) {
        return;
    }

    int pivot = a[left + (right - left) / 2];
    int i = left;
    int j = right;

    while (i <= j) {
        while (a[i] < pivot) {
            i++;
        }

        while (a[j] > pivot) {
            j--;
        }

        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }

    quickSort(a, left, j);
    quickSort(a, i, right);
}

// Сравнение пяти сортировок.
void compareSorts(const Array& original) {
    Array a;
    Clock::time_point start;
    double time;

    cout << "\nПузырьковая сортировка:\n";
    a = original;
    start = Clock::now();
    bubbleSort(a);
    time = elapsed(start);
    cout << "Время: " << time << " нс\n";
    printArray(a);

    cout << "\nСортировка вставками:\n";
    a = original;
    start = Clock::now();
    insertionSort(a);
    time = elapsed(start);
    cout << "Время: " << time << " нс\n";
    printArray(a);

    cout << "\nСортировка выбором:\n";
    a = original;
    start = Clock::now();
    selectionSort(a);
    time = elapsed(start);
    cout << "Время: " << time << " нс\n";
    printArray(a);

    cout << "\nГномья сортировка:\n";
    a = original;
    start = Clock::now();
    gnomeSort(a);
    time = elapsed(start);
    cout << "Время: " << time << " нс\n";
    printArray(a);

    cout << "\nБыстрая сортировка:\n";
    a = original;
    start = Clock::now();
    quickSort(a, 0, N - 1);
    time = elapsed(start);
    cout << "Время: " << time << " нс\n";
    printArray(a);
}

// Поиск минимума и максимума.
void showMinMax(const Array& original, const Array& sorted) {
    auto start = Clock::now();
    int minimum = original[0];
    int maximum = original[0];

    for (int i = 1; i < N; i++) {
        if (original[i] < minimum) {
            minimum = original[i];
        }
        if (original[i] > maximum) {
            maximum = original[i];
        }
    }

    double scanTime = elapsed(start);

    start = Clock::now();
    int sortedMin = sorted[0];
    int sortedMax = sorted[N - 1];
    double sortedTime = elapsed(start);

    cout << "Исходный массив: min = " << minimum
        << ", max = " << maximum
        << ", время = " << scanTime << " нс\n";

    cout << "Отсортированный массив: min = " << sortedMin
        << ", max = " << sortedMax
        << ", время = " << sortedTime << " нс\n";
}

// Бинарный поиск границы.
// strict = false: первая позиция, где элемент >= x.
// strict = true: первая позиция, где элемент > x.
int boundary(const Array& a, int x, bool strict) {
    int left = 0;
    int right = N;

    while (left < right) {
        int middle = left + (right - left) / 2;

        if (a[middle] < x || (strict && a[middle] == x)) {
            left = middle + 1;
        }
        else {
            right = middle;
        }
    }

    return left;
}

// Полусумма минимума и максимума.
void showAverage(const Array& original, const Array& sorted) {
    int average = static_cast<int>(
        round((sorted[0] + sorted[N - 1]) / 2.0)
        );

    cout << "Округлённая полусумма min и max: "
        << average << '\n';

    // Поиск всех индексов в исходном массиве линейным перебором.
    auto start = Clock::now();
    Array originalIndices{};
    int originalCount = 0;

    for (int i = 0; i < N; i++) {
        if (original[i] == average) {
            originalIndices[originalCount] = i;
            originalCount++;
        }
    }

    double linearTime = elapsed(start);

    cout << "Индексы в исходном массиве: ";

    if (originalCount == 0) {
        cout << "совпадений нет";
    }
    else {
        for (int i = 0; i < originalCount; i++) {
            cout << originalIndices[i] << ' ';
        }
    }

    cout << "\nКоличество: " << originalCount
        << ", время перебора: " << linearTime << " нс\n";

    // Бинарный поиск границ в отсортированном массиве.
    start = Clock::now();

    int first = boundary(sorted, average, false);
    int last = boundary(sorted, average, true);

    double binaryTime = elapsed(start);

    cout << "Позиции в отсортированном массиве: ";

    if (first == last) {
        cout << "совпадений нет";
    }
    else {
        for (int i = first; i < last; i++) {
            cout << i << ' ';
        }
    }

    cout << "\nКоличество: " << last - first
        << ", время бинарного поиска границ: "
        << binaryTime << " нс\n";
}

// Подсчёт элементов меньше a и больше b.
void compareCounts(const Array& sorted, int a, int b) {
    auto start = Clock::now();

    int binaryLess = boundary(sorted, a, false);
    int binaryGreater = N - boundary(sorted, b, true);

    double binaryTime = elapsed(start);

    int linearLess = 0;
    int linearGreater = 0;

    start = Clock::now();

    for (int i = 0; i < N; i++) {
        if (sorted[i] < a) {
            linearLess++;
        }

        if (sorted[i] > b) {
            linearGreater++;
        }
    }

    double linearTime = elapsed(start);

    cout << "Бинарный подсчёт: меньше a = " << binaryLess
        << ", больше b = " << binaryGreater
        << ", время = " << binaryTime << " нс\n";

    cout << "Линейный подсчёт: меньше a = " << linearLess
        << ", больше b = " << linearGreater
        << ", время = " << linearTime << " нс\n";
}

// Линейный поиск.
int linearSearch(const Array& a, int x) {
    for (int i = 0; i < N; i++) {
        if (a[i] == x) {
            return i;
        }
    }

    return -1;
}

// Бинарный поиск.
int binarySearch(const Array& a, int x) {
    int index = boundary(a, x, false);

    if (index < N && a[index] == x) {
        return index;
    }

    return -1;
}

// Сравнение поисков за 10000 повторений.
// Оба алгоритма работают с одним и тем же отсортированным массивом.
void compareSearches(const Array& sorted, int x) {
    constexpr int repeats = 10000;
    volatile int result = -1;

    auto start = Clock::now();

    for (int i = 0; i < repeats; i++) {
        result = linearSearch(sorted, x);
    }

    double linearTime = elapsed(start) / repeats;
    int linearIndex = result;

    start = Clock::now();

    for (int i = 0; i < repeats; i++) {
        result = binarySearch(sorted, x);
    }

    double binaryTime = elapsed(start) / repeats;
    int binaryIndex = result;

    cout << "Линейный поиск: индекс " << linearIndex
        << " (в отсортированном массиве), среднее время = "
        << linearTime << " нс\n";

    cout << "Бинарный поиск: индекс " << binaryIndex
        << " (в отсортированном массиве), среднее время = "
        << binaryTime << " нс\n";
}

// Обмен элементов.
void exchangeElements(Array& original, int i, int j) {
    if (i < 0 || i >= N || j < 0 || j >= N) {
        cout << "Индексы должны быть от 0 до "
            << N - 1 << ".\n";
        return;
    }

    constexpr int repeats = 100000;
    Array copy = original;

    auto start = Clock::now();

    for (int k = 0; k < repeats; k++) {
        swap(copy[i], copy[j]);
    }

    double averageTime = elapsed(start) / repeats;

    // Один настоящий обмен в исходном массиве.
    swap(original[i], original[j]);

    cout << "Среднее время одного обмена: "
        << averageTime << " нс\n";

    cout << "Массив после обмена:\n";
    printArray(original);
}

// Вариант 9: замена чисел, кратных трём, нулями.
int replaceMultiplesOfThree(Array& a) {
    int count = 0;

    for (int i = 0; i < N; i++) {
        if (a[i] % 3 == 0) {
            a[i] = 0;
            count++;
        }
    }

    return count;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "Russian");

    Array original{};
    mt19937 generator(random_device{}());

    // При запуске создаём случайный массив.
    fillRandom(original, generator);

    while (true) {
        cout << "\n========== МЕНЮ ==========\n"
            << "1. Заполнить массив\n"
            << "2. Сравнить пять сортировок\n"
            << "3. Найти минимум и максимум\n"
            << "4. Найти полусумму min и max и совпадения\n"
            << "5. Подсчитать элементы меньше a и больше b\n"
            << "6. Сравнить линейный и бинарный поиск\n"
            << "7. Поменять местами два элемента\n"
            << "8. Вариант 9: заменить кратные трём на нули\n"
            << "9. Показать исходный массив\n"
            << "0. Выход\n"
            << "Ваш выбор: ";

        int choice;

        if (!(cin >> choice)) {
            if (cin.eof()) {
                cout << "\nВвод завершён. Программа закрывается.\n";
                break;
            }

            cout << "Ошибка ввода. Введите номер пункта меню.\n";
            clearInput();
            continue;
        }

        switch (choice) {

        case 1: {
            int mode;

            cout << "1 — случайное заполнение, 2 — ручной ввод: ";

            if (!(cin >> mode)) {
                cout << "Ошибка ввода.\n";
                clearInput();
                break;
            }

            if (mode == 1) {
                fillRandom(original, generator);

                cout << "Массив заполнен случайными числами.\n";
                printArray(original);
            }
            else if (mode == 2) {
                Array manualArray = original;

                if (fillManual(manualArray)) {
                    original = manualArray;
                    cout << "Массив успешно заполнен.\n";
                    printArray(original);
                }
            }
            else {
                cout << "Нужно выбрать 1 или 2.\n";
            }

            break;
        }

        case 2:
            compareSorts(original);
            break;

        case 3: {
            Array sorted = original;

            quickSort(sorted, 0, N - 1);
            showMinMax(original, sorted);

            break;
        }

        case 4: {
            Array sorted = original;

            quickSort(sorted, 0, N - 1);
            showAverage(original, sorted);

            break;
        }

        case 5: {
            int a, b;

            cout << "Введите a и b: ";

            if (!(cin >> a >> b)) {
                cout << "Ошибка ввода.\n";
                clearInput();
                break;
            }

            Array sorted = original;
            quickSort(sorted, 0, N - 1);

            compareCounts(sorted, a, b);

            break;
        }

        case 6: {
            int x;

            cout << "Введите число для поиска: ";

            if (!(cin >> x)) {
                cout << "Ошибка ввода.\n";
                clearInput();
                break;
            }

            Array sorted = original;
            quickSort(sorted, 0, N - 1);

            compareSearches(sorted, x);

            break;
        }

        case 7: {
            int i, j;

            cout << "Введите два индекса (от 0 до "
                << N - 1 << "): ";

            if (!(cin >> i >> j)) {
                cout << "Ошибка ввода.\n";
                clearInput();
                break;
            }

            exchangeElements(original, i, j);

            break;
        }

        case 8: {
            int count = replaceMultiplesOfThree(original);

            cout << "Количество элементов, кратных трём: "
                << count << '\n';

            cout << "Массив после замены:\n";
            printArray(original);

            break;
        }

        case 9:
            cout << "Исходный массив:\n";
            printArray(original);
            break;

        case 0:
            cout << "Программа завершена.\n";
            return 0;

        default:
            cout << "Выберите пункт от 0 до 9.\n";
        }
    }

    return 0;
}