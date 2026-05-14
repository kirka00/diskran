#include <iostream>
#include <queue> 

using namespace std;

class Node {
public:
    int val_size;
    int* values;
    Node** children;
    bool is_leaf;
    
    Node(int t, bool leaf) {
        this->val_size = 0;
        this->is_leaf = leaf;
        // Узел может содержать до 2t - 1 ключей
        this->values = new int[2 * t - 1];
        // И до 2t потомков
        this->children = new Node*[2 * t];
        for (int i = 0; i < 2 * t; i++) this->children[i] = nullptr;
    }

    ~Node() {
        delete[] values;
        delete[] children;
    }
};

class BTree {
private:
    int t; // Минимальная степень
    Node* root;

    // Рекурсивное удаление для предотвращения утечек памяти
    void clear(Node* node) {
        if (node) {
            if (!node->is_leaf) {
                for (int i = 0; i <= node->val_size; i++)
                    clear(node->children[i]);
            }
            delete node;
        }
    }

    void splitChild(Node* parent, int i, Node* y) {
        // y - полный узел (2t - 1 ключей)
        Node* z = new Node(t, y->is_leaf);
        z->val_size = t - 1;

        // 1. Копируем последние (t-1) ключей из y в z
        for (int j = 0; j < t - 1; j++) {
            z->values[j] = y->values[j + t];
        }

        // 2. Копируем последних t детей из y в z
        if (!y->is_leaf) {
            for (int j = 0; j < t; j++) {
                z->children[j] = y->children[j + t];
            }
        }

        // 3. Уменьшаем размер y (теперь там t-1 ключей, t-й уходит наверх)
        y->val_size = t - 1;

        // 4. Сдвигаем детей родителя, чтобы вставить z
        for (int j = parent->val_size; j >= i + 1; j--) {
            parent->children[j + 1] = parent->children[j];
        }
        parent->children[i + 1] = z;

        // 5. Сдвигаем ключи родителя, чтобы вставить медиану из y
        for (int j = parent->val_size - 1; j >= i; j--) {
            parent->values[j + 1] = parent->values[j];
        }
        parent->values[i] = y->values[t - 1];
        parent->val_size++;
    }

    void insertNonFull(Node* node, int val) {
        int i = node->val_size - 1;

        if (node->is_leaf) {
            // Вставка в лист со сдвигом
            while (i >= 0 && node->values[i] > val) {
                node->values[i + 1] = node->values[i];
                i--;
            }
            node->values[i + 1] = val;
            node->val_size++;
        } else {
            // Поиск ребенка для спуска
            while (i >= 0 && node->values[i] > val) i--;
            i++;

            // Если ребенок полный — сначала делим его
            if (node->children[i]->val_size == 2 * t - 1) {
                splitChild(node, i, node->children[i]);
                if (node->values[i] < val) i++;
            }
            insertNonFull(node->children[i], val);
        }
    }

public:
    BTree(int t) {
        this->t = t;
        this->root = nullptr;
    }

    ~BTree() {
        clear(root);
    }

    void insert(int val) {
        if (root == nullptr) {
            root = new Node(t, true);
            root->values[0] = val;
            root->val_size = 1;
            return;
        }

        // Если корень полный, дерево растет вверх
        if (root->val_size == 2 * t - 1) {
            Node* s = new Node(t, false);
            s->children[0] = root;
            splitChild(s, 0, root);
            
            int i = 0;
            if (s->values[0] < val) i++;
            insertNonFull(s->children[i], val);
            root = s;
        } else {
            insertNonFull(root, val);
        }
    }
    
    
    bool search(int val) {
        Node* curr = root;
        while (curr != nullptr) {
            int i = 0;
            while (i < curr->val_size && val > curr->values[i]) i++;
            if (i < curr->val_size && curr->values[i] == val) return true;
            if (curr->is_leaf) break;
            curr = curr->children[i];
        }
        return false;
    }

    void BFS() {
        if (!root) return;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            int size = q.size();
            while(size--) {
                Node* curr = q.front(); q.pop();
                cout << "[";
                for (int i = 0; i < curr->val_size; i++) 
                    cout << curr->values[i] << (i == curr->val_size - 1 ? "" : ",");
                cout << "] ";
                if (!curr->is_leaf) {
                    for (int i = 0; i <= curr->val_size; i++)
                        if (curr->children[i]) q.push(curr->children[i]);
                }
            }
            cout << " | ";
        }
        cout << endl;
    }
};

int main() {
    // t = 2 означает 2-3-4 дерево (макс 3 ключа, 4 ребенка)
    BTree tree(2); 
    
    int vals[] = {50, 30, 70, 20, 40, 60, 80};
    for(int v : vals) {
         tree.insert(v);
         cout << "After inserting " << v << ": ";
         tree.BFS();
    }
    
    return 0;
}