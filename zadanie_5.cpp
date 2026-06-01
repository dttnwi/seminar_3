#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>

using namespace std;
using namespace chrono;

void bubbleSort(vector<int>& massiv)
{
    int n = massiv.size();

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (massiv[j] > massiv[j + 1])
            {
                swap(massiv[j], massiv[j + 1]);
            }
        }
    }
}

void insertionSort(vector<int>& massiv)
{
    int n = massiv.size();

    for (int i = 1; i < n; i++)
    {
        int key = massiv[i];
        int j = i - 1;

        while (j >= 0 && massiv[j] > key)
        {
            massiv[j + 1] = massiv[j];
            j--;
        }

        massiv[j + 1] = key;
    }
}

void merge(vector<int>& massiv, int left, int mid, int right)
{
    vector<int> a(massiv.begin() + left, massiv.begin() + mid + 1);
    vector<int> b(massiv.begin() + mid + 1, massiv.begin() + right + 1);

    int i = 0;
    int j = 0;
    int k = left;

    while (i < a.size() && j < b.size())
    {
        if (a[i] <= b[j])
            massiv[k++] = a[i++];
        else
            massiv[k++] = b[j++];
    }

    while (i < a.size())
        massiv[k++] = a[i++];

    while (j < b.size())
        massiv[k++] = b[j++];
}

void mergeSort(vector<int>& massiv, int left, int right)
{
    if (left >= right)
        return;

    int mid = (left + right) / 2;

    mergeSort(massiv, left, mid);
    mergeSort(massiv, mid + 1, right);

    merge(massiv, left, mid, right);
}

int partitionFunc(vector<int>& massiv, int low, int high)
{
    int pivot = massiv[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (massiv[j] < pivot)
        {
            i++;
            swap(massiv[i], massiv[j]);
        }
    }

    swap(massiv[i + 1], massiv[high]);

    return i + 1;
}

void quickSort(vector<int>& massiv, int low, int high)
{
    if (low < high)
    {
        int p = partitionFunc(massiv, low, high);

        quickSort(massiv, low, p - 1);
        quickSort(massiv, p + 1, high);
    }
}

template<typename Func>
void testSort(string nazvanie, vector<int> massiv, Func func)
{
    auto start = high_resolution_clock::now();

    func(massiv);

    auto stop = high_resolution_clock::now();

    cout << nazvanie << ": "
        << duration_cast<milliseconds>(stop - start).count()
        << " ms" << endl;
}

int main()
{
    vector<int> massiv(100000);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 1000000);

    for (int& x : massiv)
    {
        x = dist(gen);
    }

    testSort("Bubble", massiv, [](vector<int> a)
        {
            bubbleSort(a);
        });

    testSort("Insertion", massiv, [](vector<int> a)
        {
            insertionSort(a);
        });

    testSort("Merge", massiv, [](vector<int> a)
        {
            mergeSort(a, 0, a.size() - 1);
        });

    testSort("Quick", massiv, [](vector<int> a)
        {
            quickSort(a, 0, a.size() - 1);
        });

    testSort("std::sort", massiv, [](vector<int> a)
        {
            sort(a.begin(), a.end());
        });

    return 0;
}