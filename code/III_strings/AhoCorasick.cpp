#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

// Алгоритм Ахо-Корасик: поиск множества образцов в тексте за O(n + M + occ).
// 1) Строим бор всех образцов.
// 2) BFS-ом считаем суффиксные ссылки (fail) и output-ссылки.
// 3) При поиске двигаемся по δ(v, c) — функции переходов с откатом по fail.
// Источник: Гасфилд, гл. 3.4.

struct AC {
    struct Node {
        unordered_map<char, int> next; // переходы по символам
        int fail = 0;                  // суффиксная ссылка
        int outLink = -1;              // ближайшая по fail-цепочке "финальная" вершина (или -1)
        vector<int> patternIds;        // индексы образцов, оканчивающихся в этой вершине
    };

    vector<Node> nodes;
    vector<string> patterns;

    AC() { nodes.emplace_back(); /* root */ }

    void addPattern(const string& p) {
        int v = 0;
        for (char c : p) {
            auto it = nodes[v].next.find(c);
            if (it == nodes[v].next.end()) {
                nodes.emplace_back();
                nodes[v].next[c] = (int)nodes.size() - 1;
                v = (int)nodes.size() - 1;
            } else {
                v = it->second;
            }
        }
        nodes[v].patternIds.push_back((int)patterns.size());
        patterns.push_back(p);
    }

    // Вычисляем fail и outLink для всех вершин BFS-ом.
    void build() {
        queue<int> q;
        // дети корня имеют fail = 0
        for (auto& [c, v] : nodes[0].next) {
            nodes[v].fail = 0;
            q.push(v);
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& [c, v] : nodes[u].next) {
                // ищем fail для v: спускаемся по fail у u и пытаемся пройти по c
                int f = nodes[u].fail;
                while (f && !nodes[f].next.count(c)) f = nodes[f].fail;
                int fNext = nodes[f].next.count(c) ? nodes[f].next[c] : 0;
                if (fNext == v) fNext = 0; // защита от петли
                nodes[v].fail = fNext;
                // outLink: если fail-вершина финальная, она и есть outLink, иначе её outLink
                if (!nodes[fNext].patternIds.empty())
                    nodes[v].outLink = fNext;
                else
                    nodes[v].outLink = nodes[fNext].outLink;
                q.push(v);
            }
        }
    }

    // Переход δ(v, c) с откатом по fail
    int go(int v, char c) const {
        while (v && !nodes[v].next.count(c)) v = nodes[v].fail;
        auto it = nodes[v].next.find(c);
        return (it != nodes[v].next.end()) ? it->second : 0;
    }

    // Поиск всех вхождений всех образцов. Возвращает (pos, patternId).
    vector<pair<int,int>> search(const string& T) const {
        vector<pair<int,int>> result;
        int v = 0;
        for (int i = 0; i < (int)T.size(); ++i) {
            v = go(v, T[i]);
            // выводим все образцы, оканчивающиеся здесь или в outLink-цепочке
            int w = v;
            while (w != -1 && w != 0) {
                for (int id : nodes[w].patternIds) {
                    int start = i - (int)patterns[id].size() + 1;
                    result.emplace_back(start, id);
                }
                w = nodes[w].outLink;
            }
        }
        return result;
    }
};

int main() {
    AC ac;
    vector<string> patterns = {"he", "she", "his", "hers"};
    for (auto& p : patterns) ac.addPattern(p);
    ac.build();

    string T = "ushers";
    auto matches = ac.search(T);
    cout << "Текст: " << T << "\n";
    for (auto& [pos, id] : matches)
        cout << "найдено \"" << patterns[id] << "\" на позиции " << pos << "\n";

    return 0;
}
