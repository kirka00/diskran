#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Суффиксный массив + LCP + поиск подстроки.
// 1) Простое построение SA через std::sort за O(n log^2 n) (для демонстрации).
// 2) Алгоритм Касаи для LCP за O(n) при готовом SA.
// 3) Поиск подстроки бинарным поиском за O(m log n).
// Источник: Гасфилд, гл. 7.14.

vector<int> buildSA_naive(const string& s) {
    int n = (int)s.size();
    vector<int> sa(n);
    for (int i = 0; i < n; ++i) sa[i] = i;
    sort(sa.begin(), sa.end(), [&](int a, int b) {
        return s.compare(a, string::npos, s, b, string::npos) < 0;
    });
    return sa;
}

// LCP-массив по Касаи за O(n).
vector<int> buildLCP_kasai(const string& s, const vector<int>& sa) {
    int n = (int)s.size();
    vector<int> rank(n, 0), lcp(n, 0);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; ++i) {
        if (rank[i] > 0) {
            int j = sa[rank[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
            lcp[rank[i]] = h;
            if (h > 0) --h;
        } else {
            h = 0;
        }
    }
    return lcp;
}

// Поиск всех вхождений P в s через бинарный поиск по SA. O(m log n).
pair<int,int> searchRange(const string& s, const vector<int>& sa, const string& P) {
    int n = (int)s.size(), m = (int)P.size();
    // нижняя граница
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (s.compare(sa[mid], m, P) < 0) lo = mid + 1;
        else hi = mid;
    }
    int L = lo;
    lo = 0; hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (s.compare(sa[mid], m, P) <= 0) lo = mid + 1;
        else hi = mid;
    }
    int R = lo;
    return {L, R};
}

int main() {
    string s = "banana$";
    auto sa = buildSA_naive(s);
    auto lcp = buildLCP_kasai(s, sa);

    cout << "SA:  ";
    for (int x : sa) cout << x << " ";
    cout << "\nSuffixes:\n";
    for (int i = 0; i < (int)sa.size(); ++i)
        cout << "  " << i << ": " << s.substr(sa[i]) << "\n";

    cout << "LCP: ";
    for (int x : lcp) cout << x << " ";
    cout << "\n";

    string P = "ana";
    auto [L, R] = searchRange(s, sa, P);
    cout << "Вхождений \"" << P << "\": " << (R - L) << ": ";
    for (int i = L; i < R; ++i) cout << sa[i] << " ";
    cout << "\n";

    return 0;
}
