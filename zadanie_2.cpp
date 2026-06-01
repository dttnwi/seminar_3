#include <iostream>
#include <thread>
#include <chrono>

using namespace std;
using namespace chrono;

int main()
{
    int sekundi;

    cout << "Vvedite kolichestvo sekund: ";
    cin >> sekundi;

    while (sekundi > 0)
    {
        cout << "Ostalos: " << sekundi << " sekund" << endl;

        this_thread::sleep_for(seconds(1));

        sekundi--;
    }

    cout << "Vremya vishlo!" << endl;

    return 0;
}