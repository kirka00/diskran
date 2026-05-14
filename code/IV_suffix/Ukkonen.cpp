#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// Алгоритм Укконена построения суффиксного дерева за O(n).
// Онлайн-алгоритм: обрабатывает строку по символам, поддерживая
// неявное суффиксное дерево.
//
// Ключевые компоненты:
//   - суффиксные ссылки (suffix links) для O(1) перехода к следующему суффиксу;
//   - "глобальный конец" — позволяет за O(1) удлинять все листья (трюк 1);
//   - skip/count при спуске.
// Источник: Гасфилд, гл. 6.
//
// Реализация хранит дерево как массив узлов, рёбра — пары (l, r),
// где r у листа — указатель на глобальный END.

struct UNode {
    int start;
    int* end;                 // указатель — для листьев это &leafEnd
    int suffixLink;
    unordered_map<char, int> next;
    int edgeLength(int pos) const { return *end - start + 1; }
};

class Ukkonen {
public:
    string text;
    vector<UNode> nodes;
    int root;
    int leafEnd;

    int activeNode, activeEdgeStart, activeLength;
    int remaining;
    int lastNewNode;

    Ukkonen(const string& s) : text(s + "$") {
        leafEnd = -1;
        root = newNode(-1, new int(-1));
        nodes[root].suffixLink = root;
        activeNode = root;
        activeEdgeStart = 0;
        activeLength = 0;
        remaining = 0;
        lastNewNode = -1;
        for (int i = 0; i < (int)text.size(); ++i)
            extend(i);
    }

    int newNode(int start, int* end) {
        nodes.push_back({});
        UNode& n = nodes.back();
        n.start = start;
        n.end = end;
        n.suffixLink = root;
        return (int)nodes.size() - 1;
    }

    int edgeLength(int v, int pos) const {
        if (v == root) return 0;
        return *nodes[v].end - nodes[v].start + 1;
    }

    // skip/count: если текущая позиция выходит за пределы ребра — спускаемся
    bool walkDown(int v, int pos) {
        int el = edgeLength(v, pos);
        if (activeLength >= el) {
            activeEdgeStart += el;
            activeLength -= el;
            activeNode = v;
            return true;
        }
        return false;
    }

    void extend(int pos) {
        leafEnd = pos;
        remaining++;
        lastNewNode = -1;

        while (remaining > 0) {
            if (activeLength == 0) activeEdgeStart = pos;

            char c = text[activeEdgeStart];
            auto it = nodes[activeNode].next.find(c);
            if (it == nodes[activeNode].next.end()) {
                // правило 2: создаём новый лист
                int leaf = newNode(pos, &leafEnd);
                nodes[activeNode].next[c] = leaf;
                if (lastNewNode != -1) {
                    nodes[lastNewNode].suffixLink = activeNode;
                    lastNewNode = -1;
                }
            } else {
                int v = it->second;
                if (walkDown(v, pos)) continue;
                // правило 3: символ уже есть — выходим (show-stopper)
                if (text[nodes[v].start + activeLength] == text[pos]) {
                    activeLength++;
                    if (lastNewNode != -1)
                        nodes[lastNewNode].suffixLink = activeNode;
                    lastNewNode = -1;
                    break;
                }
                // правило 2: разрезаем ребро
                int split = newNode(nodes[v].start, new int(nodes[v].start + activeLength - 1));
                nodes[activeNode].next[c] = split;
                int leaf = newNode(pos, &leafEnd);
                nodes[split].next[text[pos]] = leaf;
                nodes[v].start += activeLength;
                nodes[split].next[text[nodes[v].start]] = v;
                if (lastNewNode != -1)
                    nodes[lastNewNode].suffixLink = split;
                lastNewNode = split;
            }
            remaining--;
            if (activeNode == root && activeLength > 0) {
                activeLength--;
                activeEdgeStart = pos - remaining + 1;
            } else if (activeNode != root) {
                activeNode = nodes[activeNode].suffixLink;
            }
        }
    }

    bool contains(const string& P) {
        int v = root;
        int i = 0;
        while (i < (int)P.size()) {
            auto it = nodes[v].next.find(P[i]);
            if (it == nodes[v].next.end()) return false;
            int u = it->second;
            int len = *nodes[u].end - nodes[u].start + 1;
            for (int k = 0; k < len && i < (int)P.size(); ++k, ++i)
                if (P[i] != text[nodes[u].start + k]) return false;
            v = u;
        }
        return true;
    }
};

int main() {
    Ukkonen u("banana");
    cout << "Nodes: " << u.nodes.size() << "\n";
    for (auto& p : {"ana", "nan", "anaz", "banana", "ban"})
        cout << p << ": " << u.contains(p) << "\n";
    return 0;
}
