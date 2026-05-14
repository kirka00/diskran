#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Поразрядная сортировка (LSD radix sort) по Кормену, гл. 8.3
// Сортируем неотрицательные целые числа от младшего разряда к старшему,
// используя устойчивую сортировку подсчётом (counting sort) на каждом разряде.
// Время: O(d * (n + b)), где b — основание системы счисления, d — число разрядов.
// При фиксированном d и b = O(n) получаем O(n).

// Устойчивая сортировка подсчётом по разряду 'exp' (1, b, b^2, ...) в системе с основанием b.
void countingSortByDigit(vector<int> &A, int exp, int b)
{
    int n = (int)A.size();
    vector<int> B(n);
    vector<int> C(b, 0);

    // 1) Подсчёт: C[i] = количество элементов с цифрой i в данном разряде
    for (int j = 0; j < n; ++j)
    {
        int digit = (A[j] / exp) % b;
        C[digit]++;
    }

    // 2) Префиксные суммы: C[i] = количество элементов с цифрой <= i
    for (int i = 1; i < b; ++i)
        C[i] += C[i - 1];

    // 3) Расстановка справа налево — гарантирует устойчивость
    for (int j = n - 1; j >= 0; --j)
    {
        int digit = (A[j] / exp) % b;
        B[C[digit] - 1] = A[j];
        C[digit]--;
    }

    A = B;
}

void radixSort(vector<int> &A, int b = 10)
{
    if (A.empty())
        return;

    int maxVal = *max_element(A.begin(), A.end());

    // Проходим по разрядам от младшего к старшему
    for (int exp = 1; maxVal / exp > 0; exp *= b)
        countingSortByDigit(A, exp, b);
}

// Альтернативная версия — поразрядная сортировка по битам через битовые маски.
// Для b-битовых чисел разбиваем на d = ceil(b/r) разрядов по r бит.
// При r = log2(n) получаем O(n) для чисел в диапазоне [0, n^c].
void radixSortBits(vector<int> &A, int r)
{
    if (A.empty())
        return;

    int maxVal = *max_element(A.begin(), A.end());
    int base = 1 << r;
    int mask = base - 1;

    int totalBits = 0;
    while ((1 << totalBits) <= maxVal && totalBits < 31)
        totalBits++;

    for (int shift = 0; shift < totalBits; shift += r)
    {
        int n = (int)A.size();
        vector<int> B(n);
        vector<int> C(base, 0);

        for (int j = 0; j < n; ++j)
        {
            int digit = (A[j] >> shift) & mask;
            C[digit]++;
        }
        for (int i = 1; i < base; ++i)
            C[i] += C[i - 1];
        for (int j = n - 1; j >= 0; --j)
        {
            int digit = (A[j] >> shift) & mask;
            B[C[digit] - 1] = A[j];
            C[digit]--;
        }
        A = B;
    }
}

int main()
{
    vector<int> A = {329, 457, 657, 839, 436, 720, 355};

    cout << "Original: ";
    for (int x : A) cout << x << " ";
    cout << endl;

    vector<int> A2 = A;
    radixSort(A2, 10);
    cout << "Radix-10: ";
    for (int x : A2) cout << x << " ";
    cout << endl;

    vector<int> A3 = A;
    radixSortBits(A3, 4);
    cout << "Radix bits (r=4): ";
    for (int x : A3) cout << x << " ";
    cout << endl;

    return 0;
}
