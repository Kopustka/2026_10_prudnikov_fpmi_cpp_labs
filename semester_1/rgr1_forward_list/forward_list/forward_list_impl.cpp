#include "forward_list_impl.h"

#include <stdexcept>
#include <utility>

// ---------------- iterators ----------------

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_.next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_.next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return begin();
}

ForwardList::ConstIterator ForwardList::cend() const {
    return end();
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(&head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    // ConstIterator is the same type as Iterator, so it stores Node*
    return ConstIterator(const_cast<Node*>(&head_));
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return before_begin();
}

// ---------------- constructors / destructor ----------------

ForwardList::ForwardList() = default;

ForwardList::ForwardList(const ForwardList& other) {
    Node* tail = &head_;
    for (Node* cur = other.head_.next_; cur != nullptr; cur = cur->next_) {
        tail->next_ = new Node(cur->value_);
        tail = tail->next_;
        ++size_;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) {
    for (size_t i = 0; i < count; ++i) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> init) {
    Node* tail = &head_;
    for (int32_t value : init) {
        tail->next_ = new Node(value);
        tail = tail->next_;
        ++size_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        ForwardList copy(other);
        std::swap(head_.next_, copy.head_.next_);
        std::swap(size_, copy.size_);
    }  // copy's destructor frees the old nodes
    return *this;
}

ForwardList::~ForwardList() {
    Clear();
}

// ---------------- modifiers ----------------

void ForwardList::PushFront(int32_t value) {
    Node* node = new Node(value);
    node->next_ = head_.next_;
    head_.next_ = node;
    ++size_;
}

void ForwardList::PopFront() {
    if (head_.next_ == nullptr) {
        throw std::out_of_range("PopFront: list is empty");
    }
    Node* old = head_.next_;
    head_.next_ = old->next_;
    delete old;
    --size_;
}

void ForwardList::Remove(int32_t value) {
    Node* prev = &head_;
    while (prev->next_ != nullptr) {
        if (prev->next_->value_ == value) {
            Node* victim = prev->next_;
            prev->next_ = victim->next_;
            delete victim;
            --size_;
        } else {
            prev = prev->next_;
        }
    }
}

void ForwardList::Clear() {
    Node* cur = head_.next_;
    while (cur != nullptr) {
        Node* next = cur->next_;
        delete cur;
        cur = next;
    }
    head_.next_ = nullptr;
    size_ = 0;
}

// ---------------- lookup / output ----------------

bool ForwardList::FindByValue(int32_t value) {
    for (Node* cur = head_.next_; cur != nullptr; cur = cur->next_) {
        if (cur->value_ == value) {
            return true;
        }
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    for (Node* cur = head_.next_; cur != nullptr; cur = cur->next_) {
        if (cur != head_.next_) {
            out << ' ';
        }
        out << cur->value_;
    }
}

int32_t ForwardList::Front() const {
    if (head_.next_ == nullptr) {
        throw std::out_of_range("Front: list is empty");
    }
    return head_.next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}

// ---------------- splice ----------------

void ForwardList::MoveRangeAfter(Node* pos, Node* first, Node* last, size_t count,
                                 ForwardList& other) {
    if (count == 0) {
        return;
    }
    // [first->next_, range_tail] is the chain being moved
    Node* range_head = first->next_;
    Node* range_tail = range_head;
    for (size_t i = 1; i < count; ++i) {
        range_tail = range_tail->next_;
    }

    first->next_ = last;             // cut the chain out of `other`
    range_tail->next_ = pos->next_;  // and hook it in after `pos`
    pos->next_ = range_head;

    if (this != &other) {
        other.size_ -= count;
        size_ += count;
    }
}

// (1): moves all elements of `other` after `pos`
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (&other == this) {
        return;
    }
    SpliceAfter(pos, other, other.cbefore_begin(), other.cend());
}

// (3): moves the element following `it` after `pos`
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* moved = it.position_->next_;
    // nothing to move, or the element would stay where it is
    if (moved == nullptr || pos.position_ == it.position_ || pos.position_ == moved) {
        return;
    }
    MoveRangeAfter(pos.position_, it.position_, moved->next_, 1, other);
}

// (5): moves elements of the open range (first, last) after `pos`
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
                              ConstIterator last) {
    size_t count = 0;
    for (Node* cur = first.position_->next_; cur != last.position_; cur = cur->next_) {
        ++count;
    }
    MoveRangeAfter(pos.position_, first.position_, last.position_, count, other);
}
