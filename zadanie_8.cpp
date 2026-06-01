#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <thread>

using namespace std;

class Task
{
public:
    int value;
    int priority;
    int duration_ms;
    int steps;
    int currentStep;

    Task(int v, int p, int d, int s)
    {
        value = v;
        priority = p;
        duration_ms = d;
        steps = s;
        currentStep = 0;
    }
};

class VirtualThread
{
public:
    vector<Task> ochered;

    bool empty()
    {
        return ochered.empty();
    }

    void runStep(int id)
    {
        auto it = max_element(
            ochered.begin(),
            ochered.end(),
            [](Task a, Task b)
            {
                return a.priority < b.priority;
            });

        cout << "Virtualniy potok "
            << id
            << " vipolnyaet shag "
            << it->currentStep + 1
            << "/"
            << it->steps
            << " zadachi "
            << it->value
            << " s prioritetom "
            << it->priority
            << endl;

        this_thread::sleep_for(
            chrono::milliseconds(
                it->duration_ms / it->steps));

        it->currentStep++;

        if (it->currentStep == it->steps)
        {
            int rezultat =
                static_cast<int>(it->value * it->value);

            cout << "Virtualniy potok "
                << id
                << " zavershil zadachu "
                << it->value
                << ": rezultat = "
                << rezultat
                << endl;

            ochered.erase(it);
        }
    }
};

class HyperThreadingSimulator
{
public:
    VirtualThread potok1;
    VirtualThread potok2;

    void execute()
    {
        while (!potok1.empty() || !potok2.empty())
        {
            if (!potok1.empty())
                potok1.runStep(1);

            if (!potok2.empty())
                potok2.runStep(2);
        }
    }
};

int main()
{
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<> valueDist(1, 50);
    uniform_int_distribution<> priorityDist(1, 10);
    uniform_int_distribution<> durationDist(200, 1000);
    uniform_int_distribution<> stepsDist(2, 5);

    HyperThreadingSimulator sim;

    for (int i = 0; i < 3; i++)
    {
        sim.potok1.ochered.push_back(
            Task(
                valueDist(gen),
                priorityDist(gen),
                durationDist(gen),
                stepsDist(gen)));

        sim.potok2.ochered.push_back(
            Task(
                valueDist(gen),
                priorityDist(gen),
                durationDist(gen),
                stepsDist(gen)));
    }

    sim.execute();

    return 0;
}