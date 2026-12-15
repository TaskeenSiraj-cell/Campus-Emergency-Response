#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

/**
 * Linked-list-based FIFO Queue.
 * Used for:
 *   1. Waiting Queue when no suitable Response Team is currently available.
 *   2. Breadth-First Search (BFS) traversal in the Campus Location Graph.
 * Enqueue and dequeue run in O(1) time.
 */
template <typename T>
class LinkedQueue {
public:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

private:
    Node* frontNode;
    Node* rearNode;
    int count;

public:
    LinkedQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    ~LinkedQueue() {
        clear();
    }

    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    bool contains(const T& val) const {
        Node* curr = frontNode;
        while (curr) {
            if (curr->data == val) return true;
            curr = curr->next;
        }
        return false;
    }

    void enqueue(const T& val) {
        Node* newNode = new Node(val);
        if (!rearNode) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    bool dequeue(T& outVal) {
        if (!frontNode) return false;
        Node* temp = frontNode;
        outVal = temp->data;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp;
        count--;
        return true;
    }

    bool peek(T& outVal) const {
        if (!frontNode) return false;
        outVal = frontNode->data;
        return true;
    }

    Node* getFront() const { return frontNode; }
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void clear() {
        while (frontNode) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }
};

#endif
