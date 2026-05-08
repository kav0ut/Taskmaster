#include "fibonacci.h"
#include <limits.h>

FibonacciHeap::FibonacciHeap() : minNode(nullptr), size(0) {}

FibonacciHeap::~FibonacciHeap() {

}

FibonacciHeap::Node* FibonacciHeap::insert(int key, const std::string& task) {
    Node* newNode = new Node{key, task, nullptr, nullptr, nullptr, nullptr, 0, false};
    if (minNode == nullptr) {
        newNode->left = newNode;
        newNode->right = newNode;
        minNode = newNode;
    } else {
        newNode->left = minNode;
        newNode->right = minNode->right;
        minNode->right->left = newNode;
        minNode->right = newNode;
        if (key < minNode->key) {
            minNode = newNode;
        }
    }
    size++;
    return newNode;
}

FibonacciHeap::Node* FibonacciHeap::extractMin() {
    Node* z = minNode;
    if (z != nullptr) {
        if (z->child != nullptr) {
            Node* child = z->child;
            do {
                Node* nextChild = child->right;
                child->parent = nullptr;
                child->left = minNode;
                child->right = minNode->right;
                minNode->right->left = child;
                minNode->right = child;
                child = nextChild;
            } while (child != z->child);
        }
        z->left->right = z->right;
        z->right->left = z->left;
        if (z == z->right) {
            minNode = nullptr;
        } else {
            minNode = z->right;
            consolidate();
        }
        size--;
    }
    return z;
}

void FibonacciHeap::decreaseKey(Node* node, int newKey) {
    if (newKey > node->key) {
        cerr << "New key is greater than current key!" << endl;
        return;
    }
    node->key = newKey;
    Node* parent = node->parent;
    if (parent != nullptr && node->key < parent->key) {
        cut(node, parent);
        cascadingCut(parent);
    }
    if (node->key < minNode->key) {
        minNode = node;
    }
}

void FibonacciHeap::increaseKey(Node* node, int newKey) {
    if (newKey < node->key) {
        cerr << "New key is smaller than current key!" << endl;
        return;
    }
    node->key = newKey;
    // If node is in the root list, check if it affects minNode
    if (node->parent == nullptr) {
        if (node == minNode && size > 1) {
            // Find new minNode by scanning root list
            Node* current = minNode->right;
            minNode = current;
            do {
                if (current->key < minNode->key) {
                    minNode = current;
                }
                current = current->right;
            } while (current != node);
        }
        return;
    }
    // If node is not in root list, move it to root list if it violates heap property
    Node* parent = node->parent;
    if (node->key > parent->key) {
        cut(node, parent);
        cascadingCut(parent);
    }
}

bool FibonacciHeap::isEmpty() const {
    return minNode == nullptr;
}

void FibonacciHeap::consolidate() {
    int maxDegree = static_cast<int>(log2(size)) + 1;
    Node** degreeArray = new Node*[maxDegree]();
    Node* current = minNode;
    do {
        Node* x = current;
        int deg = x->degree;
        while (degreeArray[deg] != nullptr) {
            Node* y = degreeArray[deg];
            if (x->key > y->key) {
                swap(x, y);
            }
            link(y, x);
            degreeArray[deg] = nullptr;
            deg++;
        }
        degreeArray[deg] = x;
        current = current->right;
    } while (current != minNode);
    minNode = nullptr;
    for (int i = 0; i < maxDegree; i++) {
        if (degreeArray[i] != nullptr) {
            if (minNode == nullptr || degreeArray[i]->key < minNode->key) {
                minNode = degreeArray[i];
            }
        }
    }
    delete[] degreeArray;
}

void FibonacciHeap::link(Node* y, Node* x) {
    y->left->right = y->right;
    y->right->left = y->left;
    y->parent = x;
    if (x->child == nullptr) {
        x->child = y;
        y->left = y;
        y->right = y;
    } else {
        y->left = x->child;
        y->right = x->child->right;
        x->child->right->left = y;
        x->child->right = y;
    }
    x->degree++;
    y->marked = false;
}

void FibonacciHeap::cut(Node* x, Node* y) {
    if (x->right == x) {
        y->child = nullptr;
    } else {
        x->left->right = x->right;
        x->right->left = x->left;
        if (y->child == x) {
            y->child = x->right;
        }
    }
    y->degree--;
    x->parent = nullptr;
    x->marked = false;
    x->left = minNode;
    x->right = minNode->right;
    minNode->right->left = x;
    minNode->right = x;
}

void FibonacciHeap::cascadingCut(Node* y) {
    Node* z = y->parent;
    if (z != nullptr) {
        if (!y->marked) {
            y->marked = true;
        } else {
            cut(y, z);
            cascadingCut(z);
        }
    }
}

void FibonacciHeap::deleteNode(Node* node) {
    decreaseKey(node, INT_MIN);
    Node* extracted = extractMin();
    delete extracted;
}

FibonacciHeap::Node* FibonacciHeap::getMin() const { return minNode; }
