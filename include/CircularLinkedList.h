#ifndef CIRCULAR_LINKED_LIST_H
#define CIRCULAR_LINKED_LIST_H

#include "ResponseTeam.h"

/**
 * Custom Circular Linked List managing ResponseTeam units.
 * Maintains a round-robin cursor to ensure fair workload rotation across teams.
 */
class CircularTeamList {
public:
    struct Node {
        ResponseTeam data;
        Node* next;
        Node(const ResponseTeam& t) : data(t), next(nullptr) {}
    };

private:
    Node* tail;
    Node* cursor; // Round-robin pointer to start next search from
    int count;

public:
    CircularTeamList() : tail(nullptr), cursor(nullptr), count(0) {}

    ~CircularTeamList() {
        clear();
    }

    CircularTeamList(const CircularTeamList&) = delete;
    CircularTeamList& operator=(const CircularTeamList&) = delete;

    void insert(const ResponseTeam& team) {
        Node* newNode = new Node(team);
        if (!tail) {
            tail = newNode;
            tail->next = tail;
            cursor = tail;
        } else {
            newNode->next = tail->next;
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    ResponseTeam* findById(const string& teamId) const {
        if (!tail) return nullptr;
        Node* curr = tail->next;
        for (int i = 0; i < count; i++) {
            if (curr->data.teamId == teamId) {
                return &(curr->data);
            }
            curr = curr->next;
        }
        return nullptr;
    }

    ResponseTeam* findByUserId(const string& userId) const {
        if (!tail) return nullptr;
        Node* curr = tail->next;
        for (int i = 0; i < count; i++) {
            if (curr->data.linkedUserId == userId) {
                return &(curr->data);
            }
            curr = curr->next;
        }
        return nullptr;
    }

    /**
     * Round-robin search starting from cursor->next for an available team
     * whose specialization matches the incident category.
     * Advances cursor to the selected team so subsequent dispatches rotate fairly.
     */
    ResponseTeam* findNextAvailableBySpecialization(const string& category) {
        if (!tail || count == 0) return nullptr;
        if (!cursor) cursor = tail;

        Node* start = cursor->next;
        Node* curr = start;
        for (int i = 0; i < count; i++) {
            if (curr->data.isAvailable && curr->data.specialization == category) {
                cursor = curr; // Next search starts after curr
                return &(curr->data);
            }
            curr = curr->next;
        }
        return nullptr;
    }

    bool removeById(const string& teamId) {
        if (!tail) return false;

        Node* prev = tail;
        Node* curr = tail->next;
        for (int i = 0; i < count; i++) {
            if (curr->data.teamId == teamId) {
                if (count == 1) {
                    delete curr;
                    tail = nullptr;
                    cursor = nullptr;
                } else {
                    prev->next = curr->next;
                    if (curr == tail) tail = prev;
                    if (curr == cursor) cursor = prev;
                    delete curr;
                }
                count--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    Node* getHead() const { return tail ? tail->next : nullptr; }
    Node* getCursor() const { return cursor; }
    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    void clear() {
        if (!tail) return;
        Node* head = tail->next;
        tail->next = nullptr; // Break circle for safe deletion
        Node* curr = head;
        while (curr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        tail = nullptr;
        cursor = nullptr;
        count = 0;
    }
};

#endif
