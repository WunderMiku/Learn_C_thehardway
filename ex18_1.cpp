#include <cstdio>
#include <iostream>

using namespace std;

void printInt(int a, int b)
{
	cout << a << b << endl;
}

int main()
{
	int i = 6, j = 7;
	void (*fun)(int, int) = printInt;

	fun(i, j);
}
