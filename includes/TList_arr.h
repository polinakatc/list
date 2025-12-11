#include <iostream>
#include <stdexcept>
#include <cstdio>    
#include <cstring> 
#include<vector>

template<class T>
class TListArray 
{
protected:
    int* next;
    T* data;
    int root;
    int size;
    int capacity;
    int free;

    void Resize(int newCapacity);
    int GetFreeIndex();
    void FreeIndex(int index);
    
public:
    TListArray();
    TListArray(int initialSize);
    TListArray(const std::vector<T>& elements);
    TListArray(const TListArray& other);
    TListArray(TListArray&& other) noexcept;
    ~TListArray();
    
    TListArray& operator=(const TListArray& other);
    TListArray& operator=(TListArray&& other) noexcept;
    
    bool operator==(const TListArray& other) const;
    bool operator!=(const TListArray& other) const;
    
    T& operator[](int index);
    const T& operator[](int index) const;
    
    TListArray operator+(const TListArray& other) const;
    
    void PushFront(const T& value);
    void PushBack(const T& value);
    T PopFront();
    T PopBack();
    void AddNode(int position, const T& value);
    void EraseNode(int position);
    
    bool IsEmpty() const;
    bool IsFull() const;
    int GetSize() const;
    int GetCapacity() const;
    
    int Count(const T& value) const;
    void FindAll(const T& value, int* positions, int maxPositions, int& found) const;
    void SaveToFile(const char* filename) const;
    void LoadFromFile(const char* filename);
    
    int begin() const;
    int end() const;
    
    template<class U>
    friend std::ostream& operator<<(std::ostream& os, const TListArray<U>& list);
    
    template<class U>
    friend std::istream& operator>>(std::istream& is, TListArray<U>& list);
};
template<class T>
TListArray<T>::TListArray() : next(nullptr), data(nullptr), root(-1), size(0), capacity(10), free(-1)
{
    next = new int[capacity];
    data = new T[capacity];
    
    for (int i = 0; i < capacity; i++)
    {
        next[i] = i + 1;
    }
    next[capacity - 1] = -1;
    free = 0;
}

template<class T>
TListArray<T>::TListArray(int initialSize) : next(nullptr), data(nullptr), root(-1), size(0), 
    capacity(initialSize > 0 ? initialSize : 10), free(-1)
{
    next = new int[capacity];
    data = new T[capacity];
    
    for (int i = 0; i < capacity; i++)
        next[i] = i + 1;
    next[capacity - 1] = -1;
    free = 0;
}

template<class T>
TListArray<T>::TListArray(const std::vector<T>& elements) : next(nullptr), data(nullptr), root(-1), 
    size(0), capacity(elements.size() + 10), free(-1)
{
    next = new int[capacity];
    data = new T[capacity];
    
    for (int i = 0; i < capacity; i++)
        next[i] = i + 1;
    next[capacity - 1] = -1;
    free = 0;
    
    for (const auto& elem : elements)
        PushBack(elem);
}

template<class T>
TListArray<T>::TListArray(const TListArray& other) : next(nullptr), data(nullptr), root(other.root), 
    size(other.size), capacity(other.capacity), free(other.free)
{
    next = new int[capacity];
    data = new T[capacity];
    
    for (int i = 0; i < capacity; i++)
    {
        next[i] = other.next[i];
        data[i] = other.data[i];
    }
}

template<class T>
TListArray<T>::TListArray(TListArray&& other) noexcept : next(other.next), data(other.data), 
    root(other.root), size(other.size), capacity(other.capacity), free(other.free)
{
    other.next = nullptr;
    other.data = nullptr;
    other.root = -1;
    other.size = 0;
    other.capacity = 0;
    other.free = -1;
}

template<class T>
TListArray<T>::~TListArray()
{
    delete[] next;
    delete[] data;
}

