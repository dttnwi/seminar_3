#include <iostream>
#include <chrono>

using namespace std;
using namespace chrono;

int main()
{
    long long sekundi;

    cout << "Vvedite kolichestvo sekund: ";
    cin >> sekundi;

    hours chasi = duration_cast<hours>(seconds(sekundi));

    sekundi -= chasi.count() * 3600;

    minutes minuti = duration_cast<minutes>(seconds(sekundi));

    sekundi -= minuti.count() * 60;

    cout << chasi.count() << " chas "
        << minuti.count() << " minuta "
        << sekundi << " sekunda" << endl;

    return 0;
}