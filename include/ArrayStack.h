#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

/**
 * Dynamic Array-based Stack (LIFO).
 * Used for storing UndoAction snapshots for Administrative Undo.
 * Push and pop run in O(1) amortized time.
 */
template <typename T>
class ArrayStack {
private:
    T* data;
    int capacity;
    int topIdx;

    void resize() {
        int newCap = capacity * 2;
        T* newArr = new T[newCap];
        for (int i = 0; i <= topIdx; i++) {
            newArr[i] = data[i];
        }
        delete[] data;
        data = newArr;
        capacity = newCap;
    }

public:
    ArrayStack(int initialCap = 16) : capacity(initialCap), topIdx(-1) {
        data = new T[capacity];
    }

    ~ArrayStack() {
        delete[] data;
    }

    ArrayStack(const ArrayStack&) = delete;
    ArrayStack& operator=(const ArrayStack&) = delete;

    void push(const T& val) {
        if (topIdx + 1 == capacity) resize();
        data[++topIdx] = val;
    }

    bool pop(T& outVal) {
        if (topIdx < 0) return false;
        outVal = data[topIdx--];
        return true;
    }

    bool peek(T& outVal) const {
        if (topIdx < 0) return false;
        outVal = data[topIdx];
        return true;
    }

    bool isEmpty() const { return topIdx < 0; }
    int size() const { return topIdx + 1; }
    void clear() { topIdx = -1; }
};

#endif
