#include <iostream>
#include <vector>
using namespace std;

// Сортировка подсчётом по Кормену (CLRS)
// A — входной массив (1-indexed в псевдокоде, здесь 0-indexed)
// B — выходной массив
// k — максимальное значение в A (элементы от 0 до k)
void countingSort(const vector<int> &A, vector<int> &B, int k)
{
    int n = A.size();
    B.resize(n);

    // Строки 1–2: for i ← 0 to k do C[i] ← 0
    vector<int> C(k + 1, 0);

    // Строки 3–4: for j ← 1 to length[A] do C[A[j]] ← C[A[j]] + 1
    // В C[i] хранится количество элементов, равных i
    for (int j = 0; j < n; ++j)
    {
        C[A[j]]++;
    }

    // Строки 6–7: for i ← 1 to k do C[i] ← C[i] + C[i-1]
    // В C[i] — количество элементов, не превышающих i
    for (int i = 1; i <= k; ++i)
    {
        C[i] += C[i - 1];
    }

    // Строки 9–11: for j ← length[A] downto 1
    //   do B[C[A[j]]] ← A[j]
    //      C[A[j]] ← C[A[j]] - 1
    for (int j = n - 1; j >= 0; --j)
    {
        B[C[A[j]] - 1] = A[j]; // -1 т.к. 0-indexed
        C[A[j]]--;
    }
}

int main()
{
    vector<int> A = {4, 2, 2, 8, 3, 3, 1};
    int k = *max_element(A.begin(), A.end());
    // максимальное значение в A

    vector<int> B;
    countingSort(A, B, k);

    cout << "Original: ";
    for (int x : A)
        cout << x << " ";
    cout << endl;

    cout << "Sorted:   ";
    for (int x : B)
        cout << x << " ";
    cout << endl;

    return 0;
}