//
// Created by Qs on 2026/6/22.
//

#ifndef TRACERLIFECYCLEOBSERVER_UNIQUE_PTR_H
#define TRACERLIFECYCLEOBSERVER_UNIQUE_PTR_H
#include <utility>
#include <cstddef>

template <typename T>
class UniquePtr
{
private:
    T* ptr_ = nullptr;

public:
    UniquePtr() = default;
    explicit UniquePtr(T* ptr) : ptr_(ptr){}

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;
    UniquePtr(UniquePtr&& other) noexcept: ptr_(other.ptr_)
    {
        other.ptr_ = nullptr;
    }
    UniquePtr& operator=(UniquePtr&& other) noexcept
    {
        if (this != &other)
        {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }
    T& operator*() const
    {
        return *ptr_;
    }
    T* operator->() const
    {
        return ptr_;
    }
    explicit operator bool() const
    {
        return ptr_ != nullptr;
    }
    T* release()
    {
        T* temp = ptr_;
        ptr_ = nullptr;
        return temp;
    }
    void reset(T* other = nullptr)
    {
        if (ptr_ != other)
        {
            delete ptr_;
            ptr_ = other;
        }
    }
    void swap(UniquePtr& other) noexcept
    {
        T* temp = ptr_;
        ptr_ = other.ptr_;
        other.ptr_ = temp;
    }
    ~UniquePtr()
    {
        delete ptr_;
    }
    T* get() const
    {
        return ptr_;
    }
};


template <typename T>
class UniquePtr<T[]>
{
private:
    T* ptr_ = nullptr;

public:
    UniquePtr() = default;

    explicit UniquePtr(T* ptr) : ptr_(ptr) {}

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    UniquePtr(UniquePtr&& other) noexcept : ptr_(other.ptr_)
    {
        other.ptr_ = nullptr;
    }

    UniquePtr& operator=(UniquePtr&& other) noexcept
    {
        if (this != &other)
        {
            delete[] ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    ~UniquePtr()
    {
        delete[] ptr_;
    }

    T& operator[](std::size_t index) const
    {
        return ptr_[index];
    }

    T* get() const
    {
        return ptr_;
    }

    explicit operator bool() const
    {
        return ptr_ != nullptr;
    }

    T* release()
    {
        T* temp = ptr_;
        ptr_ = nullptr;
        return temp;
    }

    void reset(T* ptr = nullptr)
    {
        if (ptr_ != ptr)
        {
            delete[] ptr_;
            ptr_ = ptr;
        }
    }
    void swap(UniquePtr& other) noexcept
    {
        T* temp = ptr_;
        ptr_ = other.ptr_;
        other.ptr_ = temp;
    }
};
template <typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args)
{
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}
template <typename T>
UniquePtr<T[]> make_unique_array(std::size_t size)
{
    return UniquePtr<T[]>(new T[size]());
}
#endif //TRACERLIFECYCLEOBSERVER_UNIQUE_PTR_H