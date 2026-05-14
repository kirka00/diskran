#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Алгоритм Кнута-Морриса-Пратта.
// 1) Префикс-функция π[i] = длина наибольшего собственного префикса P[0..i],
//    совпадающего с суффиксом. Строится за O(m).
// 2) Поиск за O(n) — амортизированно.
// Источник: Гасфилд, гл. 1.4–1.5, 2.3.

vector<int> prefixFunction(const string& P) {
    int m = (int)P.size();
    vector<int> pi(m, 0);
    int k = 0;
    for (int q = 1; q < m; ++q) {
        while (k > 0 && P[k] != P[q]) k = pi[k - 1];
        if (P[k] == P[q]) ++k;
        pi[q] = k;
    }
    return pi;
}

vector<int> kmpMatch(const string& T, const string& P) {
    auto pi = prefixFunction(P);
    int n = (int)T.size(), m = (int)P.size();
    vector<int> shifts;
    int q = 0;
    for (int i = 0; i < n; ++i) {
        while (q > 0 && P[q] != T[i]) q = pi[q - 1];
        if (P[q] == T[i]) ++q;
        if (q == m) {
            shifts.push_back(i - m + 1);
            q = pi[q - 1];
        }
    }
    return shifts;
}

// KMP реального времени: предвычисляем функцию переходов δ(q, c) за O(m * |Σ|),
// после чего на каждый символ — O(1) обработки.
// Источник: Гасфилд, гл. 1.5.
vector<vector<int>> buildDelta(const string& P, int sigma = 256) {
    int m = (int)P.size();
    auto pi = prefixFunction(P);
    vector<vector<int>> delta(m + 1, vector<int>(sigma, 0));
    for (int q = 0; q <= m; ++q) {
        for (int c = 0; c < sigma; ++c) {
            if (q < m && (unsigned char)P[q] == (unsigned)c)
                delta[q][c] = q + 1;
            else if (q == 0)
                delta[q][c] = 0;
            else
                delta[q][c] = delta[pi[q - 1]][c];
        }
    }
    return delta;
}

vector<int> kmpRealTime(const string& T, const string& P) {
    int n = (int)T.size(), m = (int)P.size();
    auto delta = buildDelta(P);
    vector<int> shifts;
    int q = 0;
    for (int i = 0; i < n; ++i) {
        q = delta[q][(unsigned char)T[i]];
        if (q == m) {
            shifts.push_back(i - m + 1);
            // продолжаем поиск со сдвига по префикс-функции
            // (так как из автомата нет "выхода" — используем δ от π[m-1])
            // Простейший приём: использовать pi[m-1] для следующего шага.
            // Для краткости — сбросим q.
            // (для корректного поиска всех вхождений лучше держать pi отдельно)
            static auto pi = prefixFunction(P);
            q = pi[m - 1];
        }
    }
    return shifts;
}

int main() {
    string T = "abracadabra abacadabra abracadabra";
    string P = "abra";

    auto pi = prefixFunction(P);
    cout << "π(P=\"" << P << "\") = ";
    for (int x : pi) cout << x << " ";
    cout << "\n";

    auto s1 = kmpMatch(T, P);
    cout << "KMP classical: ";
    for (int s : s1) cout << s << " ";
    cout << "\n";

    auto s2 = kmpRealTime(T, P);
    cout << "KMP real-time: ";
    for (int s : s2) cout << s << " ";
    cout << "\n";

    return 0;
}
