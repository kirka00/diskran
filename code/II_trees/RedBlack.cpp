#include <iostream>
using namespace std;

// Красно-чёрное дерево (Кормен, гл. 13)
// Свойства:
//   1. Каждый узел красный или чёрный.
//   2. Корень — чёрный.
//   3. Каждый NIL-лист — чёрный.
//   4. Если узел красный — оба сына чёрные.
//   5. Для каждого узла все пути в потомки-NIL содержат одинаковое число чёрных узлов.
// Высота: h <= 2 log2(n+1). Все операции O(log n).

enum Color { RED, BLACK };

struct Node {
    int val;
    Color color;
    Node *left, *right, *parent;
    Node(int v, Color c = RED) : val(v), color(c), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RBTree {
private:
    Node* NIL;
    Node* root;

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != NIL) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == NIL) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != NIL) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == NIL) root = x;
        else if (y == y->parent->left) y->parent->left = x;
        else y->parent->right = x;
        x->right = y;
        y->parent = x;
    }

    // Восстановление после вставки (Кормен, RB-INSERT-FIXUP)
    void insertFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right; // дядя
                if (y->color == RED) {
                    // Случай 1: дядя красный — перекраска
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        // Случай 2: зигзаг — сводим к случаю 3
                        z = z->parent;
                        leftRotate(z);
                    }
                    // Случай 3: по линии — поворот + перекраска
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            } else {
                // Симметрично
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rightRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    // Замена поддерева u на v (для удаления)
    void transplant(Node* u, Node* v) {
        if (u->parent == NIL) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    Node* minimum(Node* x) {
        while (x->left != NIL) x = x->left;
        return x;
    }

    // Восстановление после удаления (Кормен, RB-DELETE-FIXUP)
    void deleteFixup(Node* x) {
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                Node* w = x->parent->right;
                if (w->color == RED) {
                    // Случай 1: брат красный
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    // Случай 2: оба племянника чёрные
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        // Случай 3: правый племянник чёрный
                        w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }
                    // Случай 4
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                Node* w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    void clear(Node* node) {
        if (node == NIL) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    void _print(Node* node, int level) const {
        if (node == NIL) return;
        _print(node->right, level + 1);
        for (int i = 0; i < level * 4; i++) cout << " ";
        cout << node->val << (node->color == RED ? "R" : "B") << endl;
        _print(node->left, level + 1);
    }

public:
    RBTree() {
        NIL = new Node(0, BLACK);
        root = NIL;
    }

    ~RBTree() {
        clear(root);
        delete NIL;
    }

    Node* search(int val) {
        Node* cur = root;
        while (cur != NIL && cur->val != val)
            cur = (val < cur->val) ? cur->left : cur->right;
        return cur == NIL ? nullptr : cur;
    }

    void insert(int val) {
        Node* z = new Node(val, RED);
        z->left = z->right = z->parent = NIL;

        Node* y = NIL;
        Node* x = root;
        while (x != NIL) {
            y = x;
            x = (z->val < x->val) ? x->left : x->right;
        }
        z->parent = y;
        if (y == NIL) root = z;
        else if (z->val < y->val) y->left = z;
        else y->right = z;

        insertFixup(z);
    }

    void remove(int val) {
        Node* z = root;
        while (z != NIL && z->val != val)
            z = (val < z->val) ? z->left : z->right;
        if (z == NIL) return;

        Node* y = z;
        Node* x;
        Color yOrig = y->color;

        if (z->left == NIL) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == NIL) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOrig = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        if (yOrig == BLACK) deleteFixup(x);
    }

    void print() const {
        if (root == NIL) { cout << "Empty\n"; return; }
        _print(root, 0);
        cout << "------------------------" << endl;
    }
};

int main() {
    RBTree tree;
    int vals[] = {50, 30, 70, 20, 40, 60, 80, 10, 35};
    for (int v : vals) tree.insert(v);
    cout << "After inserts:\n";
    tree.print();

    tree.remove(30);
    cout << "After remove 30:\n";
    tree.print();

    tree.remove(50);
    cout << "After remove 50 (root):\n";
    tree.print();

    return 0;
}
