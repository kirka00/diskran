#include <iostream>
#include <random>
using namespace std;

// Декартово дерево (Treap = Tree + Heap)
// Каждый узел хранит пару (key, priority).
// По key — BST, по priority — макс-куча. Priority выбирается случайно.
// При случайных приоритетах ожидаемая высота O(log n).
// Источник: Seidel, Aragon "Randomized Search Trees"; Mehta гл. 28; ИТМО wiki.

struct Node {
    int key;
    int priority;
    Node *left, *right;
    Node(int k, int p) : key(k), priority(p), left(nullptr), right(nullptr) {}
};

class Treap {
private:
    Node* root;
    mt19937 rng;

    // merge: объединить два treap'а, причём все ключи L < все ключи R
    Node* merge(Node* L, Node* R) {
        if (!L) return R;
        if (!R) return L;
        if (L->priority > R->priority) {
            L->right = merge(L->right, R);
            return L;
        } else {
            R->left = merge(L, R->left);
            return R;
        }
    }

    // split: T -> (L, R), L содержит ключи <= k, R — остальные
    void split(Node* T, int k, Node*& L, Node*& R) {
        if (!T) { L = R = nullptr; return; }
        if (T->key <= k) {
            split(T->right, k, T->right, R);
            L = T;
        } else {
            split(T->left, k, L, T->left);
            R = T;
        }
    }

    Node* searchNode(Node* T, int k) {
        if (!T) return nullptr;
        if (T->key == k) return T;
        return (k < T->key) ? searchNode(T->left, k) : searchNode(T->right, k);
    }

    void clear(Node* T) {
        if (!T) return;
        clear(T->left);
        clear(T->right);
        delete T;
    }

    void _print(Node* T, int level) {
        if (!T) return;
        _print(T->right, level + 1);
        for (int i = 0; i < level * 4; i++) cout << " ";
        cout << T->key << "(" << T->priority << ")" << endl;
        _print(T->left, level + 1);
    }

public:
    Treap() : root(nullptr), rng(random_device{}()) {}
    ~Treap() { clear(root); }

    bool contains(int k) { return searchNode(root, k) != nullptr; }

    void insert(int k) {
        // Через split + merge: ключи <= k-1 в L, остальные в R
        Node *L, *R;
        split(root, k - 1, L, R);
        Node* m = new Node(k, (int)rng());
        root = merge(merge(L, m), R);
    }

    void remove(int k) {
        // (L, M) = split(root, k-1); (K, R) = split(M, k); root = merge(L, R)
        Node *L, *M, *K, *R;
        split(root, k - 1, L, M);
        split(M, k, K, R);
        if (K) {
            delete K; // удаляем найденный единственный узел с ключом k
        }
        root = merge(L, R);
    }

    void print() {
        if (!root) { cout << "Empty\n"; return; }
        _print(root, 0);
        cout << "------------------------" << endl;
    }
};

int main() {
    Treap t;
    int vals[] = {50, 30, 70, 20, 40, 60, 80};
    for (int v : vals) t.insert(v);

    cout << "After inserts:\n";
    t.print();

    cout << "contains(40) = " << t.contains(40) << "\n";
    cout << "contains(45) = " << t.contains(45) << "\n";

    t.remove(30);
    cout << "After remove 30:\n";
    t.print();

    return 0;
}
