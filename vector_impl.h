#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <utility>

template <typename T>
class Vector {
   public:
    struct iterator {
        iterator() : ptr(nullptr) {}

        explicit iterator(T* p) : ptr(p) {}

        T& operator*() const { return *ptr; }

        T* operator->() const { return ptr; }

        iterator& operator++() {
            ++ptr;
            return *this;
        }
        iterator operator++(int) {
            iterator tmp = *this;
            ++ptr;
            return tmp;
        }

        iterator& operator--() {
            --ptr;
            return *this;
        }
        iterator operator--(int) {
            iterator tmp = *this;
            --ptr;
            return tmp;
        }

        iterator operator+(std::ptrdiff_t n) const { return iterator(ptr + n); }
        iterator operator-(std::ptrdiff_t n) const { return iterator(ptr - n); }

        std::ptrdiff_t operator-(const iterator& other) const { return ptr - other.ptr; }

        iterator& operator+=(std::ptrdiff_t n) {
            ptr += n;
            return *this;
        }
        iterator& operator-=(std::ptrdiff_t n) {
            ptr -= n;
            return *this;
        }

        T& operator[](std::ptrdiff_t n) const { return ptr[n]; }

        bool operator==(const iterator& other) const { return ptr == other.ptr; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        bool operator<(const iterator& other) const { return ptr < other.ptr; }
        bool operator>(const iterator& other) const { return ptr > other.ptr; }
        bool operator<=(const iterator& other) const { return ptr <= other.ptr; }
        bool operator>=(const iterator& other) const { return ptr >= other.ptr; }

        T* ptr;
    };

    struct const_iterator {
        const_iterator() : ptr(nullptr) {}
        explicit const_iterator(const T* p) : ptr(p) {}

        const T& operator*() const { return *ptr; }
        const T* operator->() const { return ptr; }

        const_iterator& operator++() {
            ++ptr;
            return *this;
        }
        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++ptr;
            return tmp;
        }

        const_iterator& operator--() {
            --ptr;
            return *this;
        }
        const_iterator operator--(int) {
            const_iterator tmp = *this;
            --ptr;
            return tmp;
        }

        const_iterator operator+(std::ptrdiff_t n) const { return const_iterator(ptr + n); }
        const_iterator operator-(std::ptrdiff_t n) const { return const_iterator(ptr - n); }

        std::ptrdiff_t operator-(const const_iterator& other) const { return ptr - other.ptr; }

        const_iterator& operator+=(std::ptrdiff_t n) {
            ptr += n;
            return *this;
        }
        const_iterator& operator-=(std::ptrdiff_t n) {
            ptr -= n;
            return *this;
        }

        const T& operator[](std::ptrdiff_t n) const { return ptr[n]; }

        bool operator==(const const_iterator& other) const { return ptr == other.ptr; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
        bool operator<(const const_iterator& other) const { return ptr < other.ptr; }
        bool operator>(const const_iterator& other) const { return ptr > other.ptr; }
        bool operator<=(const const_iterator& other) const { return ptr <= other.ptr; }
        bool operator>=(const const_iterator& other) const { return ptr >= other.ptr; }

        const T* ptr;
    };

    Vector() noexcept;
    explicit Vector(size_t n);
    Vector(size_t n, const T& def);
    Vector(const Vector& other);
    Vector(Vector&& other) noexcept;
    ~Vector() noexcept;

    Vector& operator=(const Vector& other);
    Vector& operator=(Vector&& other) noexcept;

    T& operator[](size_t idx);
    const T& operator[](size_t idx) const;

    T& at(size_t idx);
    const T& at(size_t idx) const;

    T& front();
    const T& front() const;

    T& back();
    const T& back() const;

    T* data() noexcept;
    const T* data() const noexcept;

    iterator begin() noexcept;
    iterator end() noexcept;
    const_iterator begin() const noexcept;
    const_iterator end() const noexcept;
    const_iterator cbegin() const noexcept;
    const_iterator cend() const noexcept;

    bool empty() const noexcept;
    size_t size() const noexcept;
    size_t capacity() const noexcept;

    void reserve(size_t new_cap);
    void shrink_to_fit();

    void clear() noexcept;
    void resize(size_t n);

    void push_back(const T& val);
    void push_back(T&& val);
    template <typename... Args>
    void emplace_back(Args&&... args);

