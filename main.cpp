#include "fibonacci.h"
#include <unordered_map>
#include <limits.h>

class TodoList {
private:
    FibonacciHeap heap;
    unordered_map<string, FibonacciHeap::Node*> taskMap;

public:
    void addTask(const string& task, int priority) {
        if (taskMap.find(task) != taskMap.end()) {
            cout << "Task already exists!\n";
            return;
        }
        auto node = heap.insert(priority, task);
        taskMap[task] = node;
        cout << "Added: \"" << task << "\" (Priority: " << priority << ")\n";
    }

    void completeTask() {
        if (heap.isEmpty()) {
            cout << "No tasks left!\n";
            return;
        }
        auto taskNode = heap.extractMin();
        cout << "Completed: \"" << taskNode->task << "\"\n";
        taskMap.erase(taskNode->task);
        delete taskNode;
    }

    void deleteTask(const std::string& task) {
        if (taskMap.find(task) == taskMap.end()) {
            cout << "Task not found!\n";
            return;
        }
        heap.deleteNode(taskMap[task]);
        taskMap.erase(task);
        cout << "Deleted: \"" << task << "\"\n";
    }

    void reprioritizeTask(const string& task, int newPriority) {
        if (taskMap.find(task) == taskMap.end()) {
            cout << "Task not found!\n";
            return;
        }
        FibonacciHeap::Node* node = taskMap[task];
        if (newPriority < node->key) {
            heap.decreaseKey(node, newPriority);
        } else if (newPriority > node->key) {
            heap.increaseKey(node, newPriority);
        }
        cout << "Reprioritized: \"" << task << "\" (New Priority: " << newPriority << ")\n";
    }

    void printNextTask() {
        if (heap.isEmpty()) {
            cout << "No tasks in the list!\n";
        } else {
            auto nextTask = heap.getMin();
            cout << "Next task: \"" << nextTask->task << "\" (Priority: " << nextTask->key << ")\n";
        }
    }
};

void showMenu() {
    cout << "\n******* To-Do List *******\n";
    cout << "1. Add Task\n";
    cout << "2. Complete Highest-Priority Task\n";
    cout << "3. Delete Task\n";
    cout << "4. Reprioritize Task\n";
    cout << "5. Show Next Task\n";
    cout << "6. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    TodoList todo;
    int choice;
    string task;
    int priority;

    while (true) {
        showMenu();
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Enter task name: ";
                cin.ignore();
                getline(std::cin, task);
                cout << "Enter priority (lower = higher priority, can be negative): ";
                cin >> priority;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(INT_MAX, '\n');
                    cout << "Invalid priority! Please enter a number.\n";
                    continue;
                }
                todo.addTask(task, priority);
                break;
            case 2:
                todo.completeTask();
                break;
            case 3:
                cout << "Enter task name to delete: ";
                cin.ignore();
                getline(cin, task);
                todo.deleteTask(task);
                break;
            case 4:
                cout << "Enter task name to reprioritize: ";
                cin.ignore();
                getline(std::cin, task);
                cout << "Enter new priority (can be negative): ";
                cin >> priority;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(INT_MAX, '\n');
                    cout << "Invalid priority! Please enter a number.\n";
                    continue;
                }
                todo.reprioritizeTask(task, priority);
                break;
            case 5:
                todo.printNextTask();
                break;
            case 6:
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
