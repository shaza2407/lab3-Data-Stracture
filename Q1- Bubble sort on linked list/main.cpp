#include <iostream>
using namespace std;
class node {
public:
    int data;
    node *next;
    node* prev;
    node(int d) {
        data =d;
        next = NULL;
        prev = NULL;
    }
};

class LinkedList {
    node *head;
    node *tail;
    int size;

    node* getNodeUsingData(int data) {
        node *cur = head;
        while (cur != NULL) {
            if (cur->data == data)
                return cur;
            cur = cur->next;
        }
        return NULL;
    }
public:
    LinkedList() {
        head = NULL;
        tail = NULL;
        size = -1;
    }
    void add(int data) {
        size++;
        node* newNode = new node(data);
        //first node
        if (head == NULL) {
            head = tail =newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
    }
    bool SearchNodeByData(int data) {
        node* newNode = getNodeUsingData(data);
        if (newNode != NULL) {
            return true;
        }
        return false;
    }

    void display() {
        node* cur = head;
        if (head == NULL)
            throw "Empty Linked List\n";
        while (cur != NULL) {
            cout << cur->data << '\t';
            cur = cur ->next;
        }
        cout << '\n';
    }

    void remove(int data) {
        node* cur = getNodeUsingData(data);
        if (cur == NULL)
            throw "data not found to be deleted\n";
        //remove from the end
        if (cur == tail) {
            if (cur == head) {
                head = tail = NULL;
            }
            else {
                tail = tail->prev;
                tail->next = NULL;
            }
        }
        //first
        else if (cur == head) {
            head = head->next;
            head->prev = NULL;
        }
        //middle
        else {
            cur->prev->next = cur->next;
            cur->next->prev = cur->prev;
        }
        delete cur;
        size--;
    }

    //add node after given node
    void InsertAfter(int data, int afterData){
        node *preNode = getNodeUsingData(afterData);
        if (preNode == NULL) {
            cout << "node is not found in the linked list\n";
        }
        else {
            //add after tail (at the end)
            if (preNode == tail) {
                add(data);
            }
            //added in the middle
            else {
                node *newNode = new node(data);
                preNode->next->prev = newNode;
                newNode->prev = preNode;
                newNode->next = preNode->next;
                preNode->next = newNode;
            }
            size++;
        }
    }

    void InsertBefore(int data, int beforeData) {
        node *postNode = getNodeUsingData(beforeData);
        if (postNode == NULL) {
           throw "node is not found in the linked list\n";
        }
        else {
            node* newNode = new node(data);
            newNode->data = data;

            //before the head (at the beginning)
            if (postNode == head) {
                head->prev = newNode;
                newNode->next = head;
                head = newNode;
            }
            //in the middle
            else {
                postNode->prev->next = newNode;
                newNode->prev = postNode->prev;
                postNode->prev = newNode;
                newNode->next = postNode;

            }
            size++;
        }
    }
    int GetCount() {
        return size;
    }

    int GetDataByIndex(int index) {
        if (index >= size)
            throw "Out of Boundry\n";

        node* cur = head;
        for (int i=0 ; i < index ; i++) {
            cur = cur->next;
        }
        return cur->data;
    }

    int operator[](int index) {
        return GetDataByIndex(index);
    }

    void swap(int &a , int &b) {
        int tmp = a;
        a = b;
        b = tmp;
    }
    void bubbleSort(){
        bool flag = false;
        for (int i = 0 ; i < size-1 && !flag; i ++) {
            flag = true;
            for (int j = 0 ; j < size-i-1 ; j++) {
                if ( )
            }
        }
    }

    ~LinkedList() {
        node* cur = head;
        while (cur != NULL) {
            node* temp = cur;
            cur = cur->next;
            delete temp;
        }
        head = tail = NULL;
        size = 0;
    }
};
int main() {


    try {
        LinkedList l;
        l.add(4);
        l.add(3);
        l.add(1);
        l.display();    //4   3   1
        l.remove(2);
        l.remove(3);
        l.display();    //4   1
        // Day1 - LinkedList:
        //
        // // 1- insert node after given node
        //     void InsertAfter(int data, int afterData);

        l.InsertAfter(50 , 4);
        l.InsertAfter(100 , 1);
        l.display();    //4   50   1   100

        // // 2- insert node before given node
        // void InsertBefore(int data, int beforeData);
        l.InsertBefore(200,50);
        l.InsertBefore(10,4);
        l.display();


        // // 3- get number of nodes
        // int GetCount();
        cout << l.GetCount() << '\n';

        // // 4- get data in the given
        // 4.a- int GetDataByIndex(int index);
        cout<< l.GetDataByIndex(0)<< '\n';
        //
        cout<< l.GetDataByIndex(1)<< '\n';
        //
        cout<< l.GetDataByIndex(2)<< '\n';
        //
        cout<< l.GetDataByIndex(7)<< '\n';      //to try out of boundary

        // 4.b- Overloading Operator for []
        //
        cout <<l[0] <<'\n';
        //
        cout <<l[1] << '\n';
        //
    }
    catch (const char* msg) {
        cout << msg << endl;
    }
    return 0;
}