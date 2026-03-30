// i222610_Noor Fatima_SE-B_Data Structure Project.
// i222631_Fatima Rathore_SE-B_Data Structure Project.

#pragma once

#include <iostream>
using namespace std;

//Class represents the node of Linked List.
template <typename T>
class ListNode
{
public:
    T data;
    ListNode* next; // Pointer to the next Node.
};


//Class that represents the Singly Linked List.
template <typename T>
class SinglyLinkedList
{
private:

public:
    ListNode<T>* head;

public:
    //Default Constructor.
    SinglyLinkedList()
    {
        head = nullptr;
    }

    //Destructor.
    ~SinglyLinkedList()
    {
        delete head;
    }
    //Function to check if the linked list is empty.
    bool is_Empty()
    {
        bool isEmpty = false;

        if (head == nullptr)
        {
            isEmpty = true;
        }
        return isEmpty;
    }

    //Function to insert the new node with the given value at the end of the linked list.
    void InsertAtEnd(T value)
    {
        ListNode<T>* temp = new ListNode<T>();
        temp->data = value;
        temp->next = nullptr;

        if (is_Empty())
        {
            head = temp;
        }
        else
        {
            ListNode<T>* current = head;
            while (current->next != nullptr)
            {
                current = current->next;
            }

            current->next = temp;
        }
    }

    //Function to delete the node with the specific value from the linked list.
    void deleteSpecificValue(T value) {
        if (is_Empty()) {
            cout << "SINGLY LINKED LIST IS EMPTY" << endl;
            return;
        }

        if (head->data == value) {
            // If the value to be deleted is in the head node
            ListNode<T>* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        ListNode<T>* current = head;
        while (current->next != nullptr && current->next->data != value) {
            current = current->next;
        }

        if (current->next != nullptr) {
            // If the value is found, delete the node
            ListNode<T>* temp = current->next;
            current->next = temp->next;
            delete temp;
            return;
        }
        else {
            cout << "Value not found in the list" << endl;
        }
    }

    //Function to display the elements the linked list.
    void Display()
    {
        if (is_Empty())
        {
            cout << "SINGLY LINKED LIST IS EMPTY" << endl;
        }
        else
        {
            ListNode<T>* current = head;
            while (current != nullptr)
            {
                cout << current->data << "  ";
                current = current->next;
            }
        }
    }
};

