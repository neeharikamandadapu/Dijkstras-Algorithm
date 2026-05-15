/*
Author: Neeharika Mandadapu, ASU ID 1226120027
Date: March 15th 2024
Description: Two classes MinHeap and MaxHeap which implement heap data structure. 
HeapifyUp and HeapifyDown are defined twice for following properties of Minimum and Maxiumum heap while after inserting and removing elements in heap
and are called in their classes to help implement the needed heap
*/

#include <iostream>
#include <stdexcept>


struct MyHeap
{
    int vertices;
    float distances;

    MyHeap(): vertices(0), distances(0.0f){}
    MyHeap(int x, float s): vertices(x), distances(s){}

    bool operator<(const MyHeap& yessir) const{
        return this->distances < yessir.distances;
    }
};



template<typename T>
class MinHeap {
private:
    T* heapArray; //array that stores heap elements
    int capacity; //max capacity of heap
    int size;  //number of current element in heap
    int n; //number for MinHeap Constructor
    void heapifyUp(int index); //Restore heap property bottom-up
    void heapifyDown(int index); // Restore heap property top-down

public:
    MinHeap(); //constrcutor
    MinHeap(int size); //constrcutor
    ~MinHeap(); //destructor

    void enqueue(T item); //methods from UML
    T dequeue();
    T peek() ;
    int getSize() ;
    int getCapacity() ;
    bool isEmpty() ;
    

};

//constrcutor
template<typename T>
MinHeap<T>::MinHeap() : capacity(n), size(0) {
    heapArray = new T[capacity];
}

 //constrcutor
template<typename T>
MinHeap<T>::MinHeap(int size) : capacity(size), size(0) {
    heapArray = new T[capacity];
}


//destructor
template<typename T>
MinHeap<T>::~MinHeap() {
    delete[] heapArray;
} 

template<typename T>
void MinHeap<T>::enqueue(T item) {
    
    if (size >= capacity) { //check if has reached max capacity
        throw std::overflow_error("Heap capacity exceeded"); //exception
    }
    heapArray[size++] = item; //add item if space
    heapifyUp(size - 1); //restore heap property
}

template<typename T>
T MinHeap<T>::dequeue() {
    if (isEmpty()) { //check if nothing in heap
        throw std::underflow_error("Heap is empty"); //exception
    }

    T dequeuedElement = heapArray[0]; // Store the dequeued element
    heapArray[0] = heapArray[--size]; // Replace the root element with the last element
    heapifyDown(0); // Restore the heap property

    return dequeuedElement;

}

template<typename T>
T MinHeap<T>::peek() {
    if (isEmpty()) { //for expection 
        throw std::underflow_error("Heap is empty");
    }
    return heapArray[0];//return root element
}

template<typename T>
int MinHeap<T>::getSize() {
    return size;
}

template<typename T>
int MinHeap<T>::getCapacity() {
    return capacity;
}

template<typename T>
bool MinHeap<T>::isEmpty() {
    return size == 0;
}


template<typename T>
void MinHeap<T>::heapifyUp(int index) {
    int parentIndex = (index - 1) / 2; //find index of parent node
    while (index > 0 && heapArray[index] < heapArray[parentIndex]) { //move up when current elelemnt is smaller that it's parent (cuz minheap the parent must always be smallest)
        std::swap(heapArray[index], heapArray[parentIndex]); //swap current element with parent
        index = parentIndex; //index update
        parentIndex = (index - 1) / 2; //new parent of element with updated index
    }
}

template<typename T>
void MinHeap<T>::heapifyDown(int index) {
    int leftChild = 2 * index + 1; //calcuate left and right child index's
    int rightChild = 2 * index + 2;
    int smallest = index;
    
    if (leftChild < size && heapArray[leftChild] < heapArray[smallest]) { //check if left child is smallest out of parent and children nodes
        smallest = leftChild; 
    }
    if (rightChild < size && heapArray[rightChild] < heapArray[smallest]) { //check if right child is smallest out of parent and children nodes
        smallest = rightChild;
    }
    
    if (smallest != index) { //if current node is not the smalest swap and contiue heapify down
        std::swap(heapArray[index], heapArray[smallest]);
        heapifyDown(smallest);
    }
}

