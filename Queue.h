// i222610_Noor Fatima_SE-B_Data Structure Project.
// i222631_Fatima Rathore_SE-B_Data Structure Project.

#pragma once

#include <iostream>
#include <string>
using namespace std;

//Class represeting the Queue for Dijistra's Alogothrim.
class SimpleQueue {
private:
    int front, rear, capacity;
    int* array;

public:
    //Parameterized Constructor.
    SimpleQueue(int size) {
        front = rear = 0;
        capacity = size;
        array = new int[size];
    }

    //Destructor.
    ~SimpleQueue() {
        delete[] array;
    }

    //Function to enqueue the item into the queue.
    void enqueue(int item) {
        if ((rear + 1) % capacity == front) {
            // Queue is full
            return;
        }
        array[rear] = item;
        rear = (rear + 1) % capacity;
    }

    //Function to dequeue the item from the queue.
    int dequeue() {
        //Queue is empty.
        if (front == rear) {
            return -1; // Assuming -1 represents an invalid node ID.
        }
        int item = array[front];
        front = (front + 1) % capacity;
        return item;
    }

    //Function to check if the queue is empty or not.
    bool isEmpty() {
        return front == rear;
    }
};
