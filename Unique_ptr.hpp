#pragma once
#include <memory>

template<typename D, typename T>
concept DeleterFor = std::invocable<D&, T*> && std::copyable<D>;

template<
    typename T,
    DeleterFor<T> Deleter = std::default_delete<T>
>
class Unique_ptr{
    private:
        T* ptr_;
        Deleter deleter_;
    public:
        Unique_ptr() : ptr_(nullptr), deleter_() {}

        explicit Unique_ptr(T* init_ptr) : ptr_(init_ptr), deleter_() {}
        explicit Unique_ptr(T* init_ptr, Deleter init_deleter) :
                    ptr_(init_ptr), deleter_(std::move(init_deleter)) {}

        Unique_ptr(const Unique_ptr&) = delete;
        Unique_ptr& operator=(const Unique_ptr&) = delete;

        Unique_ptr(Unique_ptr&& other) noexcept : ptr_(other.ptr_),
        deleter_(std::move(other.deleter_)){
            other.ptr_ = nullptr;
        }

        Unique_ptr& operator=(Unique_ptr&& other) noexcept{
            if(this != &other)
            {
                if(ptr_) deleter_(ptr_);
                ptr_ = other.ptr_;
                deleter_ = std::move(other.deleter_);
                other.ptr_ = nullptr;
            }
            return *this;
        }

        ~Unique_ptr(){
            if(ptr_) deleter_(ptr_);
        }

        T* get() const { return ptr_; }

        T* release(){
            T* temp = ptr_;
            ptr_ = nullptr;
            return temp;
        }

        void reset(T* newptr = nullptr) noexcept
        {
            T* temp = ptr_;
            ptr_ = newptr;
            if(temp) deleter_(temp);
        }

        void swap(Unique_ptr& other) noexcept
        {
            T* temp = ptr_;
            Deleter temp_deleter = deleter_;
            ptr_ = other.ptr_;
            deleter_ = std::move(other.deleter_);
            other.deleter_ = temp_deleter;
            other.ptr_ = temp;
        }

        T& operator*() const { return *ptr_; }
        T* operator->() const { return ptr_; }

        explicit operator bool() const { return ptr_ != nullptr; }
};