//template<typename T>
// void MinHeap<T>::decreaseKey(int index, T new_value) {
//     if (index < 0 || index >= size) {
//         throw std::out_of_range("Index out of range");
//     }

//     if (new_value >= heapArray[index]) {
//         throw std::invalid_argument("New value must be smaller than current value");
//     }
//     int in = -1;
//     for (int i = 0; i < size; ++i) {
//         if (heapArray[i].second == index) {
//             index = i;
//             break;
//         }
//     }
//     if (in == -1) {
//         return;
//     }

//     heapArray[in] = new_value;
//     heapifyUp(in);
// }

template<typename T>
class MaxHeap {
private:
    T* heapArray;
    int capacity;
    int size;
    void heapifyUp(int index); //Restore heap property bottom-up
    void heapifyDown(int index); // Restore heap property top-down

public:
    MaxHeap(); ///constructor
    MaxHeap(int size); //constructor
    ~MaxHeap();///destructor

    void enqueue(T item); //methods from UML
    void dequeue();
    T peek() ;
    int getSize() ;
    int getCapacity() ;
    bool isEmpty() ;

    
};

//constructor
template<typename T>
MaxHeap<T>::MaxHeap() : capacity(10), size(0) {
    heapArray = new T[capacity];
}

//constructor
template<typename T>
MaxHeap<T>::MaxHeap(int size) : capacity(size), size(0) {
    heapArray = new T[capacity];
}

//destructor
template<typename T>
MaxHeap<T>::~MaxHeap() {
    delete[] heapArray;
}

template<typename T>
void MaxHeap<T>::enqueue(T item) {
    if (size >= capacity) { //for expection
        throw std::overflow_error("Heap capacity exceeded");
    }
    heapArray[size++] = item;
    heapifyUp(size - 1);
}

template<typename T>
void MaxHeap<T>::dequeue() {
    if (isEmpty()) { //for exception
        throw std::underflow_error("Heap is empty");
    }
    T dequeuedElement = heapArray[0]; // Store the dequeued element
    heapArray[0] = heapArray[--size]; // Replace the root element with the last element
    heapifyDown(0); // Restore the heap property
    return dequeuedElement;
}

template<typename T>
T MaxHeap<T>::peek() {
    if (isEmpty()) {
        throw std::underflow_error("Heap is empty");
    }
    return heapArray[0];//root
}

template<typename T>
int MaxHeap<T>::getSize() {
    return size;
}

template<typename T>
int MaxHeap<T>::getCapacity() {
    return capacity;
}

template<typename T>
bool MaxHeap<T>::isEmpty() {
    return size == 0;
}


template<typename T>
void MaxHeap<T>::heapifyUp(int index) {
    // Move up the heap as long as the current element is greater than its parent.
    while (index > 0 && heapArray[index] > heapArray[(index - 1) / 2]) {
        std::swap(heapArray[index], heapArray[(index - 1) / 2]); //swap current with parent
        index = (index - 1) / 2; //update index
    }
}

template<typename T>
void MaxHeap<T>::heapifyDown(int index) {
    int maxIndex = index;
    int leftChild = 2 * index + 1;
    int rightChild = 2 * index + 2;

    if (leftChild < size && heapArray[leftChild] > heapArray[maxIndex]) { //check if leftchild is max
        maxIndex = leftChild;
    }
    if (rightChild < size && heapArray[rightChild] > heapArray[maxIndex]) { //check if rightchild is max
        maxIndex = rightChild;
    }

 // If the maximum node is not the current node, swap them and continue heapifying down.
    if (maxIndex != index) {
        std::swap(heapArray[index], heapArray[maxIndex]);
        heapifyDown(maxIndex);
    }
}

