#include <clocale>
#include <cstdarg>
#include <iostream>
using namespace std;

// n - количество следующих за ним параметров
double avgOdd(int n, ...)
{
    va_list args;
    va_start(args, n);

    int sum = 0;
    int count = 0;

    for (int i = 1; i <= n; i++)
    {
        int x = va_arg(args, int);
        if (i % 2 != 0)
        {
            sum += x;
            count++;
        }
    }

    va_end(args);

    if (count == 0)
        return 0;

    return (double)sum / count;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "5 параметров: " << avgOdd(5, 10, 20, 30, 40, 50) << endl;
    cout << "4 параметра: " << avgOdd(4, 7, 2, 8, 9) << endl;
    cout << "1 параметр: " << avgOdd(1, 15) << endl;

    return 0;
}
