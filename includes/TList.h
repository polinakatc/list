#include <iostream>
#include <stdexcept>
#include<vector>
#include <cstdio>    
#include <cstring> 

template<class T>
class TList {
private:
    struct Node 
    {
        T data;
        Node* prev;
        Node* next;
        
        Node(const T& value): data(value), prev(nullptr), next(nullptr){}
    };
    
    Node* head;
    size_t size;

public:
    TList();
    TList(const std::vector<T>& elements);
    TList(const TList& other);
    TList(TList&& other) noexcept;
    ~TList();

    TList& operator=(const TList& other);
    TList& operator=(TList&& other) noexcept;
    bool operator==(const TList& other) const;
    bool operator!=(const TList& other) const;
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    TList operator+(const TList& other) const;// объединение списков

    void PushFront(const T& value);
    void PushBack(const T& value);
    T PopFront();
    T PopBack();
    void AddNode(size_t position, const T& value);
    void EraseNode(size_t position);

    bool IsEmpty() const;
    bool IsFull() const;

    size_t GetSize() const;

    //extra
    size_t Count(const T& value) const;
    size_t FindAll(const T& value, size_t* positions, size_t maxPositions) const;
    void SaveToFile(const char* filename) const;
    void LoadFromFile(const char* filename);
    
    Node* begin();
    Node* end();
    const Node* begin() const;
    const Node* end() const;

    template<class U>
    friend std::ostream& operator<<(std::ostream& os, const TList<U>& list);
    template<class U>
    friend std::istream& operator>>(std::istream& is, TList<U>& list);

};
template<class T>
TList<T>::TList() : head(nullptr), size(0) {}

template<class T>
TList<T>::TList(const std::vector<T>& elements) : head(nullptr), size(0) 
{
    for (size_t i = 0; i < elements.size(); i++) 
        PushBack(elements[i]);
}
template<class T>
TList<T>::TList(const TList& other) : head(nullptr), size(0) 
{
    if (other.head) 
    {
        Node* current = other.head;
        for (size_t i = 0; i < other.size; i++) 
        {
            PushBack(current->data);
            current = current->next;
        }
    }
}
template<class T>
TList<T>::TList(TList&& other) noexcept 
    : head(other.head), size(other.size) 
{
    other.head = nullptr;
    other.size = 0;
}
template<class T>
TList<T>::~TList() 
{
    while (head) 
        PopFront();
}
template<class T>
TList<T>& TList<T>::operator=(const TList& other)
 {
    if (this == &other)
        return *this;
    
    while (head)
        PopFront();
    
    if (other.head) 
    {
        Node* current = other.head;
        for (size_t i = 0; i < other.size; i++) 
        {
            PushBack(current->data);
            current = current->next;
        }
    }
    return *this;
}

template<class T>
TList<T>& TList<T>::operator=(TList&& other) noexcept 
{
    if (this == &other) 
        return *this;
    while (head)
        PopFront();

    head = other.head;
    size = other.size;
    other.head = nullptr;
    other.size = 0;
    
    return *this;
}

template<class T>
bool TList<T>::operator==(const TList& other) const 
{
    if (size != other.size)
        return false;
    
    if (!head && !other.head)
        return true;
    
    Node* current1 = head;
    Node* current2 = other.head;
    
    for (size_t i = 0; i < size; i++) 
    {
        if (current1->data != current2->data) 
            return false;

        current1 = current1->next;
        current2 = current2->next;
    }
    return true;
}

template<class T>
bool TList<T>::operator!=(const TList& other) const { return !(*this == other); }

template<class T>
T& TList<T>::operator[](size_t index) 
{
    if (index >= size)
        throw std::out_of_range("Index out of range");
    
    Node* current = head;
    for (size_t i = 0; i < index; i++) 
        current = current->next;

    return current->data;
}

template<class T>
const T& TList<T>::operator[](size_t index) const 
{
    if (index >= size)
        throw std::out_of_range("Index out of range");
    
    Node* current = head;
    for (size_t i = 0; i < index; i++) 
        current = current->next;

    return current->data;
}

template<class T>
TList<T> TList<T>::operator+(const TList& other) const 
{
    TList<T> result;
    
    Node* current = head;
    for (size_t i = 0; i < size; i++) 
    {
        result.PushBack(current->data);
        current = current->next;
    }
    
    current = other.head;
    for (size_t i = 0; i < other.size; i++) 
    {
        result.PushBack(current->data);
        current = current->next;
    }
    
    return result;
}

template<class U>
std::ostream& operator<<(std::ostream& os, const TList<U>& list) 
{
    if (list.IsEmpty()) 
    {
        os << "Empty list";
        return os;
    }
    
    typename TList<U>::Node* current = list.head;
    for (size_t i = 0; i < list.size; i++) 
    {
        os << current->data;
        if (i < list.size - 1)
            os << " <-> ";
        current = current->next;
    }
    return os;
}

