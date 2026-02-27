#pragma once

#include <utility>
#include <cstddef>

// A simple smart pointer implementation
// Not copyable, but movable

template<typename T>
class SmartPtr {
    T* ptr;
public:
    // Constructor from raw pointer
    explicit SmartPtr(T* p = nullptr) noexcept : ptr(p) {}

    // Destructor
    ~SmartPtr() { delete ptr; }

    // Delete copy constructor and copy assignment
    SmartPtr(const SmartPtr&) = delete;
    SmartPtr& operator=(const SmartPtr&) = delete;

    // Move constructor
    SmartPtr(SmartPtr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    // Move assignment
    SmartPtr& operator=(SmartPtr&& other) noexcept {
        if (this != &other) {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    // Dereference operator
    T& operator*() const {
        return *ptr;
    }

    // Arrow operator
    T* operator->() const {
        return ptr;
    }

    // Get raw pointer
    T* get() const noexcept {
        return ptr;
    }

    // Bool conversion
    explicit operator bool() const noexcept {
        return ptr != nullptr;
    }
};
