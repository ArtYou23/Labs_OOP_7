#pragma once
#include <memory_resource>
#include <memory>
#include "fixed_buffer.h"

template<typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        
        template<typename U>
        Node(U&& value, Node* nxt = nullptr) 
            : data(std::forward<U>(value)), next(nxt) {}
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    size_t size_ = 0;
    
    using allocator_type = std::pmr::polymorphic_allocator<Node>;
    allocator_type allocator_;

public:
    class Iterator {
    private:
        Node* current_;
    
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator(Node* node = nullptr) : current_(node) {}
        
        Iterator& operator++() {
            if (current_) current_ = current_->next;
            return *this;
        }
        
        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }
        
        reference operator*() const { return current_->data; }
        pointer operator->() const { return &current_->data; }
        
        bool operator==(const Iterator& other) const { 
            return current_ == other.current_; 
        }
        bool operator!=(const Iterator& other) const { 
            return current_ != other.current_; 
        }
    };

    Queue(std::pmr::memory_resource* mr = std::pmr::get_default_resource()) 
        : allocator_(mr) {}
    
    ~Queue() {
        clear();
    }

    Queue(const Queue& other) = delete;
    Queue& operator=(const Queue& other) = delete;
    
    Queue(Queue&& other) noexcept 
        : head_(other.head_), tail_(other.tail_), size_(other.size_), allocator_(other.allocator_) {
        other.head_ = other.tail_ = nullptr;
        other.size_ = 0;
    }
    
    Queue& operator=(Queue&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            allocator_ = other.allocator_;
            other.head_ = other.tail_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    template<typename U>
    void push(U&& value) {
        Node* new_node = allocator_new_object<Node>(allocator_, std::forward<U>(value));
        
        if (!tail_) {
            head_ = tail_ = new_node;
        } else {
            tail_->next = new_node;
            tail_ = new_node;
        }
        size_++;
    }

    void pop() {
        if (!head_) return;
        
        Node* temp = head_;
        head_ = head_->next;
        if (!head_) tail_ = nullptr;
        
        allocator_delete_object(allocator_, temp);
        size_--;
    }

    T& front() { 
        if (!head_) throw std::runtime_error("Queue is empty");
        return head_->data; 
    }
    
    const T& front() const { 
        if (!head_) throw std::runtime_error("Queue is empty");
        return head_->data; 
    }

    bool empty() const { return head_ == nullptr; }
    size_t size() const { return size_; }

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }

    void clear() {
        while (!empty()) {
            pop();
        }
    }
};