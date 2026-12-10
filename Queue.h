#ifndef QUEUE_H
#define QUEUE_H

#include "Node.h"

class Queue{
private:
    int front;
    int rear;
    int size;
    Node** Q;

public:
    Queue(int s){
        size = s;
        front = -1;
        rear = -1;

        Q = new Node*[size];
    }

    ~Queue(){
        delete[] Q;
    }

    bool isEmpty(){
        return front == rear;
    }

    bool isFull(){
        return rear == size - 1;
    }
    void enqueue(Node* p){
        if(isFull()){
            return;
        }

        rear++;
        Q[rear] = p;
    }

    Node* dequeue(){
        if(isEmpty()){
            return nullptr;
        }

        front++;
        return Q[front];
    }
};

#endif