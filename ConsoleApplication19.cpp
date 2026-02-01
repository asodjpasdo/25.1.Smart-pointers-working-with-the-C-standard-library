#include <iostream>

template<typename T>
class MyUniquePtr {
private:
    T* ptr;

public:
    explicit MyUniquePtr(T* p = nullptr) : ptr(p) {}

    MyUniquePtr(const MyUniquePtr&) = delete;
    MyUniquePtr& operator=(const MyUniquePtr&) = delete;

    MyUniquePtr(MyUniquePtr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    MyUniquePtr& operator=(MyUniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    ~MyUniquePtr() {
        delete ptr;
    }

    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    T* get() const { return ptr; }

    T* release() {
        T* temp = ptr;
        ptr = nullptr;
        return temp;
    }
};


template<typename T>
class MySharedPtr {
private:
    T* ptr;
    size_t* refCount;

    void release() {
        if (refCount) {
            (*refCount)--;
            if (*refCount == 0) {
                delete ptr;
                delete refCount;
            }
        }
    }

public:
    explicit MySharedPtr(T* p = nullptr)
        : ptr(p), refCount(p ? new size_t(1) : nullptr) {
    }

    MySharedPtr(const MySharedPtr& other)
        : ptr(other.ptr), refCount(other.refCount) {
        if (refCount) {
            (*refCount)++;
        }
    }

    MySharedPtr& operator=(const MySharedPtr& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            refCount = other.refCount;
            if (refCount) {
                (*refCount)++;
            }
        }
        return *this;
    }

    ~MySharedPtr() {
        release();
    }

    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }

    size_t use_count() const {
        return refCount ? *refCount : 0;
    }
};

struct Test {
    int value;
    Test(int v) : value(v) {
        std::cout << "Test active\n";
    }
    ~Test() {
        std::cout << "Test not active\n";
    }
};

int main() {

    std::cout << "MyUniquePtr test\n";
    {
        MyUniquePtr<Test> uptr(new Test(10));
        std::cout << uptr->value << "\n";

        MyUniquePtr<Test> uptr2 = std::move(uptr);
        if (uptr.get() == nullptr) {
            std::cout << "uptr now is nullptr\n";
        }
    }

    std::cout << "\nMySharedPtr test\n";
    {
        MySharedPtr<Test> sp1(new Test(20));
        std::cout << "ref count: " << sp1.use_count() << "\n";

        {
            MySharedPtr<Test> sp2 = sp1;
            std::cout << "ref count: " << sp1.use_count() << "\n";
        }

        std::cout << "ref count after exit: "
            << sp1.use_count() << "\n";
    }
}
