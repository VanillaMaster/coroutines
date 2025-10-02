#ifndef __LIBCPP_TYPE_TRAITS_REMOVE_REFERENCE_H
#define __LIBCPP_TYPE_TRAITS_REMOVE_REFERENCE_H

namespace std {

    template <class T>
    using remove_reference_t = __remove_reference_t(T);

    template <class T>
    struct remove_reference {
        using type = __remove_reference_t(T);
    };

}

#endif