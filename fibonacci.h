#include <iostream>
#include <cmath>
#include <unordered_map>

using namespace std;

class FibonacciHeap {
public:
    struct Node {
        int key;
        string task;
        Node* parent;
        Node* child;
        Node* left;
        Node* right;
        int degree;
        bool marked;
    };

    Node* minNode;
    int size;

    void consolidate();
    void link(Node* y, Node* x);
    void cut(Node* x, Node* y);
    void cascadingCut(Node* y);

    FibonacciHeap();
    ~FibonacciHeap();
    Node* insert(int key, const std::string& task);
    Node* extractMin();
    void decreaseKey(Node* node, int newKey);
    void increaseKey(Node* node, int newKey);
    void deleteNode(Node* node);
    bool isEmpty() const;
    Node* getMin() const;
};
