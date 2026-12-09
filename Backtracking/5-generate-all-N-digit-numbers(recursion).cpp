#include <bits/stdc++.h>
using namespace std;

void generate(int i, int num, int n)
{
    if (i == n)
    {
        cout << num << "\n";
        return;
    }

    for (int d = 0; d <= 9; d++)
    {
        if (i == 0 && d == 0)
            continue;

        generate(i + 1, num * 10 + d, n);
    }
}

int main()
{
    int n;
    cin >> n;

    generate(0, 0, n);

    return 0;
}
