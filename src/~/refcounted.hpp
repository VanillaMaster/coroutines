#include <cstddef>
#include <type_traits>

namespace runtime {

    struct ref_countable;

    template<typename T>
    concept refcountable = std::is_base_of_v<ref_countable, T>;

    template<refcountable T>
    struct ref_counted;

    struct ref_countable {
        private:
        std::size_t refs = 1;
        void add_ref();
        void release();
        template<refcountable T>
        friend struct ref_counted;
    };

    template<refcountable T>
    struct ref_counted {
        ref_counted(T& countable);
        ref_counted(const ref_counted<T>& handle);
        ~ref_counted();
        constexpr T* operator->() const;
        
        ref_counted<T> operator=(ref_counted<T>) = delete;
        ref_counted<T>& operator=(ref_counted<T>&) = delete;
        ref_counted<T>& operator=(ref_counted<T>&&) = delete;
        
        private:
        T& countable;
    };

}