#pragma once

#include <atomic>
#include <cassert>
#include <cstddef>
#include <utility>

namespace nanostack {

// 1. Base class for any object managed by intrusive_ptr (e.g., StorageImpl, TensorImpl)
class IntrusivePtrTarget {
public:
    IntrusivePtrTarget() noexcept = default;

    // Copying/moving the target object itself must NOT copy/move its refcount
    IntrusivePtrTarget(const IntrusivePtrTarget&) noexcept {}
    IntrusivePtrTarget& operator=(const IntrusivePtrTarget&) noexcept { return *this; }
    IntrusivePtrTarget(IntrusivePtrTarget&&) noexcept {}
    IntrusivePtrTarget& operator=(IntrusivePtrTarget&&) noexcept { return *this; }

    virtual ~IntrusivePtrTarget() = default;

    uint32_t use_count() const noexcept {
        return refcount_.load(std::memory_order_acquire);
    }

private:
    mutable std::atomic<uint32_t> refcount_{0};

    template <typename T>
    friend class intrusive_ptr;
};

// 2. Smart pointer that manipulates the refcount stored inside T
template <typename T>
class intrusive_ptr {
    static_assert(std::is_base_of_v<IntrusivePtrTarget, T>,
                  "T must inherit from IntrusivePtrTarget");

public:
    // Default constructor (null)
    constexpr intrusive_ptr() noexcept : ptr_(nullptr) {}
    constexpr intrusive_ptr(std::nullptr_t) noexcept : ptr_(nullptr) {}

    // Construct from raw pointer and increment refcount
    explicit intrusive_ptr(T* ptr, bool increase_ref = true) noexcept : ptr_(ptr) {
        if (ptr_ && increase_ref) {
            retain();
        }
    }

    // Copy constructor: increments refcount
    intrusive_ptr(const intrusive_ptr& other) noexcept : ptr_(other.ptr_) {
        if (ptr_) {
            retain();
        }
    }

    // Upcast copy constructor (e.g., intrusive_ptr<Derived> -> intrusive_ptr<Base>)
    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    intrusive_ptr(const intrusive_ptr<U>& other) noexcept : ptr_(other.get()) {
        if (ptr_) {
            retain();
        }
    }

    // Move constructor: steals pointer, zero atomic overhead!
    intrusive_ptr(intrusive_ptr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    // Destructor: decrements refcount, deletes if 0
    ~intrusive_ptr() {
        release();
    }

    // Copy assignment (copy-and-swap idiom handles self-assignment safely)
    intrusive_ptr& operator=(const intrusive_ptr& other) noexcept {
        if (this != &other) {
            intrusive_ptr(other).swap(*this);
        }
        return *this;
    }

    // Move assignment
    intrusive_ptr& operator=(intrusive_ptr&& other) noexcept {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    // Observers
    T* get() const noexcept { return ptr_; }
    T& operator*() const noexcept { assert(ptr_); return *ptr_; }
    T* operator->() const noexcept { assert(ptr_); return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

    uint32_t use_count() const noexcept {
        return ptr_ ? ptr_->use_count() : 0;
    }

    bool unique() const noexcept {
        return use_count() == 1;
    }

    void reset() noexcept {
        release();
        ptr_ = nullptr;
    }

    void swap(intrusive_ptr& other) noexcept {
        std::swap(ptr_, other.ptr_);
    }

    // --- FFI / Python / JIT Boundary Helpers (The Killer Feature) ---

    // Releases ownership WITHOUT decrementing refcount (e.g., handing raw ptr to C/JIT)
    T* release_ownership() noexcept {
        T* tmp = ptr_;
        ptr_ = nullptr;
        return tmp;
    }

    // Reclaims a raw pointer that already had its refcount incremented
    static intrusive_ptr reclaim(T* raw_ptr) noexcept {
        return intrusive_ptr(raw_ptr, /*increase_ref=*/false);
    }

private:
    void retain() noexcept {
        ptr_->refcount_.fetch_add(1, std::memory_order_relaxed);
    }

    void release() noexcept {
        // acq_rel ensures all memory writes to *ptr_ on other threads are visible before delete
        if (ptr_ && ptr_->refcount_.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            delete ptr_;
        }
    }

    T* ptr_;
};

// 3. Factory helper (just like std::make_shared / c10::make_intrusive)
template <typename T, typename... Args>
intrusive_ptr<T> make_intrusive(Args&&... args) {
    return intrusive_ptr<T>(new T(std::forward<Args>(args)...), /*increase_ref=*/true);
}

template <typename T>
bool operator==(const intrusive_ptr<T>& a, const intrusive_ptr<T>& b) noexcept {
    return a.get() == b.get();
}

template <typename T>
bool operator!=(const intrusive_ptr<T>& a, const intrusive_ptr<T>& b) noexcept {
    return a.get() != b.get();
}

} // namespace nanostack
