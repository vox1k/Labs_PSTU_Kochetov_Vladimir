
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <string>
using namespace std;

// Проверка буквы А
bool estA(string s)
{
    if (s.find("А") != -1 || s.find("а") != -1)
        return true;

    return false;
}

// Подсчет гласных
int glasnye(string s)
{
    string bukvy = "АЕЁИОУЫЭЮЯаеёиоуыэюя";
    int kol = 0;

    for (int i = 0; i < s.length(); i++)
    {
        if (bukvy.find(s[i]) != -1)
            kol++;
    }

    return kol;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    FILE* in = fopen("F1.txt", "r");
    FILE* out = fopen("F2.txt", "w");

    if (in == NULL || out == NULL)
    {
        cout << "Ошибка открытия файла!";
        return 1;
    }

    int n1, n2;
    int i = 0;
    char buf[255];

    cout << "Введите N1: ";
    cin >> n1;

    cout << "Введите N2: ";
    cin >> n2;

    // Копирование строк
    while (fgets(buf, 255, in) != NULL)
    {
        i++;

        if (i >= n1 && i <= n2 && !estA(buf))
        {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);

    // Поиск строки с наибольшим количеством гласных
    out = fopen("F2.txt", "r");

    int max = -1;
    int nomer = 0;
    int i2 = 0;

    while (fgets(buf, 255, out) != NULL)
    {
        i2++;

        int kol = glasnye(buf);

        if (kol > max)
        {
            max = kol;
            nomer = i2;
        }
    }

    fclose(out);

    if (nomer != 0)
    {
        cout << "Номер строки: " << nomer << endl;
        cout << "Количество гласных: " << max << endl;
    }
    else
    {
        cout << "Подходящих строк нет.";
    }

    return 0;
}
