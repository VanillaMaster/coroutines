#include <cstddef>
#include <type_traits>

struct ref_countable;

template<typename T>
concept refcountable = std::is_base_of_v<ref_countable, T>;

template<refcountable T>
struct ref_counted;

struct ref_countable {
    private:
    std::size_t refs = 1;
    void add_ref() {
        this->refs++;
    }
    void release() {
        if (--this->refs == 0) delete this;
    }
    template<refcountable T>
    friend struct ref_counted;
};

template<refcountable T>
struct ref_counted {
    ref_counted(T& countable) : countable(countable) {};
    ref_counted(const ref_counted<T>& handle) {
        this->countable = handle.countable;
        this->countable.add_ref();
    }
    ~ref_counted() {
        this->countable.release();
    }
    constexpr T* operator->() const {
        return &this->countable;
    }
private:
    T& countable;
};

struct context : ref_countable {
    int member = 0;
};

struct handle {
    ref_counted<context> ctx;

    handle() : ctx(*(new context())) {
        this->ctx->member = 42;
    }
};