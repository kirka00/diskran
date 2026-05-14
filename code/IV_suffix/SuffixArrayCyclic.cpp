#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Построение суффиксного массива через цифровую сортировку
// циклических строк (метод удвоения, e-maxx / Manber–Myers).
// Сложность: O(n log n).
// Сортируем циклические подстроки длины 1, 2, 4, ..., 2^k >= n.
// Используем терминатор '$', меньший всех символов, чтобы порядок
// циклических подстрок длины >= n совпал с порядком обычных суффиксов.

vector<int> buildSA(string s) {
    s.push_back('$'); // терминатор — минимальный символ
    int n = (int)s.size();
    const int alphabet = 256;

    vector<int> p(n), c(n), cnt(max(alphabet, n), 0);

    // Фаза k = 0: сортируем символы подсчётом
    for (int i = 0; i < n; ++i) cnt[(unsigned char)s[i]]++;
    for (int i = 1; i < alphabet; ++i) cnt[i] += cnt[i - 1];
    for (int i = 0; i < n; ++i) p[--cnt[(unsigned char)s[i]]] = i;
    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if (s[p[i]] != s[p[i - 1]]) classes++;
        c[p[i]] = classes - 1;
    }

    // Фазы k = 0, 1, 2, ... пока 2^k < n
    vector<int> pn(n), cn(n);
    for (int h = 0; (1 << h) < n; ++h) {
        // сортировка по 2-й компоненте: сдвигаем p на 2^h влево
        for (int i = 0; i < n; ++i) {
            pn[i] = p[i] - (1 << h);
            if (pn[i] < 0) pn[i] += n;
        }
        // сортировка стабильно по 1-й компоненте (с подсчётом)
        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; ++i) cnt[c[pn[i]]]++;
        for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) p[--cnt[c[pn[i]]]] = pn[i];
        // пересчёт классов
        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; ++i) {
            pair<int,int> cur  = {c[p[i]],     c[(p[i]     + (1 << h)) % n]};
            pair<int,int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << h)) % n]};
            if (cur != prev) classes++;
            cn[p[i]] = classes - 1;
        }
        c = cn;
    }

    // удаляем суффикс, начинающийся с '$' (он встанет в начало, sa[0] = n-1)
    return p;
}

int main() {
    string s = "banana";
    auto sa = buildSA(s);
    s.push_back('$');

    cout << "SA: ";
    for (int x : sa) cout << x << " ";
    cout << "\nSorted suffixes:\n";
    for (int i = 0; i < (int)sa.size(); ++i)
        cout << "  " << i << ": " << s.substr(sa[i]) << "\n";

    return 0;
}