template<class U>
std::istream& operator>>(std::istream& is, TList<U>& list) 
{
    U value;
    while (is >> value)
        list.PushBack(value);
    return is;
}
template<class T>
void TList<T>::PushFront(const T& value)
{
    Node* newNode = new Node(value);
    if (IsEmpty())
    {
        head = newNode;
        head->next = head;
        head->prev = head;
    }
    else
    {
        Node* tail = head->prev;

        newNode->next = head;
        newNode->prev = tail;
        head->prev = newNode;
        tail->next = newNode;

        head = newNode;
    }
    size++;
}
template<class T>
void TList<T>::PushBack(const T& value)
 {
    Node* newNode = new Node(value);
    
    if (IsEmpty()) 
    {
        head = newNode;
        head->next = head;
        head->prev = head;
    } 
    else 
    {
        Node* tail = head->prev;
        
        newNode->next = head;
        newNode->prev = tail;
        tail->next = newNode;
        head->prev = newNode;
    }
    size++;
}
template<class T>
T TList<T>::PopFront() 
{
    if (IsEmpty()) 
        throw std::runtime_error("List is empty");
    
    T value = head->data;
    
    if (size == 1) 
    {
        delete head;
        head = nullptr;
    } 
    else 
    {
        Node* newHead = head->next;
        Node* tail = head->prev;
        
        delete head;
        
        newHead->prev = tail;
        tail->next = newHead;
        
        head = newHead;
    }
    
    size--;
    return value;
}
template<class T>
T TList<T>::PopBack() 
{
    if (IsEmpty()) 
        throw std::runtime_error("List is empty");
    if (size == 1) 
        return PopFront();
    
    Node* tail = head->prev;
    T value = tail->data;
    
    Node* newTail = tail->prev;
    
    newTail->next = head;
    head->prev = newTail;
    
    delete tail;
    size--;
    return value;
}
template<class T>
void TList<T>::AddNode(size_t position, const T& value) 
{
    if (position >= size)
        throw std::out_of_range("Position out of range");
    
    if (position == size - 1) 
    {
        PushBack(value);
        return;
    }
    
    Node* current = head;
    for (size_t i = 0; i < position; i++) 
        current = current->next;
    
    Node* newNode = new Node(value);
    newNode->next = current->next;
    newNode->prev = current;
    current->next->prev = newNode;
    current->next = newNode;
    
    size++;
}
template<class T>
void TList<T>::EraseNode(size_t position) 
{
    if (position >= size) 
        throw std::out_of_range("Position out of range");
        
    if (position == 0) 
    {
        PopFront();
        return;
    }
    
    if (position == size - 1) 
    {
        PopBack();
        return;
    }
    
    Node* current = head;
    for (size_t i = 0; i < position; i++) 
        current = current->next;
        
    current->prev->next = current->next;
    current->next->prev = current->prev;
    
    delete current;
    size--;
}

template<class T>
bool TList<T>::IsEmpty() const 
{
    return size == 0;
}

template<class T>
bool TList<T>::IsFull() const 
{
    return false;
}

template<class T>
size_t TList<T>::GetSize() const 
{
    return size;
}
template<class T>
typename TList<T>::Node* TList<T>::begin()
{
    return head;
}

template<class T>
typename TList<T>::Node* TList<T>::end()
{
    return nullptr;
}

template<class T>
const typename TList<T>::Node* TList<T>::begin() const
{
    return head;
}

template<class T>
const typename TList<T>::Node* TList<T>::end() const
{
    return nullptr;
}
template<class T>
size_t TList<T>::Count(const T& value) const
{
    size_t count = 0;
    
    if (!head) return 0;
    
    Node* current = head;
    for (size_t i = 0; i < size; i++)
    {
        if (current->data == value)
        {
            count++;
        }
        current = current->next;
    }
    
    return count;
}
template<class T>
size_t TList<T>::FindAll(const T& value, size_t* positions, size_t maxPositions) const
{
    size_t count = 0;
    
    if (!head || maxPositions == 0) return 0;
    
    Node* current = head;
    for (size_t i = 0; i < size; i++)
    {
        if (current->data == value)
        {
            if (count < maxPositions)
            {
                positions[count] = i;
            }
            count++;
        }
        current = current->next;
    }
    
    return count;
}
template<class T>
void TList<T>::SaveToFile(const char* filename) const
{
    FILE* file = fopen(filename, "wb");
    if (!file)
    {
        throw "Cannot open file for writing";
    }
    
    fwrite(&size, sizeof(size_t), 1, file);
    
    if (head)
    {
        Node* current = head;
        for (size_t i = 0; i < size; i++)
        {
            fwrite(&current->data, sizeof(T), 1, file);
            current = current->next;
        }
    }
    
    fclose(file);
}

template<class T>
void TList<T>::LoadFromFile(const char* filename)
{
    FILE* file = fopen(filename, "rb");
    if (!file)
    {
        throw "Cannot open file for reading";
    }
    
    while (head)
        PopFront();

    size_t fileSize = 0;
    fread(&fileSize, sizeof(size_t), 1, file);
    

    for (size_t i = 0; i < fileSize; i++)
    {
        T value;
        fread(&value, sizeof(T), 1, file);
        PushBack(value);
    }
    
    fclose(file);
}