#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

/**
 * Custom Singly Linked List with head and tail pointers.
 * Serves as the primary owning storage for Incident and User records.
 * Appending takes O(1) time; traversal takes O(n) time.
 */
template <typename T>
class SinglyLinkedList {
public:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

private:
    Node* head;
    Node* tail;
    int count;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~SinglyLinkedList() {
        clear();
    }

    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    // Appends item at tail and returns a stable pointer to the stored record.
    T* append(const T& val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
        return &(newNode->data);
    }

    Node* getHead() const { return head; }
    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    // Recursive helper to count elements matching a predicate
    template <typename Pred>
    int countRecursive(Node* node, Pred pred) const {
        if (!node) return 0;
        return (pred(node->data) ? 1 : 0) + countRecursive(node->next, pred);
    }

    template <typename Pred>
    int countIf(Pred pred) const {
        return countRecursive(head, pred);
    }

    void clear() {
        Node* curr = head;
        while (curr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = tail = nullptr;
        count = 0;
    }
};

#endif
