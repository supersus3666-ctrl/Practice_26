#include <iostream>
#include <clocale>
using namespace std;

int inputSize(const char* name)
{
    int size;
    do
    {
        cout << "Введите размер массива " << name << ": ";
        cin >> size;
        if (size <= 0)
            cout << "Размер должен быть больше нуля!" << endl;
    } while (size <= 0);
    return size;
}

void inputArray(int* arr, int size, const char* name)
{
    cout << "Введите " << size << " элемент(ов) массива " << name << ": ";
    for (int i = 0; i < size; i++)
        cin >> *(arr + i);
}

void printArray(const int* arr, int size)
{
    cout << "[ ";
    for (int i = 0; i < size; i++)
        cout << *(arr + i) << " ";
    cout << "]" << endl;
}

bool contains(const int* arr, int size, int value)
{
    for (int i = 0; i < size; i++)
        if (*(arr + i) == value)
            return true;
    return false;
}

// Задание 1 Третий массив минимального размера (M + N) с элементами обоих массивов
int* mergeArrays(const int* A, int M, const int* B, int N, int* resultSize)
{
    *resultSize = M + N;
    int* C = new int[*resultSize];

    for (int i = 0; i < M; i++)
        *(C + i) = *(A + i);
    for (int i = 0; i < N; i++)
        *(C + M + i) = *(B + i);

    return C;
}

// Задание 2 Третий массив минимального размера с общими элементами без повторений
int* commonElements(const int* A, int M, const int* B, int N, int* resultSize)
{
    int* temp = new int[M < N ? M : N];
    int count = 0;

    for (int i = 0; i < M; i++)
    {
        int value = *(A + i);
        if (contains(B, N, value) && !contains(temp, count, value))
            *(temp + count++) = value;
    }

    int* C = (count > 0) ? new int[count] : nullptr;
    for (int i = 0; i < count; i++)
        *(C + i) = *(temp + i);

    delete[] temp;
    *resultSize = count;
    return C;
}

// Задание 3 Удаление чётных (removeEven = true) или нечётных (removeEven = false) значений.
int* removeEvenOrOdd(int* arr, int* size, bool removeEven)
{
    int newSize = 0;
    for (int i = 0; i < *size; i++)
    {
        bool isEven = (*(arr + i) % 2 == 0);
        if (isEven != removeEven)
            newSize++;
    }

    int* newArr = (newSize > 0) ? new int[newSize] : nullptr;
    int k = 0;
    for (int i = 0; i < *size; i++)
    {
        bool isEven = (*(arr + i) % 2 == 0);
        if (isEven != removeEven)
            *(newArr + k++) = *(arr + i);
    }

    delete[] arr;
    *size = newSize;
    return newArr;
}

// Задание 1

void task1()
{
    cout << "\n===== Задание 1 =====" << endl;
    int M = inputSize("A");
    int* A = new int[M];
    inputArray(A, M, "A");

    int N = inputSize("B");
    int* B = new int[N];
    inputArray(B, N, "B");

    int sizeC;
    int* C = mergeArrays(A, M, B, N, &sizeC);

    cout << "A: "; printArray(A, M);
    cout << "B: "; printArray(B, N);
    cout << "Третий массив (размер " << sizeC << "): "; printArray(C, sizeC);

    delete[] A;
    delete[] B;
    delete[] C;
}

//Задание 2
void task2()
{
    cout << "\n===== Задание 2 =====" << endl;
    int M = inputSize("A");
    int* A = new int[M];
    inputArray(A, M, "A");

    int N = inputSize("B");
    int* B = new int[N];
    inputArray(B, N, "B");

    int sizeC;
    int* C = commonElements(A, M, B, N, &sizeC);

    cout << "A: "; printArray(A, M);
    cout << "B: "; printArray(B, N);
    if (sizeC == 0)
        cout << "Общих элементов нет." << endl;
    else
    {
        cout << "Общие элементы без повторений (размер " << sizeC << "): ";
        printArray(C, sizeC);
    }

    delete[] A;
    delete[] B;
    delete[] C;
}

// Задание 3
void task3()
{
    cout << "\n===== Задание 3 =====" << endl;
    int M = inputSize("A");
    int* A = new int[M];
    inputArray(A, M, "A");

    int choice;
    do
    {
        cout << "\nЧто удалить из массива?" << endl;
        cout << "1 - чётные значения" << endl;
        cout << "2 - нечётные значения" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        if (choice != 1 && choice != 2)
            cout << "Неверный выбор, попробуйте снова." << endl;
    } while (choice != 1 && choice != 2);

    cout << "Исходный массив: "; printArray(A, M);
    A = removeEvenOrOdd(A, &M, choice == 1);

    if (M == 0)
        cout << "После удаления массив пуст." << endl;
    else
    {
        cout << "Результат (размер " << M << "): ";
        printArray(A, M);
    }

    delete[] A;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int menu;
    do
    {
        cout << "\n========== МЕНЮ ==========" << endl;
        cout << "1 - Задание 1 (объединение двух массивов)" << endl;
        cout << "2 - Задание 2 (общие элементы без повторений)" << endl;
        cout << "3 - Задание 3 (удаление чётных/нечётных)" << endl;
        cout << "0 - Выход" << endl;
        cout << "Выберите задание: ";
        cin >> menu;

        switch (menu)
        {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case 0: cout << "Выход из программы." << endl; break;
        default: cout << "Неверный пункт меню!" << endl;
        }
    } while (menu != 0);

    return 0;
}
