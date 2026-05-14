#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

// Trie (бор, префиксное дерево)
// Используется хеш-таблица переходов — экономия памяти на разреженном алфавите.
// Время операций: O(m), где m — длина строки.
// Источник: Mehta, гл. 28; Гасфилд, гл. 6.

struct Node {
    unordered_map<char, Node*> children;
    bool isTerminal = false;
};

class Trie {
private:
    Node* root;

    void clear(Node* node) {
        if (!node) return;
        for (auto& [c, child] : node->children) clear(child);
        delete node;
    }

    // Возвращает true, если после удаления узел можно удалить
    bool removeRec(Node* node, const string& s, int pos) {
        if (!node) return false;
        if (pos == (int)s.size()) {
            if (!node->isTerminal) return false;
            node->isTerminal = false;
        } else {
            auto it = node->children.find(s[pos]);
            if (it == node->children.end()) return false;
            if (removeRec(it->second, s, pos + 1)) {
                delete it->second;
                node->children.erase(it);
            }
        }
        return !node->isTerminal && node->children.empty();
    }

public:
    Trie() : root(new Node()) {}
    ~Trie() { clear(root); }

    void insert(const string& s) {
        Node* cur = root;
        for (char c : s) {
            auto it = cur->children.find(c);
            if (it == cur->children.end()) {
                Node* nn = new Node();
                cur->children[c] = nn;
                cur = nn;
            } else {
                cur = it->second;
            }
        }
        cur->isTerminal = true;
    }

    bool contains(const string& s) const {
        Node* cur = root;
        for (char c : s) {
            auto it = cur->children.find(c);
            if (it == cur->children.end()) return false;
            cur = it->second;
        }
        return cur->isTerminal;
    }

    // Есть ли в боре строка с данным префиксом?
    bool hasPrefix(const string& s) const {
        Node* cur = root;
        for (char c : s) {
            auto it = cur->children.find(c);
            if (it == cur->children.end()) return false;
            cur = it->second;
        }
        return true;
    }

    void remove(const string& s) { removeRec(root, s, 0); }
};

int main() {
    Trie t;
    for (auto& s : {"cat", "car", "card", "dog", "dot"}) t.insert(s);

    for (auto& s : {"cat", "car", "carr", "do", "dog", "dot"})
        cout << s << ": contains=" << t.contains(s)
             << " prefix=" << t.hasPrefix(s) << "\n";

    t.remove("car");
    cout << "After remove(\"car\"):\n";
    cout << "car: contains=" << t.contains("car") << "\n";
    cout << "card: contains=" << t.contains("card") << "\n";

    return 0;
}
