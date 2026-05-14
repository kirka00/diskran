#include <iostream>
#include <queue> 

using namespace std;

class Node {
public:
    int val;
    Node* left;
    Node* right;
    int height;
    
    Node(int val) {
        this->val = val;
        this->left = nullptr;
        this->right = nullptr;
        this->height = 1;
    }
};

class AVL {
private:
    int height(Node* node) {
        return node ? node->height : 0;
    }
    
    void fix_height(Node* node) {
        if (!node) return;
        int hl = height(node->left);
        int hr = height(node->right);
        node->height = max(hl, hr) + 1;
    }
    
    int bfactor(Node* node) {
        return height(node->right) - height(node->left);
    }
    
    Node* rotate_right(Node* p) {
        Node* q = p->left;
        p->left = q->right;
        q->right = p;
        
        fix_height(p);
        fix_height(q);
        return q;
    }
    
    Node* rotate_left(Node* q) {
        Node* p = q->right;
        q->right = p->left;
        p->left = q;
        
        fix_height(q);
        fix_height(p);
        return p;
    }
    
    Node* balance(Node* p) {
        fix_height(p);
        
        if (bfactor(p) == 2) {
            if (bfactor(p->right) < 0) {
                p->right = rotate_right(p->right);
            }
            return rotate_left(p);
        }
        
        if (bfactor(p) == -2) {
            if (bfactor(p->left) > 0) {
                p->left = rotate_left(p->left);
            }
            return rotate_right(p);
        }
        
        return p;
    }
    
    Node* insert_recursive(Node* p, int val) {
        if (!p) return new Node(val);
        
        if (val < p->val) {
            p->left = insert_recursive(p->left, val);
        } else {
            p->right = insert_recursive(p->right, val);
        }
        
        return balance(p);
    }
    
    Node* find_min(Node* p) {
        return p->left ? find_min(p->left) : p;
    }
    
    Node* remove_min(Node* p) {
        if (!p->left) return p->right;
        
        p->left = remove_min(p->left);
        return balance(p);
    }
    
    Node* remove_recursive(Node* p, int val) {
        if (!p) return nullptr;
        
        if (val < p->val) {
            p->left = remove_recursive(p->left, val);
        } else if (val > p->val) {
            p->right = remove_recursive(p->right, val);
        } else {
            Node* q = p->left;
            Node* r = p->right;
            
            delete p;
            
            if (!r) return q;
            
            Node* min_node = find_min(r);
            min_node->right = remove_min(r);
            min_node->left = q;
            
            return balance(min_node);
        }
        
        return balance(p);
    }
    
    void _printTree(Node* ptr, int level = 0) {
        if (!ptr) return;
        
        _printTree(ptr->right, level + 1);
        for (int i = 0; i < level * 4; i++) cout << " ";
        cout << ptr->val << endl;
        _printTree(ptr->left, level + 1);
    }
    
    void DFS_inorder(Node* node) const {
        if (!node) return;
        DFS_inorder(node->left);
        cout << node->val << " ";
        DFS_inorder(node->right);
    }
    
    void DFS_preorder(Node* node) const {
        if (!node) return;
        cout << node->val << " ";
        DFS_preorder(node->left);
        DFS_preorder(node->right);  
    }
    
    void DFS_postorder(Node* node) const {
        if (!node) return;
        DFS_postorder(node->left);  
        DFS_postorder(node->right);
        cout << node->val << " ";
    }
    
    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
    
public:
    Node* root;
    
    AVL() {
        this->root = nullptr;
    }
    
    ~AVL() {
        clear(root);
    }
    
    void insert(int val) {
        root = insert_recursive(root, val);
    }
    
    void remove(int val) {
        root = remove_recursive(root, val);
    }
    
    Node* search(int val) {
        Node* current = root;
        
        while (current) {
            if (val == current->val) {
                return current;
            } else if (val < current->val) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        
        return nullptr;
    }
    
    void printTree() {
        if (!root) {
            cout << "Empty tree" << endl;
            return;
        }
        _printTree(root);
        cout << "------------------------" << endl;
    }
    
    void BFS() {
        if (!root) {
            return;
        }
        
        queue<Node*> q;
        q.push(root);
        
        while (!q.empty()) {
            Node* current = q.front();
            q.pop();
            
            cout << current->val << " ";
            
            if (current->left) q.push(current->left);
            if (current->right) q.push(current->right);
        }
        cout << endl;
    }
    
    void inorder() {
        DFS_inorder(root);
        cout << endl;
    }
    
    void preorder() {
        DFS_preorder(root);
        cout << endl;
    }
    
    void postorder() {
        DFS_postorder(root);
        cout << endl;
    }
    
    bool is_balanced(Node* node) {
        if (!node) return true;
        
        int balance = bfactor(node);
        if (balance < -1 || balance > 1) {
            return false;
        }
        
        return is_balanced(node->left) && is_balanced(node->right);
    }
    
    void check_avl() {
        if (is_balanced(root)) {
            cout << "AVL property: OK" << endl;
        } else {
            cout << "AVL property: not OK" << endl;
        }
    }
    
    Node* find_min() {
        if (!root) return nullptr;
        return find_min(root);
    }
    
    Node* find_max() {
        if (!root) return nullptr;
        Node* current = root;
        while (current->right) current = current->right;
        return current;
    }
};

int main() {
    AVL tree;
    
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    
    cout << "Tree structure:" << endl;
    tree.printTree();
    
    tree.check_avl();
    
    cout << "BFS traversal: ";
    tree.BFS();
    
    cout << "Inorder traversal: ";
    tree.inorder();
    
    tree.remove(30);
    cout << "After removing 30:" << endl;
    tree.printTree();
    tree.check_avl();
    
    tree.remove(50);
    cout << "After removing 50:" << endl;
    tree.printTree();
    tree.check_avl();
    
    return 0;
}