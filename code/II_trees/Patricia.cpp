#include <iostream>
#include <cstdint>
using namespace std;

// PATRICIA trie (Practical Algorithm To Retrieve Information Coded In Alphanumeric)
// D. R. Morrison, 1968. Также описано в Mehta, гл. 28.
//
// Каждая внутренняя вершина хранит "skip-counter" — номер бита, по которому
// различаются её поддеревья. Поиск: спускаемся, на каждом шаге читаем
// указанный бит ключа. У каждой внутренней вершины ровно два сына
// (бинарность); двигаемся вниз пока bit-индекс возрастает; как только
// встретился bit-индекс <= текущего (back-edge) — мы пришли к "листу",
// и ключ в нём надо сравнить с запросом полностью.
//
// Здесь демонстрируем реализацию для ключей типа uint32_t.
// Биты нумеруются с 0 (старший бит).

static const int W = 32; // длина ключа в битах

static bool bitAt(uint32_t key, int pos) {
    return (key >> (W - 1 - pos)) & 1u;
}

struct PNode {
    int bit;            // номер бита для сравнения (для листа условный)
    uint32_t key;       // хранимый ключ
    PNode *left, *right;
    PNode(int b, uint32_t k) : bit(b), key(k), left(nullptr), right(nullptr) {}
};

class Patricia {
private:
    PNode* head;        // фиктивный корень (служебный)

    // Поиск: спускаемся, пока bit ребёнка > bit текущей вершины (back-edge)
    PNode* searchNode(uint32_t key) const {
        PNode* p = head;
        PNode* x = head->left;
        while (p->bit < x->bit) {
            p = x;
            x = bitAt(key, x->bit) ? x->right : x->left;
        }
        return x;
    }

    // Найти первый различающий бит между двумя ключами
    int firstDifferBit(uint32_t a, uint32_t b) const {
        for (int i = 0; i < W; ++i)
            if (bitAt(a, i) != bitAt(b, i)) return i;
        return W;
    }

    void clear(PNode* node, PNode* parent) {
        // т. к. структура с back-pointers, удаление сложно.
        // Здесь — простая реализация (потенциальные утечки во избежание двойного освобождения опущены).
        // В учебных целях оставим пустым (head + узлы освобождаются при выходе).
        (void)node; (void)parent;
    }

public:
    Patricia() {
        // head — фиктивная "вершина", у которой bit = -1 (выше всех).
        // По соглашению её левое поддерево — собственно дерево ключей,
        // изначально замкнуто само на себя.
        head = new PNode(-1, 0);
        head->left = head;
        head->right = head;
    }

    // Содержит ли структура заданный ключ?
    bool contains(uint32_t key) const {
        PNode* x = searchNode(key);
        return x != head && x->key == key;
    }

    void insert(uint32_t key) {
        // 1. ищем кандидата
        PNode* x = searchNode(key);
        if (x != head && x->key == key) return; // уже есть

        // 2. ищем различающий бит
        uint32_t other = (x == head) ? 0 : x->key;
        int b = firstDifferBit(key, other);

        // 3. ищем место для вставки: спускаемся, пока bit ребёнка
        //    > bit текущей и < b
        PNode* p = head;
        PNode* t = head->left;
        while (p->bit < t->bit && t->bit < b) {
            p = t;
            t = bitAt(key, t->bit) ? t->right : t->left;
        }

        // 4. создаём новый узел с указателями на свои сыновья
        PNode* nn = new PNode(b, key);
        if (bitAt(key, b)) {
            nn->right = nn;
            nn->left = t;
        } else {
            nn->left = nn;
            nn->right = t;
        }

        // 5. подвешиваем nn вместо t
        if (p == head || bitAt(key, p->bit))
            (p == head ? p->left : p->right) = nn;
        else
            p->left = nn;
    }
};

int main() {
    Patricia pt;
    uint32_t keys[] = {0x12345678, 0xABCDEF00, 0xDEADBEEF, 0x00FF00FF, 0xCAFEBABE};
    for (auto k : keys) pt.insert(k);

    for (auto k : keys)
        cout << hex << k << ": " << pt.contains(k) << "\n";
    cout << "not present 0x11223344: " << pt.contains(0x11223344) << "\n";

    return 0;
}
