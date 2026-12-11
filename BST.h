#ifndef BST_H
#define BST_H

#include <iostream>
#include <vector>
#include "Node.h"
#include <cstdlib>
#include "Queue.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
using namespace std;

class BST{
private:
    Node* root;
    void clear(Node* p){
        if(p != nullptr){
            clear(p->lchild);
            clear(p->rchild);
            delete p;
        }
    }
    Node* buildBalanced(vector<int>& values, int start, int end){

        if(start > end){
            return nullptr;
        }

        int mid = (start + end) / 2;

        Node* p = new Node(values[mid]);

        p->lchild = buildBalanced(values, start, mid - 1);

        p->rchild = buildBalanced(values, mid + 1, end);

        return p;
    }

public:
    bool saveTree(string filename){

        ofstream file(filename);

        if(!file.is_open()){
            return false;
        }

        vector<int> values = getPreorder();

        for(int value : values){
            file << value << " ";
        }

        file.close();

        return !file.fail();
    }
    bool loadTree(string filename){

        ifstream file(filename);

        if(!file.is_open()){
            return false;
        }

        vector<int> values;
        int value;

        while(file >> value){
            values.push_back(value);
        }

        if(!file.eof() || file.bad()){
            return false;
        }

        file.close();

        clear();

        for(int value : values){
            insert(value);
        }

        return true;
    }
    void balanceTree(){

        vector<int> values = getInorder();

        clear();

        root = buildBalanced(values, 0, (int)values.size() - 1);
    }

    void generateRandomTree(int n){

        if(n <= 0 || n > 100){
            return;
        }

        clear();

        int count = 0;

        while(count < n){

            int value = rand() % 100;

            if(!search(value)){
                insert(value);
                count++;
            }
        }
    }

    void clear(){
        clear(root);
        root = nullptr;
    }
    Node* getRoot(){
        return root;
    }
    BST(){
        root = nullptr;
    }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    vector<int> getLevelOrder(){

        vector<int> values;

        if(root == nullptr){
            return values;
        }

        Queue q(countNodes());

        q.enqueue(root);

        while(!q.isEmpty()){

            Node* p = q.dequeue();

            values.push_back(p->data);

            if(p->lchild != nullptr){
                q.enqueue(p->lchild);
            }

            if(p->rchild != nullptr){
                q.enqueue(p->rchild);
            }
        }

        return values;
    }


    void insert(int x){

        if(root == nullptr){
            root = new Node(x);
            return;
        }

        Node* p = root;
        Node* parent = nullptr;

        while(p != nullptr){

            parent = p;

            // If x < p->data, go left
            if(x < p->data){
                p = p->lchild;
            }
            else if(x > p->data){
                p = p->rchild;
            }
            else{
                return; // If equal, return
            }
        }

        // Create a new Node
        Node* newNode = new Node(x);

        // Connect it to parent
        if(x < parent->data){
            parent->lchild = newNode;
        }
        else{
            parent->rchild = newNode;
        }
    }
    Node* search(int x){
        Node* p = root;

        while(p != nullptr){

            // If equal, return p
            if(x == p->data){
                return p;
            }

            // If smaller, go left
            if(x < p->data){
                p = p->lchild;
            }
            // If bigger, go right
            else{
                p = p->rchild;
            }

        }

        return nullptr;
    }
    Node* findMin(){
        return findMin(root);
    }

    Node* findMax(){
        return findMax(root);
    }

    Node* findMin(Node* p){
        if(p == nullptr){
            return nullptr;
        }

        while(p->lchild != nullptr){
            p = p->lchild;
        }

        return p;
    }
    Node* findMax(Node* p){
        if(p == nullptr){
            return nullptr;
        }

        while(p->rchild != nullptr){
            p = p->rchild;
        }

        return p;
    }
    void remove(int x){
        root = remove(root, x);
    }
    Node* remove(Node* p, int x){

        if(p == nullptr){
            return nullptr;
        }

        if(x < p->data){
            p->lchild = remove(p->lchild, x);
        }
        else if(x > p->data){
            p->rchild = remove(p->rchild, x);
        }
        else{

            // Case 1 & 2: Zero or one child
            if(p->lchild == nullptr){
                Node* temp = p->rchild;
                delete p;
                return temp;
            }
            else if(p->rchild == nullptr){
                Node* temp = p->lchild;
                delete p;
                return temp;
            }


            // Case 3: Two children
            Node* temp = findMin(p->rchild);
            p->data = temp->data;
            p->rchild = remove(p->rchild, temp->data);

        }

        return p;
    }
    void inorder(Node* p, vector<int>& values){
        if(p != nullptr){
            inorder(p->lchild, values);
            values.push_back(p->data);
            inorder(p->rchild, values);
        }
    }

    void preorder(Node* p, vector<int>& values){
        if(p != nullptr){
            values.push_back(p->data);
            preorder(p->lchild, values);
            preorder(p->rchild, values);
        }
    }

    void postorder(Node* p, vector<int>& values){
        if(p != nullptr){
            postorder(p->lchild, values);
            postorder(p->rchild, values);
            values.push_back(p->data);
        }
    }
    void inorder(Node* p){
        if(p != nullptr){
            inorder(p->lchild);
            cout << p->data << " ";
            inorder(p->rchild);
        }
    }

    void inorder(){
        inorder(root);
    }
    void preorder(Node* p){
        if(p != nullptr){
            cout << p->data << " ";
            preorder(p->lchild);
            preorder(p->rchild);
        }
    }

    void preorder(){
        preorder(root);
    }
    void postorder(Node* p){
        if(p != nullptr){
            postorder(p->lchild);
            postorder(p->rchild);
            cout << p->data << " ";
        }
    }
    void postorder(){
        postorder(root);
    }
    vector<int> getInorder(){
        vector<int> values;
        inorder(root, values);
        return values;
    }

    vector<int> getPreorder(){
        vector<int> values;
        preorder(root, values);
        return values;
    }

    vector<int> getPostorder(){
        vector<int> values;
        postorder(root, values);
        return values;
    }
    int countNodes(Node* p){
        if(p == nullptr){
            return 0;
        }

        return countNodes(p->lchild)
               + countNodes(p->rchild) + 1;
    }
    int countNodes(){
        return countNodes(root);
    }

    int countLeaves(Node* p){
        if(p == nullptr){
            return 0;
        }

        if(p->lchild == nullptr && p->rchild == nullptr){
            return 1;
        }

        return countLeaves(p->lchild) + countLeaves(p->rchild);
    }

    int countLeaves(){
        return countLeaves(root);
    }

    int height(Node* p){
        if(p == nullptr){
            return 0;
        }

        int leftHeight = height(p->lchild);
        int rightHeight = height(p->rchild);

        if(leftHeight > rightHeight){
            return leftHeight + 1;
        }
        else{
            return rightHeight + 1;
        }
    }

    int height(){
        return height(root);
    }

    bool isBalanced(Node* p){
        if(p == nullptr){
            return true;
        }

        int leftHeight = height(p->lchild);
        int rightHeight = height(p->rchild);

        if(abs(leftHeight - rightHeight) > 1){
            return false;
        }

        return isBalanced(p->lchild) && isBalanced(p->rchild);
    }

    bool isBalanced(){
        return isBalanced(root);
    }



    ~BST(){
        clear(root);
    }
};

#endif