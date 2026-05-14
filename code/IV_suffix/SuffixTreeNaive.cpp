#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// Наивное построение суффиксного дерева за O(n^2).
// Поочерёдно вставляем каждый суффикс в сжатый бор (compact trie).
// Метки рёбер храним как пары индексов [l, r) в исходной строке.
// Источник: Гасфилд, гл. 5.

struct STNode {
    unordered_map<char, int> next; // символ -> индекс ребёнка
    int l = 0, r = 0;              // метка ребра, ведущего в эту вершину: S[l..r)
    int suffixIndex = -1;          // у листа — индекс начала суффикса
};

class SuffixTreeNaive {
private:
    string S;
    vector<STNode> nodes;

    int newNode(int l, int r) {
        nodes.push_back({});
        nodes.back().l = l;
        nodes.back().r = r;
        return (int)nodes.size() - 1;
    }

    int edgeLen(int v) const { return nodes[v].r - nodes[v].l; }

    // вставка суффикса S[suf..n)
    void insertSuffix(int suf) {
        int v = 0; // корень
        int i = suf;
        int n = (int)S.size();
        while (i < n) {
            auto it = nodes[v].next.find(S[i]);
            if (it == nodes[v].next.end()) {
                // создаём новый лист с меткой S[i..n)
                int leaf = newNode(i, n);
                nodes[leaf].suffixIndex = suf;
                nodes[v].next[S[i]] = leaf;
                return;
            }
            int u = it->second;
            int len = edgeLen(u);
            int j = 0;
            while (j < len && i + j < n && S[nodes[u].l + j] == S[i + j]) ++j;
            if (j == len) {
                v = u;
                i += j;
            } else {
                // разрезаем ребро u: создаём середину mid
                int mid = newNode(nodes[u].l, nodes[u].l + j);
                nodes[v].next[S[nodes[u].l]] = mid;
                // прежний u теперь висит под mid
                nodes[u].l = nodes[u].l + j;
                nodes[mid].next[S[nodes[u].l]] = u;
                // создаём новый лист
                int leaf = newNode(i + j, n);
                nodes[leaf].suffixIndex = suf;
                nodes[mid].next[S[i + j]] = leaf;
                return;
            }
        }
        // суффикс полностью совпал — для строк с уникальным '$' такого не бывает,
        // но на случай отсутствия терминатора — пометим вершину как лист.
        nodes[v].suffixIndex = suf;
    }

public:
    SuffixTreeNaive(const string& s) : S(s) {
        if (!S.empty() && S.back() != '$') S.push_back('$'); // терминатор
        newNode(0, 0); // корень
        for (int i = 0; i < (int)S.size(); ++i) insertSuffix(i);
    }

    // Поиск подстроки P в S
    bool contains(const string& P) const {
        int v = 0;
        int i = 0;
        while (i < (int)P.size()) {
            auto it = nodes[v].next.find(P[i]);
            if (it == nodes[v].next.end()) return false;
            int u = it->second;
            int el = edgeLen(u);
            int j = 0;
            while (j < el && i + j < (int)P.size()) {
                if (P[i + j] != S[nodes[u].l + j]) return false;
                ++j;
            }
            i += j;
            v = u;
        }
        return true;
    }

    void dump() const {
        for (size_t v = 0; v < nodes.size(); ++v) {
            cout << "node " << v << " edge=\"" << S.substr(nodes[v].l, nodes[v].r - nodes[v].l) << "\"";
            if (nodes[v].suffixIndex >= 0) cout << " leaf(suf=" << nodes[v].suffixIndex << ")";
            cout << " -> ";
            for (auto& kv : nodes[v].next) cout << kv.first << ":" << kv.second << " ";
            cout << "\n";
        }
    }
};

int main() {
    SuffixTreeNaive st("banana");
    st.dump();

    for (auto& p : {"ana", "nan", "anaz", "banana"})
        cout << p << ": " << st.contains(p) << "\n";

    return 0;
}
