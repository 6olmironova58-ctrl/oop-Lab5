#include <memory_resource>
#include <stdexcept>
#include <iterator>

template<typename T>
class Stack;

template<typename T>
class StackIterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    StackIterator(typename Stack<T>::Node* node = nullptr) : current(node) {}

    reference operator*() const {
        return current->data;
    }

    pointer operator->() const {
        return &current->data;
    }

    StackIterator& operator++() {
        current = current->next;
        return *this;
    }

    StackIterator operator++(int) {
        StackIterator temp = *this;
        (*this)++;
        return temp;
    }

    bool operator==(const StackIterator& other) const {
        return current == other.current;
    }

    bool operator!=(const StackIterator& other) const {
        return !(*this == other);
    }

private:
    using Node = typename Stack<typename std::remove_const<T>::type>::Node;
    Node* current;
};


template<typename T>
class Stack {
public:
    friend class StackIterator<T>;
    friend class StackIterator<const T>;

    using iterator = StackIterator<T>;
    using const_iterator = StackIterator<const T>;

    explicit Stack(std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        :allocator(mr) {}

    Stack(const Stack& other) : allocator(other.allocator) {
        if (!other.empty()) {
            Stack temp(allocator.resource());
            const Node* current = other.top_node;
            
            while (current) {
                temp.push(current->data);
                current = current->next;
            }

            while (!temp.empty()) {
                push(temp.top());
                temp.pop();
            }
        }
    }

    ~Stack() {
        while (top_node){
            Node* old_top = top_node;
            top_node = top_node->next;
            old_top->~Node();
            allocator.deallocate(old_top, 1);
        }
    }

    void push(const T& value) {
        Node* new_node = allocator.allocate(1);
        ::new(new_node) Node{value, top_node};
        top_node = new_node;
        size_count++;
    }

    void pop() {
        if (empty())
            throw std::out_of_range("Stack is empty");
        Node* old_top = top_node;
        top_node = top_node->next;
        old_top->~Node();
        allocator.deallocate(old_top, 1);
        size_count--;
    }

    T& top() {
        if (empty())
            throw std::out_of_range("Stack is empty");
        return top_node->data;
    }

    const T& top() const {
        if (empty())
            throw std::out_of_range("Stack is empty");
        return top_node->data;
    }

    bool empty() const {
        return top_node == nullptr;
    }

    size_t size() const {
        return size_count;
    }

    iterator begin() {
        return iterator(top_node);
    }

    iterator end() {
        return iterator(nullptr);
    }

    const_iterator begin() const {
        return const_iterator(top_node);
    }

    const_iterator end() const {
        return const_iterator(nullptr);
    }

private:
    struct Node {
        T data;
        Node* next;
    };

    Node* top_node = nullptr;
    size_t size_count = 0;
    std::pmr::polymorphic_allocator<Node> allocator;
};

