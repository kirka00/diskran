#include <iostream>
#include <queue>
using namespace std;

// 2-3-4 дерево (частный случай B-дерева со степенью t = 2).
// Узлы: 2-узел (1 ключ, 2 ребёнка), 3-узел (2 ключа, 3 ребёнка),
// 4-узел (3 ключа, 4 ребёнка). Все листья на одной глубине.
// Здесь — классическая top-down реализация: расщепляем 4-узлы при спуске.
// Источник: Седжвик, гл. 13.

struct Node {
    int n = 0;               // число ключей
    int keys[3];             // максимум 3 ключа
    Node* children[4] = {};  // максимум 4 ребёнка
    bool leaf = true;

    bool isFull() const { return n == 3; }
};

class Two34 {
private:
    Node* root = nullptr;

    // Разбиение полного узла-ребёнка y = parent->children[i].
    // Средний ключ y уходит в parent на позицию i.
    void splitChild(Node* parent, int i) {
        Node* y = parent->children[i];
        Node* z = new Node();
        z->leaf = y->leaf;
        z->n = 1;
        z->keys[0] = y->keys[2];
        if (!y->leaf) {
            z->children[0] = y->children[2];
            z->children[1] = y->children[3];
            y->children[2] = y->children[3] = nullptr;
        }
        y->n = 1; // средний ключ уйдёт наверх, остался один (keys[0])
        int mid = y->keys[1];

        // сдвигаем детей родителя
        for (int j = parent->n; j >= i + 1; --j)
            parent->children[j + 1] = parent->children[j];
        parent->children[i + 1] = z;
        // сдвигаем ключи родителя
        for (int j = parent->n - 1; j >= i; --j)
            parent->keys[j + 1] = parent->keys[j];
        parent->keys[i] = mid;
        parent->n++;
    }

    void insertNonFull(Node* x, int k) {
        int i = x->n - 1;
        if (x->leaf) {
            while (i >= 0 && k < x->keys[i]) {
                x->keys[i + 1] = x->keys[i];
                --i;
            }
            x->keys[i + 1] = k;
            x->n++;
        } else {
            while (i >= 0 && k < x->keys[i]) --i;
            ++i;
            if (x->children[i]->isFull()) {
                splitChild(x, i);
                if (k > x->keys[i]) ++i;
            }
            insertNonFull(x->children[i], k);
        }
    }

    bool searchRec(Node* x, int k) const {
        int i = 0;
        while (i < x->n && k > x->keys[i]) ++i;
        if (i < x->n && k == x->keys[i]) return true;
        if (x->leaf) return false;
        return searchRec(x->children[i], k);
    }

    void clear(Node* x) {
        if (!x) return;
        if (!x->leaf)
            for (int i = 0; i <= x->n; ++i)
                clear(x->children[i]);
        delete x;
    }

public:
    Two34() = default;
    ~Two34() { clear(root); }

    bool contains(int k) const {
        return root ? searchRec(root, k) : false;
    }

    void insert(int k) {
        if (!root) {
            root = new Node();
            root->keys[0] = k;
            root->n = 1;
            return;
        }
        if (root->isFull()) {
            // создаём новый корень и разбиваем старый
            Node* s = new Node();
            s->leaf = false;
            s->children[0] = root;
            splitChild(s, 0);
            root = s;
        }
        insertNonFull(root, k);
    }

    void bfs() const {
        if (!root) { cout << "Empty\n"; return; }
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            int sz = q.size();
            while (sz--) {
                Node* x = q.front(); q.pop();
                cout << "[";
                for (int i = 0; i < x->n; ++i)
                    cout << x->keys[i] << (i + 1 < x->n ? "," : "");
                cout << "] ";
                if (!x->leaf)
                    for (int i = 0; i <= x->n; ++i)
                        if (x->children[i]) q.push(x->children[i]);
            }
            cout << "| ";
        }
        cout << "\n";
    }
};

int main() {
    Two34 t;
    int vals[] = {50, 30, 70, 20, 40, 60, 80, 10, 35, 45, 55, 65};
    for (int v : vals) {
        t.insert(v);
        cout << "insert " << v << ": ";
        t.bfs();
    }

    for (int k : {35, 33, 45, 100})
        cout << "contains(" << k << ") = " << t.contains(k) << "\n";

    return 0;
}
