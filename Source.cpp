///////////Vector.h (в одному файлі згідно умови)///////////
#pragma once
#include <iostream>
#include <stdexcept>

using namespace std;

template <class T>
class Vector {
    T* data;
    int size;

public:
    // Конструктор за розміром
    Vector(int n) : size(n) {
        data = new T[size];
        for (int i = 0; i < size; i++) {
            data[i] = T();
        }
    }

    // Конструктор копіювання
    Vector(const Vector<T>& other) : size(other.size) {
        data = new T[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    // Деструктор
    ~Vector() {
        delete[] data;
    }

    // Операція індексування
    T& operator[](int index) {
        if (index < 0 || index >= size) throw out_of_range("Індекс виходить за межі");
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= size) throw out_of_range("Індекс виходить за межі");
        return data[index];
    }

    // Операція присвоєння
    Vector<T>& operator=(const Vector<T>& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new T[size];
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Операція додавання двох векторів
    friend Vector<T> operator+(const Vector<T>& a, const Vector<T>& b) {
        if (a.size != b.size) {
            throw invalid_argument("Розміри векторів не співпадають для додавання!");
        }
        Vector<T> result(a.size);
        for (int i = 0; i < a.size; i++) {
            result.data[i] = a.data[i] + b.data[i];
        }
        return result;
    }

    // Операція множення вектора на число (вектор * скаляр)
    friend Vector<T> operator*(const Vector<T>& v, const T& scalar) {
        Vector<T> result(v.size);
        for (int i = 0; i < v.size; i++) {
            result.data[i] = v.data[i] * scalar;
        }
        return result;
    }

    // Операція множення вектора на число (скаляр * вектор)
    friend Vector<T> operator*(const T& scalar, const Vector<T>& v) {
        return v * scalar;
    }

    // Оператор виведення
    friend ostream& operator<<(ostream& os, const Vector<T>& v) {
        os << "[ ";
        for (int i = 0; i < v.size; i++) {
            os << v.data[i];
            if (i < v.size - 1) os << ", ";
        }
        os << " ]";
        return os;
    }

    // Оператор введення
    friend istream& operator>>(istream& is, Vector<T>& v) {
        cout << "Введіть елементи вектора (розмір " << v.size << "):" << endl;
        for (int i = 0; i < v.size; i++) {
            cout << "[" << i << "] = ";
            is >> v.data[i];
        }
        return is;
    }
};

///////////main.cpp///////////
#include <iostream>
#include <Windows.h>
// #include "Vector.h"  // не потрібно — все в одному файлі

using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    try {
        cout << "=== Інстанціювання для типу int ===" << endl;

        Vector<int> v1(4);
        Vector<int> v2(4);

        cout << "Заповнення першого вектора (розмір 4):" << endl;
        cin >> v1;

        cout << "Заповнення другого вектора (розмір 4):" << endl;
        cin >> v2;

        cout << "\nВектор 1: " << v1 << endl;
        cout << "Вектор 2: " << v2 << endl;

        Vector<int> v3 = v1 + v2;
        cout << "\nДодавання (v1 + v2): " << v3 << endl;

        Vector<int> v4 = v1 * 3;
        cout << "\nМноження першого вектора на 3: " << v4 << endl;

        Vector<int> v5 = 5 * v2;
        cout << "Множення числа 5 на другий вектор: " << v5 << endl;

        cout << "\n=== Інстанціювання для типу double ===" << endl;

        Vector<double> vd(3);
        vd[0] = 1.5;
        vd[1] = 2.5;
        vd[2] = 3.5;

        cout << "Вектор double: " << vd << endl;
        cout << "Множення на 2.0: " << (vd * 2.0) << endl;

        Vector<double> vd2(3);
        vd2[0] = 0.5;
        vd2[1] = 1.5;
        vd2[2] = 2.5;

        cout << "Другий вектор double: " << vd2 << endl;
        cout << "Додавання: " << (vd + vd2) << endl;
    }
    catch (const exception& e) {
        cerr << "Помилка: " << e.what() << endl;
    }

    system("pause");
    return 0;
}