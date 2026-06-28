//
// Created by Qs on 2026/6/23.
//

#ifndef TRACERLIFECYCLEOBSERVER_SHARED_PTR_H
#define TRACERLIFECYCLEOBSERVER_SHARED_PTR_H
#include <cstddef>
template <typename T>
class SharedPtr
{
private:
    T* ptr_ = nullptr;
    std::size_t* count_ = nullptr;
    void release_current()
    {
        if (count_)
        {
            --(*count_);
            if (*count_ == 0)
            {
                delete ptr_;
                delete count_;
            }

            ptr_ = nullptr;
            count_ = nullptr;
        }
    }
public:
    SharedPtr() = default;

    explicit SharedPtr(T* ptr):ptr_(ptr)
    {
        if (ptr_)
            count_ = new std::size_t(1);
    }
    SharedPtr(const SharedPtr& other)
    {
        ptr_ = other.ptr_;
        count_ = other.count_;
        if (count_)
            ++(*count_);
    }
    ~SharedPtr()
    {
        release_current();
    }
    SharedPtr& operator=(const SharedPtr& other)
    {
        if (this != &other)
        {
            release_current();
            ptr_ = other.ptr_;
            count_ = other.count_;
            if (count_)
                ++(*count_);
        }
        return *this;
    }
    SharedPtr(SharedPtr&& other) noexcept :ptr_(other.ptr_),count_(other.count_)
    {
        other.ptr_ = nullptr;
        other.count_ = nullptr;
    }
    SharedPtr& operator=(SharedPtr&& other) noexcept
    {
        if (this != &other)
        {
            release_current();
            ptr_ = other.ptr_;
            count_ = other.count_;
            other.ptr_ = nullptr;
            other.count_ = nullptr;
        }
        return *this;
    }
    T* get() const
    {
        return ptr_;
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

    std::size_t use_count() const
    {
        return count_ ? *count_ : 0;
    }
    void reset(T* ptr = nullptr)
    {
        release_current();

        ptr_ = ptr;
        if (ptr_)
            count_ = new std::size_t(1);
    }
};

#endif //TRACERLIFECYCLEOBSERVER_SHARED_PTR_H