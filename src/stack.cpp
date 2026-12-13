#include "stack.h"

UndoStack::UndoStack() : top_(nullptr), size_(0) {}

UndoStack::~UndoStack() {
    clear();
}

void UndoStack::push(const Action& a) {
    StackNode* node = new StackNode(a);
    node->next = top_;
    top_ = node;
    ++size_;
}

bool UndoStack::pop(Action& out) {
    if (top_ == nullptr) return false;
    StackNode* node = top_;
    out = node->data;
    top_ = node->next;
    delete node;
    --size_;
    return true;
}

bool UndoStack::peek(Action& out) const {
    if (top_ == nullptr) return false;
    out = top_->data;
    return true;
}

bool UndoStack::isEmpty() const {
    return top_ == nullptr;
}

int UndoStack::size() const {
    return size_;
}

const StackNode* UndoStack::top() const {
    return top_;
}

void UndoStack::clear() {
    while (top_ != nullptr) {
        StackNode* next = top_->next;
        delete top_;
        top_ = next;
    }
    size_ = 0;
}
