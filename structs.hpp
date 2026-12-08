#pragma once
#include <memory>
#include <optional>
#include <format>
#include <print>

template <typename T>
struct Node{
    T value;
    std::unique_ptr<Node> next;
};

template <typename T>
class Stack{
    private:
        int size = 0;
        std::unique_ptr<Node<T>> top;
    public:
        void push(T value);
        void peek();
        std::optional<T> pop();
        bool empty();
        void clear();
        void show();
        int len();
};

template <typename T>
class LinkedList{
    friend struct std::formatter<LinkedList<T>>;
    private:
        int size = 0;
        std::unique_ptr<Node<T>> first;
        Node<T>* last = nullptr;
    public:
        void append(T value);
        void insert(T value, int pos);
        void show();
        int len();

};

template <typename T>
struct std::formatter<LinkedList<T>> {
    /*
    How the linked list gets formatted when printing
    */

    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(const LinkedList<T>& list, std::format_context& ctx) const {
        auto out = std::format_to(ctx.out(), "[");
        bool firstItem = true;
        for (const Node<T>* cur = list.first.get(); cur; cur = cur->next.get()) {
            if (!firstItem) out = std::format_to(out, " ");
            out = std::format_to(out, "{}", cur->value);
            firstItem = false;
        }
        return std::format_to(out, "]");
    }
};


template <typename T>
void Stack<T>::push(T value){
    /*
    Pushes a value into the stack through LIFO
    Inputs:
        value - item to place into the stack
    */
    auto node = std::make_unique<Node<T>>(std::move(value));
    node->next = std::move(top);
    top = std::move(node);
    size++;
}

template <typename T>
void Stack<T>::peek(){
    /*
    Looks at the top of the stack
    */
    if (!top){
        std::print("Empty Stack\n");
        return; 
    }
    std::print("{}\n", top->value);
}

template <typename T>
std::optional<T> Stack<T>::pop(){
    /*
    Takes out the top item in the stack
    */
    if (!top){
        std::print("Empty Stack\n");
        return std::nullopt; 
    }
    T value = std::move(top->value);
    top = std::move(top->next);
    size--;
    return value;
}

template <typename T>
bool Stack<T>::empty(){
    /*
    Checks whether the stack is empty
    */
    return size==0;
}

template <typename T>
void Stack<T>::clear(){
    /*
    Clears the stack
    */
    while (top) {
        top = std::move(top->next);
    }
    size = 0;
}

template <typename T>
void Stack<T>::show() {
    for (Node<T>* cur = top.get(); cur; cur = cur->next.get()) {
        std::print("{}\n", cur->value);
    }
}

template <typename T>
int Stack<T>::len(){
    /*
    Returns the size of the stack
    */
    return size;
}

template <typename T>
void LinkedList<T>::append(T value) {
    /*
    Adds an item to the end of a list
    Inputs:
        value - the item that is being appended to the list
    */
    auto node = std::make_unique<Node<T>>(value);
    Node<T>* raw = node.get();
    if (!first) {
        first = std::move(node);
    } else {
        last->next = std::move(node);
    }
    last = raw;
    size++;
}

template <typename T>
void LinkedList<T>::insert(T value, int pos){
    /*
    Places an item into a given position
    Inputs:
        value - item that is being inserted
        pos - position (zeroth indexed)
    */
    if (pos < 0 || pos > size) {
        std::print("Boundary Error: position {} out of range\n", pos);
        return;
    }
    if (pos == size) {          
        append(value);          
        return;
    }

    auto node = std::make_unique<Node<T>>(value);
    Node<T>* cur = first.get();
    Node<T>* temp = nullptr;
    if (pos == 0) {
        node->next = std::move(first);
        first = std::move(node);
    }
    else{
        Node<T>* prev = first.get();
        for (int i = 0; i < pos - 1; i++) {
            prev = prev->next.get();
        }
        node->next = std::move(prev->next);
        prev->next = std::move(node); 
    }
    size++;

}

template <typename T>
void LinkedList<T>::show() {
    /*
    Display the contents of the list
    */
    for (Node<T>* cur = first.get(); cur; cur = cur->next.get()) {
        std::print("{} ", cur->value);
    }
}
template <typename T>
int LinkedList<T>::len(){
    return size;
}