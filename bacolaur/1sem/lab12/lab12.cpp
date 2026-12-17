#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;
int main()
{
	setlocale(LC_ALL, "RU");
	double a = 2;
	double b = 4;
	double x0;
	double eps = 0.00001;
	double fa, fx0;
	int i = 1; //счетчик шагов
	while (b - a > eps)
	{
		x0 = (a + b) / 2;
		fa = 3 * a - 4 * log(a) - 5;
		fx0 = 3 * x0 - 4 * log(x0) - 5;

		cout << "Шаг " << i << endl;
		cout << "Левая границы а =  " << a << endl;
		cout << "Правая границы b = " << b << endl;
		cout << "Середина х0 =  " << x0 << endl;
		cout << "f(a) = " << fa << endl;
		cout << "f(x0) =  " << fx0 << endl;

		if (fa * fx0 < 0)
		{
			b = x0;
		}
		else
		{
			a = x0;
		}
		cout << "Новый отрезок: [" << a << "; " << b << "]" << endl;
		i++;

	}
	x0 = (a + b) / 2;
	cout << "Результат: " << endl;
	cout << "Корень уравнения = " << x0 << endl;
	cout << "Количество шагов = " << i - 1 << endl;

	return 0;
}