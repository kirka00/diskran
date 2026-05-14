#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Алгоритм Апостолико-Джанкарло.
// Улучшение Бойера-Мура: добавляется массив M[h] — длина суффикса P,
// который совпал с T в окне, заканчивающемся в позиции h.
// Используя M[h] вместе с N[j] (z-функция реверса P), можно пропускать
// уже сравнённые символы и гарантировать худший случай O(n).
//
// Используется тот же препроцессинг, что и в BM (bad-char, good-suffix);
// дополнительно — массив N.
// Источник: Гасфилд, гл. 3.1.

static const int SIGMA = 256;

vector<int> buildBadCharAG(const string& P) {
    vector<int> last(SIGMA, -1);
    for (int i = 0; i < (int)P.size(); ++i)
        last[(unsigned char)P[i]] = i;
    return last;
}

// N[i] = длина наибольшего суффикса P[0..i], совпадающего с суффиксом P.
// Эквивалентно z-функции реверса P (с учётом разворота индексов).
vector<int> buildN(const string& P) {
    int m = (int)P.size();
    string R(P.rbegin(), P.rend());
    vector<int> z(m, 0);
    int l = 0, r = 0;
    for (int i = 1; i < m; ++i) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < m && R[z[i]] == R[i + z[i]]) ++z[i];
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    vector<int> N(m, 0);
    for (int i = 0; i < m - 1; ++i) N[i] = z[m - 1 - i];
    N[m - 1] = m;
    return N;
}

// Хороший суффикс через N (учебная O(m) реализация).
vector<int> buildGoodSuffixAG(const string& P) {
    int m = (int)P.size();
    auto N = buildN(P);
    vector<int> L(m + 1, 0);  // L'[i]: наибольшее j<m: N[j]=m-i и P[j-(m-i)] != P[i-1]
    vector<int> l(m + 1, 0);  // l'[i]: наибольшее j<m-i: N[j]=j

    for (int j = 0; j < m - 1; ++j) {
        int i = m - N[j];
        if (i < m) L[i] = j;
    }
    // l'[i] — наибольший суффикс P[i..m-1], являющийся префиксом P
    for (int j = m - 1; j >= 0; --j) {
        if (N[j] == j + 1) {
            // P[0..j] совпадает с суффиксом, значит длина суффикса j+1 — префикс
            // подставим в l'[i] для i = m - (j+1)
            int i = m - (j + 1);
            if (l[i] == 0) l[i] = j + 1;
        }
    }
    // распространим l' вниз: l'[i] = max(l'[i], l'[i+1])
    for (int i = m - 1; i >= 0; --i)
        if (l[i] == 0) l[i] = l[i + 1];

    // Сдвиг по правилу хорошего суффикса
    vector<int> gs(m + 1, 0);
    for (int i = 0; i < m; ++i) {
        if (L[i] > 0) gs[i] = m - 1 - L[i];
        else if (l[i] > 0) gs[i] = m - l[i];
        else gs[i] = m;
    }
    gs[m] = 1;
    return gs;
}

vector<int> apostolicoGiancarloMatch(const string& T, const string& P) {
    int n = (int)T.size(), m = (int)P.size();
    vector<int> shifts;
    if (m == 0 || m > n) return shifts;

    auto bc = buildBadCharAG(P);
    auto N  = buildN(P);
    auto gs = buildGoodSuffixAG(P);

    vector<int> M(n, 0);

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        int matched = 0;     // длина уже подтверждённого совпадения суффикса
        bool mismatch = false;

        // Идём справа налево, используя M и N
        while (j >= 0) {
            int h = s + j;
            int Mh = M[h];
            int Nj = N[j];

            if (Mh == 0) {
                // эта позиция ещё не сравнивалась — обычное сравнение
                if (P[j] == T[s + j]) { --j; ++matched; }
                else { mismatch = true; break; }
            } else if (Mh > Nj) {
                // длина прежнего совпадения > N[j] => позиция j - Nj несовпадает
                j -= Nj;
                matched += Nj;
                mismatch = true;
                break;
            } else if (Mh < Nj) {
                // прежнее короткое совпадение — пропускаем Mh символов
                j -= Mh;
                matched += Mh;
            } else { // Mh == Nj
                j -= Mh;
                matched += Mh;
            }
        }

        int gsShift, bcShift;
        if (!mismatch && j < 0) {
            shifts.push_back(s);
            M[s + m - 1] = m;
            gsShift = gs[0];
            bcShift = 1;
        } else {
            M[s + m - 1] = matched;
            gsShift = gs[j + 1];
            bcShift = max(1, j - bc[(unsigned char)T[s + j]]);
        }
        s += max(gsShift, bcShift);
    }
    return shifts;
}

int main() {
    string T = "GCATCGCAGAGAGTATACAGTACG";
    string P = "GCAGAGAG";

    auto shifts = apostolicoGiancarloMatch(T, P);
    cout << "AG: найдено " << shifts.size() << " вхождений\n";
    for (int s : shifts) cout << "сдвиг " << s << "\n";

    return 0;
}
