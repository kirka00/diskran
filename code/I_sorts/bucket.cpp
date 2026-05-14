#include <iostream>
#include <vector>
#include <list>
using namespace std;

// Карманная сортировка (bucket sort) по Кормену, гл. 8.4
// Условие применимости: элементы из [0, 1), равномерно распределены.
// Среднее время: O(n), худший случай: O(n^2).

void insertionSort(list<double> &lst)
{
    if (lst.size() < 2) return;
    auto it = ++lst.begin();
    while (it != lst.end())
    {
        double val = *it;
        auto j = it;
        while (j != lst.begin())
        {
            auto prev = j;
            --prev;
            if (*prev > val)
            {
                *j = *prev;
                j = prev;
            }
            else break;
        }
        *j = val;
        ++it;
    }
}

void bucketSort(vector<double> &A)
{
    int n = (int)A.size();
    if (n == 0) return;

    // Создаём n пустых "карманов" (списков)
    vector<list<double>> B(n);

    // Раскладываем элементы по карманам по индексу floor(n * A[i])
    for (int i = 0; i < n; ++i)
    {
        int idx = (int)(n * A[i]);
        if (idx == n) idx = n - 1; // на случай A[i] == 1.0
        B[idx].push_back(A[i]);
    }

    // Сортируем каждый карман вставками
    for (int i = 0; i < n; ++i)
        insertionSort(B[i]);

    // Собираем в выходной массив
    int pos = 0;
    for (int i = 0; i < n; ++i)
        for (double x : B[i])
            A[pos++] = x;
}

int main()
{
    vector<double> A = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68};

    cout << "Original: ";
    for (double x : A) cout << x << " ";
    cout << endl;

    bucketSort(A);

    cout << "Sorted:   ";
    for (double x : A) cout << x << " ";
    cout << endl;

    return 0;
}
