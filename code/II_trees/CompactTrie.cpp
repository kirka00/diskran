#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

// Compact trie (сжатый бор)
// Внутренняя вершина имеет >= 2 детей; рёбра помечены непустыми подстроками.
// Хранение меток рёбер как пары (l, r) индексов в исходных строках — O(n) памяти.
// В этой простой реализации метки рёбер хранятся явно (как std::string)
// — удобно для демонстрации операций; для O(n) памяти надо хранить как (lo, hi).

struct CNode {
    unordered_map<char, pair<string, CNode*>> children; // первый символ -> (метка ребра, ребёнок)
    bool isTerminal = false;
};

class CompactTrie {
private:
    CNode* root;

    int commonPrefix(const string& a, const string& b) const {
        int i = 0, n = (int)min(a.size(), b.size());
        while (i < n && a[i] == b[i]) i++;
        return i;
    }

    void clear(CNode* n) {
        if (!n) return;
        for (auto& kv : n->children) clear(kv.second.second);
        delete n;
    }

public:
    CompactTrie() : root(new CNode()) {}
    ~CompactTrie() { clear(root); }

    void insert(const string& s) {
        CNode* cur = root;
        int pos = 0;
        while (pos < (int)s.size()) {
            char c = s[pos];
            auto it = cur->children.find(c);
            if (it == cur->children.end()) {
                // создаём новый лист с меткой ребра — остаток s
                CNode* nn = new CNode();
                nn->isTerminal = true;
                cur->children[c] = {s.substr(pos), nn};
                return;
            }
            string& edge = it->second.first;
            CNode* child = it->second.second;

            int cp = commonPrefix(edge, s.substr(pos));
            if (cp == (int)edge.size()) {
                // спускаемся в child, продолжаем дальше
                cur = child;
                pos += cp;
                if (pos == (int)s.size()) {
                    cur->isTerminal = true;
                    return;
                }
            } else {
                // разрезаем ребро: создаём промежуточный узел
                CNode* mid = new CNode();
                string oldEdgeRest = edge.substr(cp);
                string newEdgeRest = s.substr(pos + cp);

                // ребро cur -> mid с меткой edge[0..cp)
                cur->children[c] = {edge.substr(0, cp), mid};
                // ребро mid -> прежний child
                mid->children[oldEdgeRest[0]] = {oldEdgeRest, child};

                if (newEdgeRest.empty()) {
                    mid->isTerminal = true;
                } else {
                    CNode* leaf = new CNode();
                    leaf->isTerminal = true;
                    mid->children[newEdgeRest[0]] = {newEdgeRest, leaf};
                }
                return;
            }
        }
        cur->isTerminal = true;
    }

    bool contains(const string& s) const {
        CNode* cur = root;
        int pos = 0;
        while (pos < (int)s.size()) {
            auto it = cur->children.find(s[pos]);
            if (it == cur->children.end()) return false;
            const string& edge = it->second.first;
            if ((int)s.size() - pos < (int)edge.size()) return false;
            for (int i = 0; i < (int)edge.size(); ++i)
                if (s[pos + i] != edge[i]) return false;
            pos += edge.size();
            cur = it->second.second;
        }
        return cur->isTerminal;
    }
};

int main() {
    CompactTrie ct;
    for (auto& s : {"romane", "romanus", "romulus", "rubens", "ruber", "rubicon", "rubicundus"})
        ct.insert(s);

    for (auto& s : {"romane", "roman", "romanus", "ruber", "rubic", "rubicon"})
        cout << s << ": " << ct.contains(s) << "\n";

    return 0;
}
