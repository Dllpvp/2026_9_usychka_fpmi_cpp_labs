#include "forward_list_impl.h"
#include <iostream>

ForwardList::ForwardList() : head_(nullptr), size_(0) {}

ForwardList::ForwardList(size_t count, int32_t value) : head_(nullptr), size_(0) {
    for (size_t i = 0; i < count; ++i) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> init) : head_(nullptr), size_(0) {
    Node* tail = nullptr;
    for (int32_t val : init) {
        Node* node = new Node(val);
        if (!head_) {
            head_ = node;
        } else {
            tail->next_ = node;
        }
        tail = node;
        ++size_;
    }
}

ForwardList::ForwardList(const ForwardList& other) : head_(nullptr), size_(0) {
    Node* curr = other.head_;
    Node* tail = nullptr;
    while (curr) {
        Node* node = new Node(curr->value_);
        if (!head_) {
            head_ = node;
        } else {
            tail->next_ = node;
        }
        tail = node;
        curr = curr->next_;
        ++size_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        Clear();
        Node* curr = other.head_;
        Node* tail = nullptr;
        while (curr) {
            Node* node = new Node(curr->value_);
            if (!head_) {
                head_ = node;
            } else {
                tail->next_ = node;
            }
            tail = node;
            curr = curr->next_;
            ++size_;
        }
    }
    return *this;
}

ForwardList::~ForwardList() {
    Clear();
}

ForwardList::Iterator ForwardList::begin() { return Iterator(head_); }
ForwardList::Iterator ForwardList::end() { return Iterator(nullptr); }
ForwardList::ConstIterator ForwardList::begin() const { return ConstIterator(head_); }
ForwardList::ConstIterator ForwardList::end() const { return ConstIterator(nullptr); }
ForwardList::ConstIterator ForwardList::cbegin() const { return ConstIterator(head_); }
ForwardList::ConstIterator ForwardList::cend() const { return ConstIterator(nullptr); }
ForwardList::Iterator ForwardList::before_begin() { return Iterator(nullptr); }
ForwardList::ConstIterator ForwardList::before_begin() const { return ConstIterator(nullptr); }
ForwardList::ConstIterator ForwardList::cbefore_begin() const { return ConstIterator(nullptr); }

void ForwardList::PushFront(int32_t value) {
    Node* node = new Node(value);
    node->next_ = head_;
    head_ = node;
    ++size_;
}

void ForwardList::PopFront() {
    if (head_) {
        Node* tmp = head_;
        head_ = head_->next_;
        delete tmp;
        --size_;
    }
}

void ForwardList::Remove(int32_t value) {
    while (head_ && head_->value_ == value) {
        PopFront();
    }
    Node* curr = head_;
    while (curr && curr->next_) {
        if (curr->next_->value_ == value) {
            Node* to_del = curr->next_;
            curr->next_ = to_del->next_;
            delete to_del;
            --size_;
        } else {
            curr = curr->next_;
        }
    }
}

void ForwardList::Clear() {
    while (head_) {
        PopFront();
    }
}

bool ForwardList::FindByValue(int32_t value) {
    Node* curr = head_;
    while (curr) {
        if (curr->value_ == value) return true;
        curr = curr->next_;
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    Node* curr = head_;
    bool first = true;
    while (curr) {
        if (!first) out << " ";
        out << curr->value_;
        first = false;
        curr = curr->next_;
    }
}

int32_t ForwardList::Front() const {
    if (!head_) return 0;
    return head_->value_;
}

size_t ForwardList::Size() const { return size_; }

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (other.size_ == 0) return;
    Node* last = other.head_;
    while (last->next_) last = last->next_;
    Node* p = pos.position_;
    if (p) {
        last->next_ = p->next_;
        p->next_ = other.head_;
    } else {
        last->next_ = head_;
        head_ = other.head_;
    }
    size_ += other.size_;
    other.head_ = nullptr;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* src = it.position_;
    if (!src || !src->next_) return;
    Node* moved = src->next_;
    Node* p = pos.position_;
    if (p == moved) return;
    src->next_ = moved->next_;
    --other.size_;
    if (p) {
        moved->next_ = p->next_;
        p->next_ = moved;
    } else {
        moved->next_ = head_;
        head_ = moved;
    }
    ++size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first, ConstIterator last) {
    Node* f = first.position_;
    Node* l = last.position_;
    if (!f || f == l) return;
    Node* range_start = f->next_;
    if (!range_start || range_start == l) return;
    Node* range_end = range_start;
    size_t count = 1;
    while (range_end->next_ && range_end->next_ != l) {
        range_end = range_end->next_;
        ++count;
    }
    f->next_ = l;
    Node* p = pos.position_;
    if (p) {
        range_end->next_ = p->next_;
        p->next_ = range_start;
    } else {
        range_end->next_ = head_;
        head_ = range_start;
    }
    size_ += count;
    other.size_ -= count;
}
