//
// Edited by Gabriel Martinez on 11/03/2025
//
#ifndef CIRCULARTEMPLATEDLIST_LINKEDLIST_H
#define CIRCULARTEMPLATEDLIST_LINKEDLIST_H

#include <iostream>
#include "Media.h"

// === Phase 1 & 2: Generic Circular Linked List ===
template <typename T>
struct Node {
    T data;       // Generic data type (e.g., Media*, Song*, Podcast*)
    Node<T>* next;

    Node(T value) : data(value), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    Node<T>* current;  // For playNext() circular traversal

public:
    LinkedList() : head(nullptr), tail(nullptr), current(nullptr) {}

    // Destructor
    ~LinkedList() {
        if (!head) return;

        Node<T>* temp = head;
        do {
            Node<T>* nextNode = temp->next;
            delete temp->data;   // Delete the stored Media* (polymorphic)
            delete temp;
            temp = nextNode;
        } while (temp != head);  // Stop when we circle back to head

        head = nullptr;
        tail = nullptr;
        std::cout << "\n[Playlist cleanup complete. All memory deallocated.]" << std::endl;
    }

    // Insert new node at end (maintain circularity)
    void insert(T newData) {
        Node<T>* newNode = new Node<T>(newData);

        if (!head) {
            head = newNode;
            tail = newNode;
            newNode->next = head;  // circular link
            current = head;        // start current at head
        } else {
            tail->next = newNode;
            tail = newNode;
            tail->next = head;     // keep circular
        }
    }

    // Display all items in circular list
    void displayList() const {
        if (!head) {
            std::cout << "\n[Playlist is empty.]" << std::endl;
            return;
        }

        std::cout << "\n--- Current Playlist ---" << std::endl;
        Node<T>* temp = head;
        int index = 1;

        do {
            std::cout << index++ << ". " << temp->data->toString() << std::endl;
            temp = temp->next;
        } while (temp != head);

        std::cout << "------------------------" << std::endl;
    }

    // Play the current media item
    void playCurrent() const {
        if (current)
            current->data->play();
        else
            std::cout << "[Playlist is empty. Nothing to play.]" << std::endl;
    }

    // Move to the next song (circular wrap-around)
    void playNext() {
        if (!current) {
            std::cout << "[Playlist is empty.]" << std::endl;
            return;
        }
        current = current->next;
        current->data->play();
    }
};

#endif // CIRCULARTEMPLATEDLIST_LINKEDLIST_H
