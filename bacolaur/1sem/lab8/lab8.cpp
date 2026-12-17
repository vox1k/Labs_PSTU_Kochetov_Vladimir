
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>
#include <clocale>
using namespace std;

struct Stadium
{
    char name[50];
    char address[100];
    int capacity;
    char sports[50];
};

// Ввод стадиона
void input(Stadium& s)
{
    cout << "Название: ";
    cin.getline(s.name, 50);

    cout << "Адрес: ";
    cin.getline(s.address, 100);

    cout << "Вместимость: ";
    cin >> s.capacity;
    cin.ignore();

    cout << "Виды спорта: ";
    cin.getline(s.sports, 50);
}

// Создание файла
void create()
{
    FILE* f = fopen("stadiums.dat", "wb");

    if (f == NULL)
    {
        cout << "Ошибка открытия файла!";
        return;
    }

    int n;

    cout << "Количество стадионов (не менее 5): ";
    cin >> n;
    cin.ignore();

    while (n < 5)
    {
        cout << "Введите не менее 5: ";
        cin >> n;
        cin.ignore();
    }

    Stadium s;

    for (int i = 0; i < n; i++)
    {
        cout << "\nСтадион " << i + 1 << endl;

        input(s);

        if (fwrite(&s, sizeof(s), 1, f) != 1)
        {
            cout << "Ошибка записи!";
            fclose(f);
            return;
        }
    }

    fclose(f);
}

// Вывод файла
void print()
{
    FILE* f = fopen("stadiums.dat", "rb");

    if (f == NULL)
    {
        cout << "Ошибка открытия файла!";
        return;
    }

    Stadium s;
    int i = 1;

    cout << "\nСписок стадионов:\n";

    while (fread(&s, sizeof(s), 1, f) == 1)
    {
        cout << "\nСтадион " << i << endl;
        cout << "Название: " << s.name << endl;
        cout << "Адрес: " << s.address << endl;
        cout << "Вместимость: " << s.capacity << endl;
        cout << "Виды спорта: " << s.sports << endl;

        i++;
    }

    fclose(f);
}

// Поиск по названию
int search(char name[])
{
    FILE* f = fopen("stadiums.dat", "rb");

    if (f == NULL)
        return -1;

    Stadium s;
    int i = 1;

    while (fread(&s, sizeof(s), 1, f) == 1)
    {
        if (strcmp(s.name, name) == 0)
        {
            fclose(f);
            return i;
        }

        i++;
    }

    fclose(f);
    return -1;
}

// Удаление стадиона
void del()
{
    char name[50];

    cout << "\nНазвание стадиона для удаления: ";
    cin.getline(name, 50);

    int number = search(name);

    if (number == -1)
    {
        cout << "Стадион не найден!";
        return;
    }

    FILE* f = fopen("stadiums.dat", "rb");
    FILE* temp = fopen("temp.dat", "wb");

    if (f == NULL || temp == NULL)
    {
        cout << "Ошибка открытия файла!";
        if (f != NULL) fclose(f);
        if (temp != NULL) fclose(temp);
        return;
    }

    Stadium s;
    int i = 1;

    while (fread(&s, sizeof(s), 1, f) == 1)
    {
        if (i != number)
            fwrite(&s, sizeof(s), 1, temp);

        i++;
    }

    fclose(f);
    fclose(temp);

    remove("stadiums.dat");
    rename("temp.dat", "stadiums.dat");

    cout << "Стадион удален!";
}

// Добавление двух стадионов
void add()
{
    FILE* f = fopen("stadiums.dat", "rb");

    if (f == NULL)
    {
        cout << "Ошибка открытия файла!";
        return;
    }

    Stadium s;
    int count = 0;

    while (fread(&s, sizeof(s), 1, f) == 1)
        count++;

    fclose(f);

    int pos;

    cout << "\nПосле какого номера добавить стадионы? ";
    cin >> pos;
    cin.ignore();

    if (pos < 1 || pos > count)
    {
        cout << "Неверный номер!";
        return;
    }

    Stadium s1, s2;

    cout << "\nПервый новый стадион:\n";
    input(s1);

    cout << "\nВторой новый стадион:\n";
    input(s2);

    f = fopen("stadiums.dat", "rb");
    FILE* temp = fopen("temp.dat", "wb");

    if (f == NULL || temp == NULL)
    {
        cout << "Ошибка открытия файла!";
        if (f != NULL) fclose(f);
        if (temp != NULL) fclose(temp);
        return;
    }

    int i = 1;

    while (fread(&s, sizeof(s), 1, f) == 1)
    {
        fwrite(&s, sizeof(s), 1, temp);

        if (i == pos)
        {
            fwrite(&s1, sizeof(s1), 1, temp);
            fwrite(&s2, sizeof(s2), 1, temp);
        }

        i++;
    }

    fclose(f);
    fclose(temp);

    remove("stadiums.dat");
    rename("temp.dat", "stadiums.dat");

    cout << "Стадионы добавлены!";
}

int main()
{
   
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");
    

    create();

    cout << "\nИсходный файл:";
    print();

    del();

    cout << "\nПосле удаления:";
    print();

    add();

    cout << "\nИтоговый файл:";
    print();

    return 0;
}
