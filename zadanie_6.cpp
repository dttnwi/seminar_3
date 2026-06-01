#include <iostream>
#include <vector>

using namespace std;

class VirtualThread
{
    vector<int> massiv;
    int index;

public:
    VirtualThread(vector<int> data)
    {
        massiv = data;
        index = 0;
    }

    bool hasTask()
    {
        return index < massiv.size();
    }

    void run(int id)
    {
        long long faktorial = 1;

        for (int i = 1; i <= massiv[index]; i++)
        {
            faktorial *= i;
        }

        cout << "Virtualniy potok "
            << id
            << " vichislyaet "
            << massiv[index]
            << "! = "
            << faktorial
            << endl;

        index++;
    }
};

class HyperThreadingSimulator
{
    VirtualThread potok1;
    VirtualThread potok2;

public:
    HyperThreadingSimulator()
        : potok1({ 5, 10 }),
        potok2({ 7, 12 })
    {
    }

    void execute()
    {
        while (potok1.hasTask() || potok2.hasTask())
        {
            if (potok1.hasTask())
                potok1.run(1);

            if (potok2.hasTask())
                potok2.run(2);
        }
    }
};

int main()
{
    HyperThreadingSimulator sim;

    sim.execute();

    return 0;
}