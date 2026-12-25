#pragma once

template<typename T>
struct ControlBlock
{
    T* ptr;
    std::size_t refCount;
    explicit ControlBlock(T* p) : ptr(p), refCount(1) {}
    ~ControlBlock() { delete ptr; }
};

template<typename T>
class Shared_ptr
{
    private:
        T* ptr_;
        ControlBlock<T>* control_;

        void release_control() noexcept
        {
            if (control_ && --control_->refCount == 0) {
                delete control_;
            }
            control_ = nullptr;
            ptr_ = nullptr;
        }
    public:
        Shared_ptr() noexcept : ptr_(nullptr), control_(nullptr) {}
        explicit Shared_ptr(T* init_ptr):
            ptr_(init_ptr){
                if(init_ptr){
                    control_ = new ControlBlock<T>(init_ptr);
                }
                else{
                    control_ = nullptr;
                }
            }

        Shared_ptr(const Shared_ptr& other): 
            ptr_(other.ptr_), control_(other.control_){
            ++(control_->refCount);
        }

        Shared_ptr(Shared_ptr&& other) noexcept:
            ptr_(other.ptr_), control_(other.control_){
            other.ptr_ = nullptr;
            other.control_ = nullptr;
        }

        Shared_ptr& operator=(const Shared_ptr& other) noexcept{
            if (this != &other) {
                release_control();
                ptr_ = other.ptr_;
                control_ = other.control_;
                ++control_->refCount;
            }
            return *this;
        }
        Shared_ptr& operator=(Shared_ptr&& other) noexcept{
            if (this != &other) {
                release_control();
                ptr_ = other.ptr_;
                control_ = other.control_;
                other.ptr_ = nullptr;
                other.control_ = nullptr;
            }
            return *this;
        }

        ~Shared_ptr() { release_control(); }

        std::size_t use_count() const
        {
            return control_ ? control_->refCount : 0;
        }

        void reset() { release_control(); }
        void reset(T* newptr)
        {
            release_control();
            ptr_ = newptr;
            if(newptr){
                control_ = new ControlBlock<T>(newptr);
            }
            else{
                control_ = nullptr;
            }
        }

        void swap(Shared_ptr& other) noexcept
        {
            std::swap(ptr_, other.ptr_);
            std::swap(control_, other.control_);
        }

        T& operator*()  const { return *ptr_; }
        T* operator->() const { return ptr_; }
        T* get() const { return ptr_; }

        explicit operator bool() const { return ptr_ != nullptr; }
};