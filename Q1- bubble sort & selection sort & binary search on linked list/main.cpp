#include <iostream>
using namespace std;

class node {
public:
    int data;
    node* next;
    node* prev;
    node(int d) {
        data = d;
        next = NULL;
        prev = NULL;
    }
};

class LinkedList {
    node* head;
    node* tail;
    int size;

    node* getNodeUsingData(int data) {
        node* cur = head;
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
        size = 0;
    }

    void add(int data) {
        node* newNode = new node(data);
        if (head == NULL) {
            head = tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    bool SearchNodeByData(int data) {
        return getNodeUsingData(data) != NULL;
    }

    void display() {
        if (head == NULL) {
            cout << "Empty Linked List\n";
            return;
        }

        node* cur = head;

        while (cur != NULL) {
            cout << cur->data << '\t';
            cur = cur->next;
        }
        cout << '\n';
    }

    void remove(int data) {
        node* cur = getNodeUsingData(data);

        if (cur == NULL)
            throw "Data not found to be deleted\n";
        //only one node
        if (cur == head && cur == tail) {
            head = tail = NULL;
        }
        //first element
        else if (cur == head) {
            head = head->next;
            head->prev = NULL;
        }
        else if (cur == tail) {
            tail = tail->prev;
            tail->next = NULL;
        }
        else {
            cur->prev->next = cur->next;
            cur->next->prev = cur->prev;
        }
        delete cur;
        size--;
    }

    void InsertAfter(int data, int afterData) {
        node* preNode = getNodeUsingData(afterData);

        if (preNode == NULL) {
            throw "Node is not found in the linked list\n";
        }
        node* newNode = new node(data);
        if (preNode == tail) {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        else {
            newNode->next = preNode->next;
            newNode->prev = preNode;
            preNode->next->prev = newNode;
            preNode->next = newNode;
        }
        size++;
    }

    void InsertBefore(int data, int beforeData) {
        node* postNode = getNodeUsingData(beforeData);

        if (postNode == NULL) {
            throw "Node is not found in the linked list\n";
        }

        node* newNode = new node(data);

        if (postNode == head) {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        else {
            newNode->prev = postNode->prev;
            newNode->next = postNode;

            postNode->prev->next = newNode;
            postNode->prev = newNode;
        }

        size++;
    }

    int GetCount() {
        return size;
    }

    int GetDataByIndex(int index) {
        if (index < 0 || index >= size)
            throw "Out of Boundary\n";
        node* cur = head;
        for (int i = 0; i < index; i++) {
            cur = cur->next;
        }
        return cur->data;
    }

    int operator[](int index) {
        return GetDataByIndex(index);
    }

    void swap(int& a, int& b) {
        int tmp = a;
        a = b;
        b = tmp;
    }
    void bubbleSort() {
        bool flag = false;
        for (int i = 0; i < size - 1 && !flag; i++) {
            flag = true;
            node* cur = head;
            for (int j = 0; j < size - i - 1; j++) {

                if (cur->data > cur->next->data) {
                    swap(cur->data, cur->next->data);
                    flag = false;
                }

                cur = cur->next;
            }
        }
    }

    void selectionSort() {

        for (node* i = head; i != NULL && i->next != NULL; i = i->next) {

            node* minNode = i;

            for (node* j = i->next; j != NULL; j = j->next) {

                if (j->data < minNode->data) {
                    minNode = j;
                }
            }

            if (minNode != i) {
                swap(i->data, minNode->data);
            }
        }
    }

    // Get node by index
    node* getNodeByIndex(int index) {
        node* cur = head;
        for (int i = 0; i < index; i++)
            cur = cur->next;
        return cur;
    }

    int binarySearch(int data) {
        int low = 0;
        int high = size - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            node* midNode = getNodeByIndex(mid);

            if (midNode->data == data)
                return mid;
            if (midNode->data < data)
                low = mid + 1;
            else
                high = mid - 1;
        }
        return -1;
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

        // Add
        l.add(40);
        l.add(10);
        l.add(30);
        l.add(20);
        l.add(50);

        cout << "Original List: ";
        l.display();

        // Insert After
        l.InsertAfter(60, 50);

        cout << "After InsertAfter: ";
        l.display();

        // Insert Before
        l.InsertBefore(5, 10);

        cout << "After InsertBefore: ";
        l.display();

        cout << "Count: " << l.GetCount() << endl;

        // Bubble Sort
        l.bubbleSort();

        cout << "\nBubble Sort: ";
        l.display();

        // Binary Search
        cout << "\nSearch 30: "
             << l.binarySearch(30) << endl;

        cout << "Search 100: "
             << l.binarySearch(100) << endl;

        // Selection Sort test
        LinkedList l2;

        l2.add(40);
        l2.add(10);
        l2.add(30);
        l2.add(20);
        l2.add(50);


    }
    catch (const char* msg) {
        cout << msg << endl;
    }

    return 0;
}
