#include <iostream>
#include <cmath>
#include <string>

using namespace std;

// Вспомогательные функции для работы с пирамидой
int get_parent_index(int index) {
    return (index - 1) / 2;
}

int get_left_child_index(int index) {
    return 2 * index + 1;
}

int get_right_child_index(int index) {
    return 2 * index + 2;
}

int get_level(int index) {
    return (int)log2(index + 1);
}

string get_position(int index) {
    if (index == 0) return "root";
    if (index % 2 == 1) return "left";
    return "right";
}

// Функция для вывода текущей позиции
void print_current_position(int* arr, int current_index) {
    int level = get_level(current_index);
    string position = get_position(current_index);

    cout << level << " " << position;
    if (current_index > 0) {
        int parent_index = get_parent_index(current_index);
        cout << "(" << arr[parent_index] << ")";
    }
    cout << " " << arr[current_index] << endl;
}

// ЗАДАНИЕ 1: Вывод пирамиды
void print_pyramid(int* arr, int size) {
    cout << "Пирамида:" << endl;

    for (int i = 0; i < size; i++) {
        int level = get_level(i);
        string position = get_position(i);

        cout << level << " " << position;
        if (i > 0) {
            int parent_index = get_parent_index(i);
            cout << "(" << arr[parent_index] << ")";
        }
        cout << " " << arr[i] << endl;
    }
}

// ЗАДАНИЕ 2: Навигация по пирамиде
void navigate_pyramid(int* arr, int size) {
    int current_index = 0; // Начинаем с корня

    cout << "\n=== Навигация по пирамиде ===" << endl;

    string command;
    do {
        // Показываем текущую позицию
        cout << "Вы находитесь здесь: ";
        print_current_position(arr, current_index);

        // Запрашиваем команду
        cout << "Введите команду (up/left/right/exit): ";
        cin >> command;

        // Обработка команд
        if (command == "up") {
            // Переход к родителю
            if (current_index == 0) {
                cout << "Ошибка! Отсутствует родитель" << endl;
            }
            else {
                current_index = get_parent_index(current_index);
                cout << "Ок" << endl;
            }
        }
        else if (command == "left") {
            // Переход к левому потомку
            int left_child = get_left_child_index(current_index);
            if (left_child >= size) {
                cout << "Ошибка! Отсутствует левый потомок" << endl;
            }
            else {
                current_index = left_child;
                cout << "Ок" << endl;
            }
        }
        else if (command == "right") {
            // Переход к правому потомку
            int right_child = get_right_child_index(current_index);
            if (right_child >= size) {
                cout << "Ошибка! Отсутствует правый потомок" << endl;
            }
            else {
                current_index = right_child;
                cout << "Ок" << endl;
            }
        }
        else if (command == "exit") {
            cout << "Выход из программы" << endl;
        }
        else {
            cout << "Неизвестная команда. Используйте: up, left, right, exit" << endl;
        }

    } while (command != "exit");
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Используем первый тестовый массив для навигации
    int arr[] = { 1, 3, 6, 5, 9, 8 };
    int size = sizeof(arr) / sizeof(arr[0]);

    // Выводим исходный массив и пирамиду
    cout << "Исходный массив: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    print_pyramid(arr, size);

    // Запускаем навигацию
    navigate_pyramid(arr, size);

    return 0;
}