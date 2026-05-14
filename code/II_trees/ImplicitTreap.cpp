#include <iostream>
#include <random>
using namespace std;

// Неявное декартово дерево (Implicit Treap)
// Ключом служит позиция элемента в симметричном обходе (in-order),
// то есть индекс в массиве. Ключ не хранится — вместо этого у каждой
// вершины хранится size — размер поддерева.
// Поддерживаемые операции за O(log n):
//   - доступ по индексу
//   - вставка на позицию
//   - удаление по позиции
//   - дополнительно: reverse подотрезка с push-down
// Источник: ИТМО wiki "Декартово дерево по неявному ключу".

struct Node {
    int value;
    int priority;
    int size;
    bool rev;          // ленивая метка переворота
    Node *left, *right;
    Node(int v, int p)
        : value(v), priority(p), size(1), rev(false), left(nullptr), right(nullptr) {}
};

int sz(Node* t) { return t ? t->size : 0; }

void update(Node* t) {
    if (t) t->size = 1 + sz(t->left) + sz(t->right);
}

void push(Node* t) {
    if (t && t->rev) {
        swap(t->left, t->right);
        if (t->left) t->left->rev ^= 1;
        if (t->right) t->right->rev ^= 1;
        t->rev = false;
    }
}

class ImplicitTreap {
private:
    Node* root;
    mt19937 rng;

    // split по позиции: левое дерево содержит первые k элементов.
    void split(Node* T, int k, Node*& L, Node*& R) {
        if (!T) { L = R = nullptr; return; }
        push(T);
        int curKey = sz(T->left);
        if (curKey >= k) {
            split(T->left, k, L, T->left);
            R = T;
        } else {
            split(T->right, k - curKey - 1, T->right, R);
            L = T;
        }
        update(T);
    }

    Node* merge(Node* L, Node* R) {
        if (!L) return R;
        if (!R) return L;
        push(L); push(R);
        if (L->priority > R->priority) {
            L->right = merge(L->right, R);
            update(L);
            return L;
        } else {
            R->left = merge(L, R->left);
            update(R);
            return R;
        }
    }

    void clear(Node* T) {
        if (!T) return;
        clear(T->left);
        clear(T->right);
        delete T;
    }

    void _print(Node* T) {
        if (!T) return;
        push(T);
        _print(T->left);
        cout << T->value << " ";
        _print(T->right);
    }

public:
    ImplicitTreap() : root(nullptr), rng(random_device{}()) {}
    ~ImplicitTreap() { clear(root); }

    int size() const { return sz(root); }

    // Вставить value на позицию pos (0-indexed)
    void insert(int pos, int value) {
        Node *L, *R;
        split(root, pos, L, R);
        Node* m = new Node(value, (int)rng());
        root = merge(merge(L, m), R);
    }

    // Удалить элемент на позиции pos
    void erase(int pos) {
        Node *L, *M, *K, *R;
        split(root, pos, L, M);
        split(M, 1, K, R);
        if (K) delete K;
        root = merge(L, R);
    }

    // Развернуть подотрезок [l, r] (0-indexed, оба включительно)
    void reverse(int l, int r) {
        Node *A, *B, *C;
        split(root, l, A, B);
        split(B, r - l + 1, B, C);
        if (B) B->rev ^= 1;
        root = merge(merge(A, B), C);
    }

    // Доступ по индексу
    int at(int pos) {
        Node* t = root;
        while (t) {
            push(t);
            int left = sz(t->left);
            if (pos == left) return t->value;
            if (pos < left) t = t->left;
            else { pos -= left + 1; t = t->right; }
        }
        throw out_of_range("index out of range");
    }

    void print() {
        _print(root);
        cout << "\n";
    }
};

int main() {
    ImplicitTreap arr;
    // Соберём массив 1..7
    for (int i = 0; i < 7; i++) arr.insert(i, i + 1);
    cout << "Array: "; arr.print();

    arr.reverse(1, 4);
    cout << "After reverse [1..4]: "; arr.print();

    arr.insert(2, 99);
    cout << "After insert 99 at pos 2: "; arr.print();

    arr.erase(0);
    cout << "After erase pos 0: "; arr.print();

    cout << "arr[3] = " << arr.at(3) << "\n";

    return 0;
}
