#include <iostream>

double srednia(double a, double b, double c)
{
	return (a + b + c) / 3.0;
}

int main()
{
	std::cout << srednia(2, 4, 6) << '\n';
	return 0;
}