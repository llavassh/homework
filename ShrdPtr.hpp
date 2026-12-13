
#ifndef SHRD_PTR_HPP
#define SHRD_PTR_HPP

#include "UnqPtr.hpp"
#include <cstddef>
#include <type_traits>
#include <utility>

template <typename T>
class ShrdPtr {
private:
    template <typename>
    friend class ShrdPtr;

    UnqPtrBase *owner;
    size_t *count;

    void Release() {
        if (owner != nullptr) {
            (*count)--;

            if (*count == 0) {
                delete owner;
                delete count;
            }

            owner = nullptr;
            count = nullptr;
        }
    }

public:
    ShrdPtr() : owner(nullptr), count(nullptr) {}

    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    ShrdPtr(UnqPtr<U>&& source) : owner(nullptr), count(nullptr) {
        if (source.ptr == nullptr)
            return;

        count = new size_t(1);
        owner = new UnqPtr<U>(std::move(source));
    }

    ShrdPtr(const ShrdPtr<T>& other) : owner(other.owner), count(other.count) {
        if (owner != nullptr)
            (*count)++;
    }

    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    ShrdPtr(const ShrdPtr<U>& other) : owner(other.owner), count(other.count) {
        if (owner != nullptr)
            (*count)++;
    }

    ShrdPtr(ShrdPtr<T>&& other) noexcept : owner(other.owner), count(other.count) {
        other.owner = nullptr;
        other.count = nullptr;
    }

    ~ShrdPtr() {
        Release();
    }

    ShrdPtr<T>& operator=(const ShrdPtr<T>& other) {
        if (this != &other) {
            Release();

            owner = other.owner;
            count = other.count;

            if (owner != nullptr)
                (*count)++;
        }

        return *this;
    }

    ShrdPtr<T>& operator=(ShrdPtr<T>&& other) noexcept {
        if (this != &other) {
            Release();

            owner = other.owner;
            count = other.count;

            other.owner = nullptr;
            other.count = nullptr;
        }

        return *this;
    }

    const T& operator*() {
        if (owner == nullptr)
            throw NullPointerException("Null pointer");

        return *(static_cast<T*>(owner->Raw()));
    }

    T* operator->() {
        if (owner == nullptr)
            throw NullPointerException("Null pointer");

        return static_cast<T*>(owner->Raw());
    }
};

template <typename T>
class ShrdPtr<T[]> {
private:
    template <typename>
    friend class ShrdPtr;

    UnqPtrBase *owner;
    size_t *count;

    void Release() {
        if (owner != nullptr) {
            (*count)--;

            if (*count == 0) {
                delete owner;
                delete count;
            }

            owner = nullptr;
            count = nullptr;
        }
    }

public:
    ShrdPtr() : owner(nullptr), count(nullptr) {}

    ShrdPtr(UnqPtr<T[]>&& source) : owner(nullptr), count(nullptr) {
        if (source.data == nullptr)
            return;

        count = new size_t(1);
        owner = new UnqPtr<T[]>(std::move(source));    
    }

    ShrdPtr(const ShrdPtr<T[]>& other) : owner(other.owner), count(other.count) {
        if (owner != nullptr)
            (*count)++;
    }

    ShrdPtr(ShrdPtr<T[]>&& other) noexcept : owner(other.owner), count(other.count) {
        other.owner = nullptr;
        other.count = nullptr;
    }

    ~ShrdPtr() {
        Release();
    }

    ShrdPtr<T[]>& operator=(const ShrdPtr<T[]>& other) {
        if (this != &other) {
            Release();

            owner = other.owner;
            count = other.count;

            if (owner != nullptr)
                (*count)++;
        }

        return *this;
    }

    ShrdPtr<T[]>& operator=(ShrdPtr<T[]>&& other) noexcept {
        if (this != &other) {
            Release();

            owner = other.owner;
            count = other.count;

            other.owner = nullptr;
            other.count = nullptr;
        }

        return *this;
    }

    T& operator[](size_t index) {
        if (owner == nullptr)
            throw NullPointerException("Null pointer");

        if (index >= owner->GetSize())
            throw IndexOutOfRange(index, owner->GetSize());

        return static_cast<T*>(owner->Raw())[index];
    }
};

#endif
