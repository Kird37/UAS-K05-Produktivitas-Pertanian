#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "model.h"
#include <string>

class LinkedList {
public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool insertBack(const Candidate& c);
    bool insertFront(const Candidate& c);
    Node* findById(const std::string& id) const;
    bool updateById(const std::string& id, const Candidate& updated);
    bool deleteById(const std::string& id);
    void display() const;
    int count() const;
    void clear();
    Node* head() const;
    bool isEmpty() const;

private:
    Node* head_;
    int count_;
};

#endif
