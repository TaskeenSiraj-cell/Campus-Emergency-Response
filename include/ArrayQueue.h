#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

/**
 * Circular Array-based FIFO Queue.
 * Used for Normal-priority incidents (Severity 1 to 2) in arrival order.
 * Enqueue and dequeue run in O(1) amortized time.
 */
template <typename T>
class ArrayQueue {
private:
    T* data;
    int capacity;
    int frontIdx;
    int rearIdx;
    int count;

    void resize() {
        int newCap = capacity * 2;
        T* newArr = new T[newCap];
        for (int i = 0; i < count; i++) {
            newArr[i] = data[(frontIdx + i) % capacity];
        }
        delete[] data;
        data = newArr;
        capacity = newCap;
        frontIdx = 0;
        rearIdx = count;
    }

public:
    ArrayQueue(int initialCap = 16)
        : capacity(initialCap), frontIdx(0), rearIdx(0), count(0) {
        data = new T[capacity];
    }

    ~ArrayQueue() {
        delete[] data;
    }

    ArrayQueue(const ArrayQueue&) = delete;
    ArrayQueue& operator=(const ArrayQueue&) = delete;

    bool contains(const T& val) const {
        for (int i = 0; i < count; i++) {
            if (data[(frontIdx + i) % capacity] == val) return true;
        }
        return false;
    }

    void enqueue(const T& val) {
        if (count == capacity) resize();
        data[rearIdx] = val;
        rearIdx = (rearIdx + 1) % capacity;
        count++;
    }

    bool dequeue(T& outVal) {
        if (count == 0) return false;
        outVal = data[frontIdx];
        frontIdx = (frontIdx + 1) % capacity;
        count--;
        return true;
    }

    bool peek(T& outVal) const {
        if (count == 0) return false;
        outVal = data[frontIdx];
        return true;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void clear() {
        frontIdx = 0;
        rearIdx = 0;
        count = 0;
    }
};

#endif
