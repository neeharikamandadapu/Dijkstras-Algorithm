/*
Author: Neeharika Mandadapu
Class Selgrad 310 MW 4:30 - 5:45pm
Date: February 21st 2024
decription: Makes a templated queue implmenmted with linked list has two classes one for the nodes in the queue
and the other for functions to enqueue adn dequeue and so on
*/
#ifndef Queue_mandadapu_hpp
#define Queue_mandadapu_hpp
#include <iostream>

//QNode represents a single node in queue 
template<typename T>
class QNode {
   public:
      T data;
      QNode* next;

       // Constructor initializes node with data and nullptr as next
      QNode(T item) : data(item), next(nullptr) {}
      };

//Queue class represents a First-In-First-Out (FIFO) data structure
template<typename T>
class Queue {
   private:
      QNode<T>* head;
      QNode<T>* tail;
      int count;

   public:

      //empty queue
      Queue() : head(nullptr), tail(nullptr), count(0) {}

      //deconstructor
      ~Queue() {
         empty();
      }

      //insert element last of queue
      void enqueue(T item) {
         QNode<T>* temp = new QNode<T>(item);
         if (isEmpty()) {
               head = tail = temp;
         } else {
               tail->next = temp; //add at end
               tail = temp;  // change tail
        
         }
         count++; //adds to si
      }

      void dequeue() {
         if (!isEmpty()) {
               QNode<T>* temp = head; //store previous head
               head = head->next; //next node as head
               delete temp;
               if (head == NULL){
                  tail = NULL;
                  }
         }
         count--;
         if (isEmpty()) {
            tail = NULL;
         }
      }
      
      //to get head of queue
      T front() const {
         if (!isEmpty()) {
            return head->data;
         }
      }
      
      //size of queue
      int size() const {
         return count;
      }
      
      //empty the queue
       void empty() {
         while (!isEmpty()) {
            dequeue();
         }
       }
      
       bool isEmpty() const {
         return head == nullptr;
       }
};

#endif