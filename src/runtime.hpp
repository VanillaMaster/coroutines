#include <cstddef>
#include <coroutine>

namespace runtime {

    enum struct coroutine_state : std::size_t {
        none,
        pending,
        ready,
        detached
    };

    namespace generic {
    
        struct control_block {
            control_block(runtime::coroutine_state state);
            runtime::coroutine_state state = runtime::coroutine_state::none;
            std::size_t refs = 1;
            void add_ref();
            bool release();
        };
    
    }

    template <typename R, typename Y>
    struct control_block : generic::control_block {
        R rvalue;
        Y yvalue;
    };

    template <typename R>
    struct control_block<R, void> : generic::control_block {
        R rvalue;
    };

    template <typename Y>
    struct control_block<void, Y> : generic::control_block {
        Y yvalue;
    };

    template <>
    struct control_block<void, void> : generic::control_block {

    };

}

namespace runtime {

    // #region promise
    template <typename R, typename Y = void>
    struct promise;

    template <typename R>
    struct promise<R, void>;

    template <typename Y>
    struct promise<void, Y>;

    template <>
    struct promise<void, void>;
    // #endregion

    // #region coroutine
    template <typename R, typename Y = void>
    struct coroutine;

    template <typename R>
    struct coroutine<R, void>;

    template <typename Y>
    struct coroutine<void, Y>;

    template <>
    struct coroutine<void, void>;
    // #endregion

    // #region promise
    namespace generic {
    
        template <typename R, typename Y>
        struct promise {
            promise();
            ~promise();
    
            std::suspend_always initial_suspend() noexcept;
            std::suspend_never final_suspend() noexcept;
            void unhandled_exception();
    
            runtime::control_block<R, Y>* control;
        };

        template <typename R, typename Y>
        struct coroutine : std::coroutine_handle<runtime::promise<R, Y>> {
            using promise_type = runtime::promise<R, Y>;
    
            coroutine(const runtime::generic::coroutine<R, Y>&);
            coroutine(const std::coroutine_handle<runtime::promise<R, Y>>&);
            ~coroutine();
    
            bool done();
    
            bool await_ready();
    
            template<typename r, typename y>
            void await_suspend(std::coroutine_handle<runtime::promise<r, y>>);
    
            runtime::control_block<R, Y>* control;
        };
        
    }

    template <typename R, typename Y>
    struct promise : runtime::generic::promise<R, Y> {
        coroutine<R, Y> get_return_object();
        
        void return_value(R value);
        void yield_value(Y value);
    };
    
    template <typename R>
    struct promise<R, void> : runtime::generic::promise<R, void> {
        coroutine<R, void> get_return_object();

        void return_value(R value);
        void yield_value();
    };

    template <typename Y>
    struct promise<void, Y> : runtime::generic::promise<void, Y> {
        coroutine<void, Y> get_return_object();

        void return_void();
        void yield_value(Y value);
    };

    template<>
    struct promise<void, void> : runtime::generic::promise<void, void> {
        coroutine<void, void> get_return_object();
        void return_void();
        void yield_value();
    };

    template <typename R, typename Y>
    struct coroutine : runtime::generic::coroutine<R, Y> {
        R await_resume();
    };

    template <typename R>
    struct coroutine<R, void> : runtime::generic::coroutine<R, void> {
        R await_resume();
    };

    template <typename Y>
    struct coroutine<void, Y> : runtime::generic::coroutine<void, Y> {
        void await_resume();
    };

    template<>
    struct coroutine<void, void> : runtime::generic::coroutine<void, void> {
        void await_resume();
    };

    // #region task
    struct task : std::coroutine_handle<> {
        task(const task&);
        template <typename R, typename Y>
        task(const runtime::generic::coroutine<R, Y>&);
        template <typename R, typename Y>
        task(const std::coroutine_handle<promise<R, Y>>&);
        ~task();

        runtime::generic::control_block* control;
    };
    // #endregion
}