#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Z-функция строки S (0-indexed).
// z[i] = длина наибольшей подстроки S[i..], совпадающей с префиксом S.
// Соглашение: z[0] = |S| (или 0 — здесь z[0] = 0 для удобства).
// Сложность: O(n).
// Источник: Гасфилд, гл. 1.3.

vector<int> zFunction(const string& s) {
    int n = (int)s.size();
    vector<int> z(n, 0);
    int l = 0, r = 0; // самый правый Z-блок [l, r]
    for (int i = 1; i < n; ++i) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

// Поиск подстроки P в тексте T за O(n + m) с помощью Z-функции.
// Строим S = P + '$' + T, $ не из алфавита, считаем Z; ищем z[i] = m.
vector<int> matchByZ(const string& T, const string& P) {
    string S = P + '$' + T;
    auto z = zFunction(S);
    int m = (int)P.size();
    vector<int> shifts;
    for (int i = m + 1; i < (int)S.size(); ++i)
        if (z[i] >= m)
            shifts.push_back(i - m - 1);
    return shifts;
}

int main() {
    string S = "aabcaabxaaaz";
    auto z = zFunction(S);
    cout << "S = " << S << "\nZ = ";
    for (int x : z) cout << x << " ";
    cout << "\n\n";

    string T = "abracadabra abacadabra abracadabra";
    string P = "abra";
    auto shifts = matchByZ(T, P);
    cout << "Поиск \"" << P << "\" в \"" << T << "\":\n";
    for (int s : shifts) cout << "сдвиг " << s << "\n";
    return 0;
}
