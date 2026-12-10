
#include <iostream>
#include <limits>
#include <cmath>
#include <string>

using namespace std;

const int MAX_N = 50;

// Введення цілого числа з перевіркою діапазону.
int input_int(const string& prompt, int min_value, int max_value) {
    int value;

    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка: потрібно ввести ціле число." << endl;
        }
        else if (value < min_value || value > max_value) {
            cout << "Помилка: значення має бути в межах від "
                 << min_value << " до " << max_value << "." << endl;
        }
        else {
            return value;
        }
    }
}

// Введення дійсного числа.
double input_double(const string& prompt) {
    double value;

    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || !isfinite(value)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка: введіть скінченне дійсне число." << endl;
        }
        else {
            return value;
        }
    }
}

// Введення масиву.
void input_array(double arr[], int n) {
    for (int i = 0; i < n; ++i) {
        arr[i] = input_double(
            "A[" + to_string(i + 1) + "] = "
        );
    }
}

// Виведення масиву.
void output_array(const double arr[], int n) {
    for (int i = 0; i < n; ++i) {
        cout << arr[i] << ' ';
    }
    cout << endl;
}

// Array14: спочатку елементи з парними номерами,
// потім елементи з непарними номерами.
void analyze_array14(const double arr[], int n) {
    cout << "Елементи з парними номерами: ";

    for (int i = 1; i < n; i += 2) {
        cout << arr[i] << ' ';
    }

    cout << "\nЕлементи з непарними номерами: ";

    for (int i = 0; i < n; i += 2) {
        cout << arr[i] << ' ';
    }

    cout << endl;
}

// Array85: циклічний зсув масиву вправо на K позицій.
void cyclic_shift_right85(double arr[], int n, int k) {
    double last[4];

    // Збереження останніх K елементів.
    for (int i = 0; i < k; ++i) {
        last[i] = arr[n - k + i];
    }

    // Зсув елементів вправо.
    for (int i = n - 1; i >= k; --i) {
        arr[i] = arr[i - k];
    }

    // Перенесення збережених елементів на початок.
    for (int i = 0; i < k; ++i) {
        arr[i] = last[i];
    }
}

// Завдання 1: Array14.
void task1() {
    double arr[MAX_N];

    int n = input_int(
        "Введіть розмір масиву N (2..50): ",
        2, MAX_N
    );

    input_array(arr, n);

    cout << "Початковий масив: ";
    output_array(arr, n);

    analyze_array14(arr, n);
}

// Завдання 2: Array85.
void task2() {
    double arr[MAX_N];

    int n = input_int(
        "Введіть розмір масиву N (2..50): ",
        2, MAX_N
    );

    input_array(arr, n);

    int max_k = 4;

    if (n - 1 < max_k) {
        max_k = n - 1;
    }

    int k = input_int(
        "Введіть кількість позицій зсуву K (1..4, K<N): ",
        1, max_k
    );

    cout << "Початковий масив: ";
    output_array(arr, n);

    cyclic_shift_right85(arr, n, k);

    cout << "Масив після циклічного зсуву вправо на "
         << k << ": ";

    output_array(arr, n);
}

// Головна програма з меню.
int main() {
    int choice;

    do {
        cout << "\n===== ЛАБОРАТОРНА РОБОТА №6 =====\n";
        cout << "1 - Завдання Array14\n";
        cout << "2 - Завдання Array85\n";
        cout << "0 - Вихід\n";

        choice = input_int("Ваш вибір: ", 0, 2);

        switch (choice) {
            case 1:
                task1();
                break;

            case 2:
                task2();
                break;

            case 0:
                cout << "Завершення програми." << endl;
                break;
        }

    } while (choice != 0);

    return 0;
}

