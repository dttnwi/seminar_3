#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>

using namespace std;
using namespace chrono;

class TaskTimer
{
    high_resolution_clock::time_point startTime;
    high_resolution_clock::time_point stopTime;

public:
    void start()
    {
        startTime = high_resolution_clock::now();
    }

    void stop()
    {
        stopTime = high_resolution_clock::now();
    }

    long long getDuration()
    {
        return duration_cast<milliseconds>(stopTime - startTime).count();
    }

    void measureSorting(vector<int> massiv)
    {
        start();

        sort(massiv.begin(), massiv.end());

        stop();

        cout << "Vremya sortirovki: "
            << getDuration()
            << " ms" << endl;
    }
};

int main()
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 1000000);

    TaskTimer timer;

    for (int k = 0; k < 2; k++)
    {
        vector<int> massiv(100000);

        for (int& x : massiv)
        {
            x = dist(gen);
        }

        timer.measureSorting(massiv);
    }

    return 0;
}