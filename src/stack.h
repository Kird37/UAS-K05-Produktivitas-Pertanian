#ifndef STACK_H
#define STACK_H

#include "model.h"

enum class ActionType { ADD, UPDATE, DELETE_REC };

struct Action {
    ActionType type = ActionType::ADD;
    Candidate before;
    Candidate after;
    bool hasBefore = false;
    bool hasAfter = false;
};

struct StackNode {
    Action data;
    StackNode* next;
    explicit StackNode(const Action& a) : data(a), next(nullptr) {}
};

class UndoStack {
public:
    UndoStack();
    ~UndoStack();
    UndoStack(const UndoStack&) = delete;
    UndoStack& operator=(const UndoStack&) = delete;

    void push(const Action& a);
    bool pop(Action& out);
    bool peek(Action& out) const;
    bool isEmpty() const;
    int size() const;
    void clear();
    const StackNode* top() const;

private:
    StackNode* top_;
    int size_;
};

#endif
