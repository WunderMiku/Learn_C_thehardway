#include <bits/stdc++.h>

using namespace std;

int main()
{
	char Int[4];
	for(int i = 0; i < 4; i++)   cin >> Int[i];

	int res = 0;
	for(int i = 3; i >= 0; i--)    res += (Int[i]-'a' + 1) * pow(2, (3 - i) * 8);

	cout << res;

	return 0;
}
