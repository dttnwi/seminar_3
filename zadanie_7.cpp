#include <iostream>
#include <vector>

using namespace std;

class VirtualThread
{
    vector<string> zadachi;
    int index;

public:
    VirtualThread(vector<string> data)
    {
        zadachi = data;
        index = 0;
    }

    bool hasTask()
    {
        return index < zadachi.size();
    }

    void runNextTask(int id)
    {
        cout << "Virtualniy potok "
            << id
            << " nachal "
            << zadachi[index]
            << endl;

        cout << "Virtualniy potok "
            << id
            << " zakonchil "
            << zadachi[index]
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
        : potok1({ "Zadacha A", "Zadacha C" }),
        potok2({ "Zadacha B", "Zadacha D" })
    {
    }

    void execute()
    {
        while (potok1.hasTask() || potok2.hasTask())
        {
            if (potok1.hasTask())
                potok1.runNextTask(1);

            if (potok2.hasTask())
                potok2.runNextTask(2);
        }
    }
};

int main()
{
    HyperThreadingSimulator sim;

    sim.execute();

    return 0;
}