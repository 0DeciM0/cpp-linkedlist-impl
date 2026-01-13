#ifndef LLIST_HPP
#define LLIST_HPP
#include <iostream>
using namespace std;

// Template Node class for the linked list
template <typename T>
class Node {
    public:
        // Constructor that initializes data and the next pointer
        Node(const T& data = T(), Node* next = nullptr) : data(data), next(next) {}

        T data;     // Data stored in the node
        Node* next; // Pointer to the next node
};

// Template Linked List class
template <typename T>
class linkedlist {
    Node<T>* root; // Start sentinel
    Node<T>* tail; // End sentinel
    int length;    // Size of the list

    // Helper to find the node preceding the given position
    Node<T>* findprev(Node<T>* pos){
        Node<T>* tmp = root;
        Node<T>* stop = end();
        while(tmp != stop && tmp->next != pos){
            tmp = tmp->next;
        }
        return tmp;
    }

    public:
        // Default constructor: Initializes an empty list
        linkedlist(){
            length = 0;
            root = new Node<T>();
            tail = root;
            tail->next = new Node<T>();
        }

        // Constructor creating n elements of a given value
        linkedlist(int n, const T& value = T()) : linkedlist() {
            insert(end(), n, value);
        }

        // Iterator range constructor
        linkedlist(Node<T>* first, Node<T>* last) : linkedlist() {
            while(first != last){
                insert(end(), first->data);
                first = first->next;
            }
        }

        // Copy constructor
        linkedlist(const linkedlist<T>& rhs) : linkedlist(rhs.begin(), rhs.end()) {}

        // Destructor: cleans up memory
        ~linkedlist(){
            clear();
            delete tail->next;
            delete tail;
            delete root;
        }

        // Assignment operator
        linkedlist<T>& operator = (const linkedlist<T>& rhs){
            return assign(rhs);
        }

        // Assign helper function
        linkedlist<T>& assign(const linkedlist<T>& rhs){
            clear();
            Node<T>* tmp = rhs.begin();
            while(tmp != rhs.end()){
                insert(end(), tmp->data);
                tmp = tmp->next;
            }
            return *this;
        }

        // Basic iterators and property checks
        Node<T>* begin()const{ return root->next; }
        Node<T>* end()const{ return tail->next; }
        bool isEmpty()const{ return begin() == end(); }
        int size()const{ return length; }

        // Core insertion methods
        void push_back(const T& value){
            insert(end(), value);
        }

        void push_front(const T& value){
            insert(begin(), value);
        }

        void insert(Node<T>* pos, const T& value){
            if(pos == end()){
                tail->next = new Node<T>(value, end());
                tail = tail->next;
            }
            else{
                Node<T>* temp = findprev(pos);
                if(temp == end()){
                    throw "Error : list::insert() for position is empty";
                }
                temp->next = new Node<T>(value, temp->next);
            }
            length++;
        }

        void insert(Node<T>* pos, int n, const T& value){
            for(int i = 0; i < n; i++){
                insert(pos, value);
            }
        }

        void insert(Node<T>* pos, Node<T>* first, Node<T>* last){
            while(first != last){
                insert(pos, first->data);
                first = first->next;
            }
        }

        // Deletion methods
        void erase(Node<T>* pos){
            if(isEmpty()){
                throw "Error : list::erase() for list is empty";
            }
            Node<T>* prev = root;
            if(pos == end() || pos == tail){
                pos = tail;
                prev = findprev(pos);
                prev->next = pos->next;
                tail = prev;
            }
            else{
                prev = findprev(pos);
                if(prev == end()){
                    throw "Error : list::erase() for position is empty";
                }
                prev->next = pos->next;
            }
            delete pos;
            length--;
        }

        void erase(Node<T>* first, Node<T>* last){
            Node<T>* tmp;
            while(first != last){
                tmp = first;
                first = first->next;
                erase(tmp);
            }
        }

        void clear(){
            erase(begin(), end());
        }

        // Accessors
        T& front(){
            if(isEmpty()){
                throw "Error : list::front() for list is empty";
            }
            return begin()->data;
        }

        T& back(){
            if(isEmpty()){
                throw "Error : list::back() for list is empty";
            }
            return tail->data;
        }

        void pop_back(){
            try{
                erase(end());
            }
            catch(const char* ex){
                throw "Error : list::pop_back() for list is empty";
            }
        }

        // Search methods
        Node<T>* find(const T& value)const{
            return find(begin(), value);
        }

        Node<T>* find(Node<T>* pos, const T& value)const{
            Node<T>* temp = pos;
            Node<T>* stop = end();
            while(temp != stop && temp->data != value){
                temp = temp->next;
            }
            return temp;
        }

        void pop_front(){
            try{
                erase(begin());
            }
            catch(const char* ex){
                throw "Error : list::pop_front() for list is empty";
            }
        }

        // Utility to print list content
        void print(){
            Node<T>* temp = root;
            while(temp != end()){
                cout << temp->data << " ";
                temp = temp->next;
            }
            cout << endl;
        }

};
#endif
