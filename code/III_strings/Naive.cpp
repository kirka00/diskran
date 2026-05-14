#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Наивный алгоритм поиска подстроки в строке.
// Сложность: O(n*m) в худшем случае.
// Источник: Кормен, гл. 32.1; Гасфилд, гл. 1.

vector<int> naiveMatch(const string& T, const string& P) {
    vector<int> shifts;
    int n = (int)T.size();
    int m = (int)P.size();
    if (m == 0 || m > n) return shifts;

    for (int s = 0; s <= n - m; ++s) {
        int j = 0;
        while (j < m && P[j] == T[s + j]) ++j;
        if (j == m) shifts.push_back(s);
    }
    return shifts;
}

int main() {
    string T = "abracadabra abacadabra abracadabra";
    string P = "abra";

    auto shifts = naiveMatch(T, P);
    cout << "Найдено вхождений: " << shifts.size() << "\n";
    for (int s : shifts) cout << "сдвиг " << s << "\n";
    return 0;
}
