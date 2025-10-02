
#include <cstddef>
#include <coroutine>
#include <cstdlib>

extern "C" {
    __attribute__((import_name("log")))
    void __log(const char* str);
}

void* operator new(std::size_t size) {
    return std::malloc(size);
}

void operator delete(void* ptr) noexcept {
    std::free(ptr);
}
void operator delete(void* ptr, std::size_t sz) noexcept {
    std::free(ptr);
}

template <typename T>
struct Coroutine;

template <>
struct Coroutine<void>;


template <typename T>
struct Promise;

template <>
struct Promise<void>;

struct Node {
    Node* next = nullptr;
    Node* prev = nullptr;

    // static void append(Node& head, Node& node) {
    //     if (Node& next = head.next) {

    //     }
    //     if (head.next != nullptr) {
    //        node.next = head.next;
    //        head.next->prev = &node; 
    //     }
    //     node.prev = &head;
    //     head.next = &node;
    // }
};

struct PromiseBase {
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept {
        __log("final_suspend");
        return {};
    }
    
    void unhandled_exception() {}

    Node sibling;
    Node child;

    bool ready = false;
};


struct HostAwaitableBase {
    constexpr bool await_ready() {
        return this->ready;
    }
    
    template <typename V>
    void await_suspend(std::coroutine_handle<Promise<V>>);

    void await_resume() {}

    bool ready = false;
    
    PromiseBase* children = nullptr;

    unsigned char payload[];
};

template <typename T>
struct Coroutine : std::coroutine_handle<Promise<T>> {
    using promise_type = ::Promise<T>;

    bool await_ready(); 
    
    template<typename V>
    void await_suspend(std::coroutine_handle<Promise<V>>);
    T await_resume();
};

template <>
struct Coroutine<void> : std::coroutine_handle<Promise<void>> {
    using promise_type = ::Promise<void>;

    bool await_ready();

    template<typename V>
    void await_suspend(std::coroutine_handle<Promise<V>>);
    void await_resume();
};

template <typename T>
struct Promise : PromiseBase {
    Coroutine<T> get_return_object();
    void return_value(T value);
    void yield_value(bool value) {}

    T value;
};

template <typename V>
void HostAwaitableBase::await_suspend(std::coroutine_handle<Promise<V>> handle) {
    
}

template <>
struct Promise<void> : PromiseBase {    
    Coroutine<void> get_return_object();
    void return_void();
};

template <typename T>
T Coroutine<T>::await_resume() {
    Promise<T>& p = this->promise();
    return p.value;
}

void Coroutine<void>::await_resume() { }

void await_suspend(PromiseBase& parent, PromiseBase& child) {
    if (parent.child.next != nullptr) {
        child.sibling.next = parent.child.next;
        parent.child.next->prev = &child.sibling;
    }
    child.sibling.prev = &parent.child;
    parent.child.next = &child.sibling;
}

template <typename T>
template <typename V>
void Coroutine<T>::await_suspend(std::coroutine_handle<Promise<V>> handle) {
    Promise<T>& parent = this->promise();
    Promise<V>& child = handle->promise();
    
    ::await_suspend(this->promise(), handle.promise());
}

template <typename V>
void Coroutine<void>::await_suspend(std::coroutine_handle<Promise<V>> handle) {
    ::await_suspend(this->promise(), handle.promise());
}

template <typename T>
void Promise<T>::return_value(T value) {
    this->value = value;
    this->ready = true;
}

void Promise<void>::return_void() {
    this->ready = true;
}

template <typename T>
Coroutine<T> Promise<T>::get_return_object() {
    return { Coroutine<T>::from_promise(*this) };
}

Coroutine<void> Promise<void>::get_return_object() {
    return { Coroutine<void>::from_promise(*this) };
}

template <typename T>
bool Coroutine<T>::await_ready() {
    Promise<T>& p = this->promise();
    return p.ready;
}

bool Coroutine<void>::await_ready() {
    Promise<void>& p = this->promise();
    return p.ready;
}

Coroutine<int> main() {
    __log("step 1");
    // auto bar = co_await foo();
    co_await std::suspend_always {};
    __log("step 2");
    co_await std::suspend_always {};
    __log("step 3");
    co_return 0;
}


__attribute__((export_name("entry")))
void entry() {
    
    auto p = main();

    while (!p.done()) {
        __log("tick");
        p.resume();
    }
}