template<class T>
TListArray<T>& TListArray<T>::operator=(const TListArray& other)
{
    if (this == &other)
        return *this;
    
    delete[] next;
    delete[] data;
    
    root = other.root;
    size = other.size;
    capacity = other.capacity;
    free = other.free;
    
    next = new int[capacity];
    data = new T[capacity];
    
    for (int i = 0; i < capacity; i++)
    {
        next[i] = other.next[i];
        data[i] = other.data[i];
    }
    
    return *this;
}

template<class T>
TListArray<T>& TListArray<T>::operator=(TListArray&& other) noexcept
{
    if (this == &other)
        return *this;
    
    delete[] next;
    delete[] data;
    
    next = other.next;
    data = other.data;
    root = other.root;
    size = other.size;
    capacity = other.capacity;
    free = other.free;
    
    other.next = nullptr;
    other.data = nullptr;
    other.root = -1;
    other.size = 0;
    other.capacity = 0;
    other.free = -1;
    
    return *this;
}

template<class T>
bool TListArray<T>::operator==(const TListArray& other) const
{
    if (size != other.size)
        return false;
    
    int current1 = root;
    int current2 = other.root;
    
    while (current1 != -1 && current2 != -1)
    {
        if (data[current1] != other.data[current2])
            return false;
        current1 = next[current1];
        current2 = other.next[current2];
    }
    
    return true;
}

template<class T>
bool TListArray<T>::operator!=(const TListArray& other) const
{
    return !(*this == other);
}

template<class T>
T& TListArray<T>::operator[](int index)
{
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range");
    
    int current = root;
    for (int i = 0; i < index; i++)
        current = next[current];
    return data[current];
}

template<class T>
const T& TListArray<T>::operator[](int index) const
{
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range");
    
    int current = root;
    for (int i = 0; i < index; i++)
        current = next[current];
    return data[current];
}
template<class T>
TListArray<T> TListArray<T>::operator+(const TListArray& other) const
{
    TListArray<T> result(*this);
    
    int current = other.root;
    while (current != -1)
    {
        result.PushBack(other.data[current]);
        current = other.next[current];
    }
    
    return result;
}

template<class T>
void TListArray<T>::Resize(int newCapacity)
{
    int* newNext = new int[newCapacity];
    T* newData = new T[newCapacity];
    
    for (int i = 0; i < capacity; i++)
    {
        newNext[i] = next[i];
        newData[i] = data[i];
    }
    
    for (int i = capacity; i < newCapacity; i++)
        newNext[i] = i + 1;
    newNext[newCapacity - 1] = -1;
    
    if (free == -1)
        free = capacity;
    
    delete[] next;
    delete[] data;
    
    next = newNext;
    data = newData;
    capacity = newCapacity;
}

template<class T>
int TListArray<T>::GetFreeIndex()
{
    if (free == -1)
        Resize(capacity * 2);
    
    int index = free;
    free = next[free];
    return index;
}

template<class T>
void TListArray<T>::FreeIndex(int index)
{
    next[index] = free;
    free = index;
}

template<class T>
void TListArray<T>::PushFront(const T& value)
{
    int index = GetFreeIndex();
    data[index] = value;
    
    if (root == -1)
    {
        root = index;
        next[index] = -1;
    }
    else
    {
        next[index] = root;
        root = index;
    }
    size++;
}

template<class T>
void TListArray<T>::PushBack(const T& value)
{
    if (root == -1)
    {
        PushFront(value);
        return;
    }
    
    int index = GetFreeIndex();
    data[index] = value;
    next[index] = -1;
    
    int current = root;
    while (next[current] != -1)
        current = next[current];
    next[current] = index;
    
    size++;
}

template<class T>
T TListArray<T>::PopFront()
{
    if (root == -1)
        throw std::runtime_error("List is empty");
    int oldRoot = root;
    T value = data[oldRoot];
    
    root = next[oldRoot];
    FreeIndex(oldRoot);
    size--;
    
    return value;
}

template<class T>
T TListArray<T>::PopBack()
{
    if (root == -1)
        throw std::runtime_error("List is empty");
    
    if (next[root] == -1)
        return PopFront();
    
    int current = root;
    int prev = -1;
    
    while (next[current] != -1)
    {
        prev = current;
        current = next[current];
    }
    
    T value = data[current];
    next[prev] = -1;
    FreeIndex(current);
    size--;
    
    return value;
}

