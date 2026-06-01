#include <iostream>
#include <chrono>

using namespace std;
using namespace chrono;

long long summa(int n)
{
    long long rezultat = 0;

    for (int i = 1; i <= n; i++)
    {
        rezultat += i;
    }

    return rezultat;
}

int main()
{
    int n = 100000000;

    auto start = high_resolution_clock::now();

    summa(n);

    auto stop = high_resolution_clock::now();

    auto vremya = duration_cast<milliseconds>(stop - start);

    cout << "Vremya vipolneniya: " << vremya.count() << " millisekund" << endl;

    return 0;
}