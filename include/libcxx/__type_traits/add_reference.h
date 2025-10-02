#ifndef __LIBCPP_TYPE_TRAITS_ADD_REFERENCE_H
#define __LIBCPP_TYPE_TRAITS_ADD_REFERENCE_H

namespace std {

    template <class T>
    struct add_lvalue_reference {
        using type = __add_lvalue_reference(T);
    };

    template <class T>
    using add_lvalue_reference_t = __add_lvalue_reference(T);

    template <class T>
    struct add_rvalue_reference {
        using type = __add_rvalue_reference(T);
    };

    template <class T>
    using add_rvalue_reference_t = __add_rvalue_reference(T);

}

#endif