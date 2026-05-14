#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Алгоритм Бойера-Мура.
// Препроцессинг:
//   - правило плохого символа (bad-character): для каждого символа c
//     last[c] = последняя позиция c в P (или -1).
//   - правило хорошего суффикса (good-suffix): для каждой позиции j
//     gs[j] = величина сдвига при несовпадении на позиции j (после совпадения P[j+1..m-1]).
// Сравнение справа налево. Сдвиг = max(bad-char, good-suffix).
// Источник: Гасфилд, гл. 2.

static const int SIGMA = 256;

// Правило плохого символа
vector<int> buildBadChar(const string& P) {
    vector<int> last(SIGMA, -1);
    for (int i = 0; i < (int)P.size(); ++i)
        last[(unsigned char)P[i]] = i;
    return last;
}

// Правило хорошего суффикса (стандартная реализация по Гасфилду через массив N — z-функцию обратной строки)
vector<int> buildGoodSuffix(const string& P) {
    int m = (int)P.size();
    vector<int> gs(m + 1, m);     // gs[j] — сдвиг, если несовпадение в позиции j (0-indexed)
    vector<int> border(m + 1, 0); // вспомогательное

    // Шаг 1: для каждого j находим наименьшее i: суффикс P[j..m-1] совпадает
    //        с подстрокой P[i..i+m-j-1] и P[i-1] != P[j-1]
    // Для простоты используем стандартный O(m^2)-вариант (учебный).
    for (int i = 0; i < m; ++i) {
        for (int j = i + 1; j <= m; ++j) {
            int len = m - j;
            // совпадает ли суффикс длины len с подстрокой P[i..i+len-1]?
            // и P[i-1] != P[j-1]?
            bool ok = true;
            for (int t = 0; t < len; ++t)
                if (P[i + t] != P[j + t]) { ok = false; break; }
            if (ok && (i == 0 || P[i - 1] != P[j - 1])) {
                if (gs[j] > j - i) gs[j] = j - i;
            }
        }
    }

    // Шаг 2 (случай b): если нет такого i, ищем наибольший префикс P,
    // являющийся суффиксом P[j..m-1].
    int longestBorder = 0;
    for (int j = m; j >= 0; --j) {
        // longestBorder обновляется, если P[0..k-1] == P[m-k..m-1]
        // для текущего "размера хвоста" m - j
        int suffLen = m - j;
        int k = 0;
        // proper border: t < m (исключаем тривиальное t = m)
        for (int t = 1; t <= suffLen && t < m; ++t) {
            if (P.substr(0, t) == P.substr(m - t, t)) k = t;
        }
        border[j] = k;
        if (gs[j] == m && border[j] > 0)
            gs[j] = m - border[j];
    }

    return gs;
}

vector<int> boyerMooreMatch(const string& T, const string& P) {
    int n = (int)T.size(), m = (int)P.size();
    vector<int> shifts;
    if (m == 0 || m > n) return shifts;

    auto bc = buildBadChar(P);
    auto gs = buildGoodSuffix(P);

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && P[j] == T[s + j]) --j;

        if (j < 0) {
            shifts.push_back(s);
            s += gs[0];
        } else {
            int bcShift = j - bc[(unsigned char)T[s + j]];
            if (bcShift < 1) bcShift = 1;
            int gsShift = gs[j + 1];
            s += max(bcShift, gsShift);
        }
    }
    return shifts;
}

int main() {
    string T = "GCATCGCAGAGAGTATACAGTACG";
    string P = "GCAGAGAG";

    auto shifts = boyerMooreMatch(T, P);
    cout << "Найдено: " << shifts.size() << " вхождений\n";
    for (int s : shifts) cout << "сдвиг " << s << "\n";

    return 0;
}