    void pop_back();

    void swap(Vector& other) noexcept;

   private:
    T* data_;
    size_t size_;
    size_t capacity_;

    void destroy_range(size_t first, size_t last) noexcept;
    void reallocate_and_move(size_t new_capacity);
};

template <typename T>
Vector<T>::Vector() noexcept : data_(nullptr), size_(0), capacity_(0) {}

template <typename T>
Vector<T>::Vector(size_t n) : data_(nullptr), size_(0), capacity_(0) {
    if (n > 0) {
        data_ = static_cast<T*>(::operator new(n * sizeof(T)));
        size_t i = 0;
        try {
            for (; i < n; ++i) {
                new (static_cast<void*>(data_ + i)) T();
            }
        } catch (...) {
            for (size_t j = 0; j < i; ++j) {
                data_[j].~T();
            }
            ::operator delete(static_cast<void*>(data_));
            throw;
        }
        size_ = n;
        capacity_ = n;
    }
}

template <typename T>
Vector<T>::Vector(size_t n, const T& def) : data_(nullptr), size_(0), capacity_(0) {
    if (n > 0) {
        data_ = static_cast<T*>(::operator new(n * sizeof(T)));
        size_t i = 0;
        try {
            for (; i < n; ++i) {
                new (static_cast<void*>(data_ + i)) T(def);
            }
        } catch (...) {
            for (size_t j = 0; j < i; ++j) {
                data_[j].~T();
            }
            ::operator delete(static_cast<void*>(data_));
            throw;
        }
        size_ = n;
        capacity_ = n;
    }
}

template <typename T>
Vector<T>::Vector(const Vector& other) : data_(nullptr), size_(0), capacity_(0) {
    if (other.size_ > 0) {
        data_ = static_cast<T*>(::operator new(other.size_ * sizeof(T)));
        size_t i = 0;
        try {
            for (; i < other.size_; ++i) {
                new (static_cast<void*>(data_ + i)) T(other.data_[i]);
            }
        } catch (...) {
            for (size_t j = 0; j < i; ++j) {
                data_[j].~T();
            }
            ::operator delete(static_cast<void*>(data_));
            throw;
        }
        size_ = other.size_;
        capacity_ = other.size_;
    }
}

template <typename T>
Vector<T>::Vector(Vector&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template <typename T>
Vector<T>::~Vector() noexcept {
    destroy_range(0, size_);
    if (data_) {
        ::operator delete(static_cast<void*>(data_));
        data_ = nullptr;
    }
    size_ = 0;
    capacity_ = 0;
}

template <typename T>
Vector<T>& Vector<T>::operator=(const Vector& other) {
    if (this != &other) {
        Vector tmp(other);
        swap(tmp);
    }
    return *this;
}

template <typename T>
Vector<T>& Vector<T>::operator=(Vector&& other) noexcept {
    if (this != &other) {
        destroy_range(0, size_);
        if (data_) {
            ::operator delete(static_cast<void*>(data_));
        }
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

template <typename T>
T& Vector<T>::operator[](size_t idx) {
    return data_[idx];
}

template <typename T>
const T& Vector<T>::operator[](size_t idx) const {
    return data_[idx];
}

template <typename T>
T& Vector<T>::at(size_t idx) {
    if (idx >= size_) {
        throw std::out_of_range("IOR");
    }
    return data_[idx];
}

template <typename T>
const T& Vector<T>::at(size_t idx) const {
    if (idx >= size_) {
        throw std::out_of_range("IOR");
    }
    return data_[idx];
}

template <typename T>
T& Vector<T>::front() {
    return at(0);
}

template <typename T>
const T& Vector<T>::front() const {
    return at(0);
}

template <typename T>
T& Vector<T>::back() {
    return at(size_ - 1);
}

template <typename T>
const T& Vector<T>::back() const {
    return at(size_ - 1);
}

template <typename T>
T* Vector<T>::data() noexcept {
    return data_;
}

template <typename T>
const T* Vector<T>::data() const noexcept {
    return data_;
}

template <typename T>
typename Vector<T>::iterator Vector<T>::begin() noexcept {
    return iterator(data_);
}

template <typename T>
typename Vector<T>::iterator Vector<T>::end() noexcept {
    return iterator(data_ + size_);
}

template <typename T>
typename Vector<T>::const_iterator Vector<T>::begin() const noexcept {
    return const_iterator(data_);
}

template <typename T>
typename Vector<T>::const_iterator Vector<T>::end() const noexcept {
    return const_iterator(data_ + size_);
}

template <typename T>
typename Vector<T>::const_iterator Vector<T>::cbegin() const noexcept {
    return const_iterator(data_);
}

template <typename T>
typename Vector<T>::const_iterator Vector<T>::cend() const noexcept {
    return const_iterator(data_ + size_);
}

template <typename T>
bool Vector<T>::empty() const noexcept {
    return size_ == 0;
}

template <typename T>
size_t Vector<T>::size() const noexcept {
    return size_;
}

template <typename T>
size_t Vector<T>::capacity() const noexcept {
    return capacity_;
}

template <typename T>
void Vector<T>::reserve(size_t new_cap) {
    if (new_cap <= capacity_) {
        return;
    }
    reallocate_and_move(new_cap);
}

template <typename T>
void Vector<T>::shrink_to_fit() {
    if (capacity_ > size_) {
        if (size_ == 0) {
            if (data_) {
                ::operator delete(static_cast<void*>(data_));
                data_ = nullptr;
            }
            capacity_ = 0;
        } else {
            reallocate_and_move(size_);
        }
    }
}

template <typename T>
void Vector<T>::clear() noexcept {
    destroy_range(0, size_);
    if (data_) {
        ::operator delete(static_cast<void*>(data_));
        data_ = nullptr;
    }
    size_ = 0;
    capacity_ = 0;
}

template <typename T>
void Vector<T>::resize(size_t n) {
    if (n < size_) {
        destroy_range(n, size_);
        size_ = n;
    } else if (n > size_) {
        if (n > capacity_) {
            size_t new_cap = std::max(n, capacity_ == 0 ? static_cast<size_t>(1) : capacity_ * 2);
            reallocate_and_move(new_cap);
        }
        for (size_t i = size_; i < n; ++i) {
            new (static_cast<void*>(data_ + i)) T();
        }
        size_ = n;
    }
}

template <typename T>
void Vector<T>::push_back(const T& val) {
    if (size_ == capacity_) {
        size_t new_cap = capacity_ == 0 ? 1 : capacity_ * 2;
        reallocate_and_move(new_cap);
    }
    new (static_cast<void*>(data_ + size_)) T(val);
    ++size_;
}

template <typename T>
void Vector<T>::push_back(T&& val) {
    if (size_ == capacity_) {
        size_t new_cap = capacity_ == 0 ? 1 : capacity_ * 2;
        reallocate_and_move(new_cap);
    }
    new (static_cast<void*>(data_ + size_)) T(std::move(val));
    ++size_;
}

template <typename T>
template <typename... Args>
void Vector<T>::emplace_back(Args&&... args) {
    if (size_ == capacity_) {
        size_t new_cap = capacity_ == 0 ? 1 : capacity_ * 2;
        reallocate_and_move(new_cap);
    }
    new (static_cast<void*>(data_ + size_)) T(std::forward<Args>(args)...);
    ++size_;
}

template <typename T>
void Vector<T>::pop_back() {
    if (size_ > 0) {
        data_[size_ - 1].~T();
        --size_;
    }
}

template <typename T>
void Vector<T>::swap(Vector& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

template <typename T>
void Vector<T>::destroy_range(size_t first, size_t last) noexcept {
    for (size_t i = first; i < last; ++i) {
        data_[i].~T();
    }
}

template <typename T>
void Vector<T>::reallocate_and_move(size_t new_capacity) {
    T* new_data = static_cast<T*>(::operator new(new_capacity * sizeof(T)));
    size_t i = 0;
    try {
        for (; i < size_; ++i)
            new (static_cast<void*>(new_data + i)) T(std::move_if_noexcept(data_[i]));
    } catch (...) {
        for (size_t j = 0; j < i; ++j)
            new_data[j].~T();
        ::operator delete(static_cast<void*>(new_data));
        throw;
    }
    destroy_range(0, size_);
    if (data_) {
        ::operator delete(static_cast<void*>(data_));
    }
    data_ = new_data;
    capacity_ = new_capacity;
}