template<class T>
void TListArray<T>::AddNode(int position, const T& value)
{
    if (position < 0 || position >= size)
        throw std::out_of_range("Position out of range");
    
    if (position == 0)
    {
        PushFront(value);
        return;
    }
    
    int current = root;
    for (int i = 0; i < position - 1; i++)
        current = next[current];
    
    int index = GetFreeIndex();
    data[index] = value;
    next[index] = next[current];
    next[current] = index;
    
    size++;
}

template<class T>
void TListArray<T>::EraseNode(int position)
{
    if (position < 0 || position >= size)
        throw std::out_of_range("Position out of range");
    
    if (position == 0)
    {
        PopFront();
        return;
    }
    
    int current = root;
    int prev = -1;
    
    for (int i = 0; i < position; i++)
    {
        prev = current;
        current = next[current];
    }
    
    next[prev] = next[current];
    FreeIndex(current);
    size--;
}

template<class T>
bool TListArray<T>::IsEmpty() const
{
    return size == 0;
}

template<class T>
bool TListArray<T>::IsFull() const
{
    return size == capacity;
}

template<class T>
int TListArray<T>::GetSize() const
{
    return size;
}

template<class T>
int TListArray<T>::GetCapacity() const
{
    return capacity;
}

template<class T>
int TListArray<T>::Count(const T& value) const
{
    int count = 0;
    int current = root;
    
    while (current != -1)
    {
        if (data[current] == value)
            count++;
        current = next[current];
    }
    
    return count;
}

template<class T>
void TListArray<T>::FindAll(const T& value, int* positions, int maxPositions, int& found) const
{
    found = 0;
    int current = root;
    int index = 0;
    
    while (current != -1 && found < maxPositions)
    {
        if (data[current] == value)
        {
            positions[found] = index;
            found++;
        }
        current = next[current];
        index++;
    }
}

template<class T>
void TListArray<T>::SaveToFile(const char* filename) const
{
    FILE* file = fopen(filename, "wb");
    if (!file)
        throw "Cannot open file for writing";
    
    fwrite(&size, sizeof(int), 1, file);
    fwrite(&capacity, sizeof(int), 1, file);
    fwrite(&root, sizeof(int), 1, file);
    fwrite(&free, sizeof(int), 1, file);
    
    fwrite(next, sizeof(int), capacity, file);
    
    for (int i = 0; i < capacity; i++)
        fwrite(&data[i], sizeof(T), 1, file);
    
    fclose(file);
}

template<class T>
void TListArray<T>::LoadFromFile(const char* filename)
{
    FILE* file = fopen(filename, "rb");
    if (!file)
        throw "Cannot open file for reading";
    
    delete[] next;
    delete[] data;
    
    fread(&size, sizeof(int), 1, file);
    fread(&capacity, sizeof(int), 1, file);
    fread(&root, sizeof(int), 1, file);
    fread(&free, sizeof(int), 1, file);
    
    next = new int[capacity];
    data = new T[capacity];
    
    fread(next, sizeof(int), capacity, file);
    
    for (int i = 0; i < capacity; i++)
        fread(&data[i], sizeof(T), 1, file);
    
    fclose(file);
}

template<class T>
int TListArray<T>::begin() const
{
    return root;
}

template<class T>
int TListArray<T>::end() const
{
    return -1;
}

template<class U>
std::ostream& operator<<(std::ostream& os, const TListArray<U>& list)
{
    if (list.IsEmpty())
    {
        os << "Empty list";
        return os;
    }
    
    int current = list.root;
    int count = 0;
    
    while (current != -1 && count < list.size)
    {
        os << list.data[current];
        if (list.next[current] != -1 && count < list.size - 1)
            os << " -> ";
        current = list.next[current];
        count++;
    }
    
    return os;
}

template<class U>
std::istream& operator>>(std::istream& is, TListArray<U>& list)
{
    U value;
    while (is >> value)
        list.PushBack(value);
    return is;
}
