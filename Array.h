#pragma once

template <typename T>
class Array {
private:
    T* data;
    int size;
    int count;
    int growBy;

    void resizeInternal(int newSize) {
        if (newSize <= size) return;
        T* newData = new T[newSize];
        for (int i = 0; i < count; ++i)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        size = newSize;
    }

public:
    Array() : data(nullptr), size(0), count(0), growBy(1) {}

    ~Array() {
        delete[] data;
    }

    int GetSize() const {
        return size;
    }

    void SetSize(int newSize, int grow = 1) {
        if (newSize < 0 || grow <= 0) return;
        growBy = grow;
        if (newSize < count) {
            count = newSize;
        }
        resizeInternal(newSize);
    }

    int GetUpperBound() const {
        return count - 1;
    }

    bool IsEmpty() const {
        return count == 0;
    }

    void FreeExtra() {
        if (count < size) {
            T* newData = new T[count];
            for (int i = 0; i < count; ++i)
                newData[i] = data[i];
            delete[] data;
            data = newData;
            size = count;
        }
    }

    void RemoveAll() {
        delete[] data;
        data = nullptr;
        size = count = 0;
    }

    T GetAt(int index) const {
        if (index < 0 || index >= count) return T();
        return data[index];
    }

    void SetAt(int index, const T& value) {
        if (index < 0 || index >= size) return;
        if (index >= count) count = index + 1;
        data[index] = value;
    }

    T& operator[](int index) {
        if (index < 0 || index >= count) {
            static T dummy = T();
            return dummy;
        }
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= count) {
            static T dummy = T();
            return dummy;
        }
        return data[index];
    }

    void Add(const T& value) {
        if (count >= size)
            resizeInternal(size + growBy);
        data[count++] = value;
    }

    void Append(const Array<T>& other) {
        for (int i = 0; i < other.count; ++i)
            Add(other.data[i]);
    }

    Array<T>& operator=(const Array<T>& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            count = other.count;
            growBy = other.growBy;
            data = new T[size];
            for (int i = 0; i < count; ++i)
                data[i] = other.data[i];
        }
        return *this;
    }

    T* GetData() {
        return data;
    }

    const T* GetData() const {
        return data;
    }

    void InsertAt(int index, const T& value) {
        if (index < 0 || index > count) return;

        if (count >= size)
            resizeInternal(size + growBy);

        for (int i = count; i > index; --i)
            data[i] = data[i - 1];

        data[index] = value;
        ++count;
    }

    void RemoveAt(int index, int num = 1) {
        if (index < 0 || index >= count || num <= 0) return;
        if (index + num > count) num = count - index;

        for (int i = index; i < count - num; ++i)
            data[i] = data[i + num];

        count -= num;
    }
};