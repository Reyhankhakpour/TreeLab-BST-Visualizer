#ifndef NODE_H
#define NODE_H

class Node{
public:
    int data;
    Node* lchild;
    Node* rchild;

    Node(int x){
        data = x;
        lchild = nullptr;
        rchild = nullptr;
    }
};
#endif