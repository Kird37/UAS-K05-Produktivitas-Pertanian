#include "linked_list.h"
#include <iostream>
#include <iomanip>

LinkedList::LinkedList() : head_(nullptr), count_(0) {}

LinkedList::~LinkedList() {
    clear();
}

bool LinkedList::isEmpty() const {
    return head_ == nullptr;
}

Node* LinkedList::head() const {
    return head_;
}

int LinkedList::count() const {
    return count_;
}

bool LinkedList::insertBack(const Candidate& c) {
    if (findById(c.id) != nullptr) {
        return false;
    }
    Node* node = new Node(c);
    if (head_ == nullptr) {
        head_ = node;
    } else {
        Node* cur = head_;
        while (cur->next != nullptr) {
            cur = cur->next;
        }
        cur->next = node;
    }
    ++count_;
    return true;
}

bool LinkedList::insertFront(const Candidate& c) {
    if (findById(c.id) != nullptr) {
        return false;
    }
    Node* node = new Node(c);
    node->next = head_;
    head_ = node;
    ++count_;
    return true;
}

Node* LinkedList::findById(const std::string& id) const {
    Node* cur = head_;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

bool LinkedList::updateById(const std::string& id, const Candidate& updated) {
    Node* node = findById(id);
    if (node == nullptr) {
        return false;
    }
    // keep identity stable if caller passes same id; disallow changing to duplicate id
    if (updated.id != id && findById(updated.id) != nullptr) {
        return false;
    }
    node->data = updated;
    return true;
}

bool LinkedList::deleteById(const std::string& id) {
    if (head_ == nullptr) {
        return false;
    }
    if (head_->data.id == id) {
        Node* target = head_;
        head_ = head_->next;
        delete target;
        --count_;
        return true;
    }
    Node* prev = head_;
    Node* cur = head_->next;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            prev->next = cur->next;
            delete cur;
            --count_;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void LinkedList::display() const {
    if (head_ == nullptr) {
        std::cout << "(list kosong)\n";
        return;
    }
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(16) << "Nama"
              << std::setw(10) << "Periode"
              << std::right
              << std::setw(8) << "Area"
              << std::setw(12) << "Hasil/ha"
              << std::setw(10) << "Kualitas"
              << std::setw(6) << "Freq"
              << std::setw(12) << "EffAir"
              << std::setw(12) << "EffPupuk"
              << std::setw(12) << "EffTK"
              << "  " << std::left << std::setw(16) << "Status" << "\n";
    std::cout << std::string(120, '-') << "\n";
    Node* cur = head_;
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        std::cout << std::left
                  << std::setw(6) << c.id
                  << std::setw(16) << c.nama
                  << std::setw(10) << c.periode
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(8) << c.areaHa
                  << std::setw(12) << c.hasilPanenKgPerHa
                  << std::setw(10) << c.kualitas
                  << std::setw(6) << c.frekuensiPanen
                  << std::setw(12) << c.efisiensiAir
                  << std::setw(12) << c.efisiensiPupuk
                  << std::setw(12) << c.efisiensiTenagaKerja
                  << "  " << std::left << std::setw(16) << statusToString(c.status);
        if (!c.statusReason.empty()) {
            std::cout << " (" << c.statusReason << ")";
        }
        std::cout << "\n";
        cur = cur->next;
    }
}

void LinkedList::clear() {
    Node* cur = head_;
    while (cur != nullptr) {
        Node* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    head_ = nullptr;
    count_ = 0;
}
