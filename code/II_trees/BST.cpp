#include <iostream>
#include <queue> 

using namespace std;


class Node {
public:
    int val;
    Node* left;
    Node* right;
    
    Node(int val) {
        this->val = val;
        this->left = nullptr;
        this->right = nullptr;
    }

    ~Node() {}
};

class BST {
public:
    Node* root;

    BST() {
        this->root = nullptr;
    }

    void insert(int val) {
        Node* new_node = new Node(val);
        if (this->root == nullptr) {
            this->root = new_node;
            return;
        }

        Node* tmp = this->root;
        Node* parent = this->root;
        while (tmp != nullptr) {
            parent = tmp;
            if (val > tmp->val)
                tmp = tmp->right;
            else
                tmp = tmp->left;
        }

        if (parent->val < val)
            parent->right = new_node;
        else
            parent->left = new_node;
    }

    void remove(int val){
        if (this->root == nullptr){
            return;
        }

        Node* tmp = this->root;
        Node* parent = nullptr;
        
        while (tmp != nullptr && tmp->val != val) {
            parent = tmp;
            if (val > tmp->val)
                tmp = tmp->right;
            else if (val < tmp->val)
                tmp = tmp->left;
        }

        if (tmp == nullptr) {
            return;
        }

        if (tmp->left == nullptr && tmp->right == nullptr){ // 1st case
            cout << "1" << endl;
            if (parent == nullptr) {
                this->root = nullptr;
            }
            else if (parent->val < val)
                parent->right = nullptr;
            else
                parent->left = nullptr;
            
            delete tmp;
        }
        else if (tmp->left != nullptr && tmp->right == nullptr){ // 2nd case
            cout << "2" << endl;
            if (parent == nullptr) {
                this->root = tmp->left;
            }
            else if (tmp->val > parent->val){
                parent->right = tmp->left;
            }
            else {
                parent->left = tmp->left;
            }
            delete tmp;
        }
        else if (tmp->left == nullptr && tmp->right != nullptr){ // 2nd case
            cout << "22" << endl;
            if (parent == nullptr) {
                this->root = tmp->right;
            }
            else if (tmp->val > parent->val){
                parent->right = tmp->right;
            }
            else {
                parent->left = tmp->right;
            }
            delete tmp;
        }
        else { // 3rd case
            cout << "3" << endl;
            Node* predecessor_parent = tmp;
            Node* predecessor = tmp->left;
            
            while (predecessor->right != nullptr) {
                predecessor_parent = predecessor;
                predecessor = predecessor->right;
            }

            if (predecessor_parent != tmp) {
                predecessor_parent->right = predecessor->left;
            } else {
                predecessor_parent->left = predecessor->left;
            }
            
            tmp->val = predecessor->val; // лучше через перепривязку указателей
            
            delete predecessor;
        }
    }

    void printTree() {
        _printTree(this->root);
        cout << "\n------------------------\n" << endl;
    }

    void _printTree(Node* ptr, int level = 0) {
        if (ptr == nullptr) {
            return;
        }

        this->_printTree(ptr->right, level + 1);
        for (int i = 0; i < 5 * level; i++) cout << " ";
        cout << "-> " << ptr->val << endl;
        this->_printTree(ptr->left, level + 1);
    }
        

    Node* search(int val) {
        Node* current = this->root;
        
        while (current != nullptr) {
            if (val == current->val) {
                return current;
            } else if (val > current->val) {
                current = current->right;
            } else {
                current = current->left;
            }
        }
        
        return nullptr;
    }

    void BFS() {
        if (this->root == nullptr) {
            return;
        }
        queue<Node*> q;  
        q.push(this->root);

        while (!q.empty()) {
            Node* current = q.front();  
            q.pop();  
            
            cout << current->val << " ";
            
            if (current->left != nullptr) {
                q.push(current->left);
            }
            
            if (current->right != nullptr) {
                q.push(current->right);
            }
        }
        cout << endl;
    }



    void DFS_inorder() const {
        DFS_inorder(this->root);
    }

    void DFS_preorder() const {
        DFS_preorder(this->root);
    }

    void DFS_postorder() const {
        DFS_postorder(this->root);
    }

    void DFS_inorder(Node* elem) const {
        if (elem == nullptr)
            return;

        DFS_inorder(elem->left);
        cout << elem->val << endl;
        DFS_inorder(elem->right);
    }

    void DFS_preorder(Node* elem) const {
        if (elem == nullptr)
            return;

        cout << elem->val << endl;
        DFS_preorder(elem->left);
        DFS_preorder(elem->right);  
    }

    void DFS_postorder(Node* elem) const {
        if (elem == nullptr)
            return;

        DFS_postorder(elem->left);  
        DFS_postorder(elem->right);
        cout << elem->val << endl;
    }

    Node* Max(Node* elem){

        while (elem->right != nullptr){
            elem = elem->right;
        }
        return elem;
    }

    Node* Min(Node* elem){

        while (elem->left != nullptr){
            elem = elem->left;
        }
        return elem;
    }


    ~BST() {}
};

int main() {
    
    BST* tree = new BST();

    tree->insert(10);
    tree->insert(5);
    tree->insert(15);
    tree->insert(12);
    tree->insert(11);
    tree->insert(13);
    tree->insert(16);
    tree->insert(20);
    tree->printTree();
    tree->remove(10);
    tree->printTree();

    delete tree;

    return 0;
}