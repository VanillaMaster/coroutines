#include "refcounted.hpp"

namespace runtime {

    void ref_countable::add_ref() {
        this->refs++;
    }

    void ref_countable::release() {
        if (--this->refs == 0) delete this;
    }

    template<refcountable T>
    ref_counted<T>::ref_counted(T& countable) : countable(countable) {};

    template<refcountable T>
    ref_counted<T>::ref_counted(const ref_counted<T>& handle) {
        this->countable = handle.countable;
        this->countable.ref_countable::add_ref();
    }

    template<refcountable T>
    ref_counted<T>::~ref_counted() {
        this->countable.ref_countable::release();
    }

    template<refcountable T>
    constexpr T* ref_counted<T>::operator->() const {
        return &this->countable;
    }


    // struct context : ref_countable {
    //     int member = 0;
    //     static context& create() {
    //         return *(new context());
    //     }
    // };

    // struct handle {
    //     ref_counted<context> ctx;

    //     handle() : ctx(context::create()) {
    //         this->ctx->member = 42;
    //     }
    // };
}