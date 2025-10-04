module;

#include <cstddef>
#include <coroutine>

export module runtime:def;

export namespace runtime {

    struct task;
    struct queueable_task;

    template <typename R, typename Y = void>
    struct coroutine;
    template <typename R, typename Y>
    struct promise;
    template <typename R, typename Y>
    struct control_block;

    template <typename R>
    struct coroutine<R, void>;
    template <typename R>
    struct promise<R, void>;
    template <typename R>
    struct control_block<R, void>;

    template <typename Y>
    struct coroutine<void, Y>;
    template <typename Y>
    struct promise<void, Y>;
    template <typename Y>
    struct control_block<void, Y>;

    template<>
    struct coroutine<void, void>;
    template <>
    struct promise<void, void>;
    template <>
    struct control_block<void, void>;

    enum struct coroutine_state : std::size_t {
        none,
        pending,
        ready,
        detached
    };

    struct suspend_never {
        bool await_ready() const noexcept;
        void await_suspend(runtime::task) const noexcept;
        void await_resume() const noexcept;
    };

    struct suspend_always {
        bool await_ready() const noexcept;
        void await_suspend(runtime::task) const noexcept;
        void await_resume() const noexcept;
    };

    struct queueable {
        queueable() = default;
        queueable(queueable*);
        queueable* next = nullptr;
    };

    struct queue : private runtime::queueable {
        queue();
        void push(runtime::queueable*);
        runtime::queueable* pop();
        bool empty();
        private:
        runtime::queueable* tail = this;
    };

    namespace abstract {
    
        struct control_block {
            control_block() = default;
            control_block(runtime::coroutine_state);
            runtime::coroutine_state state = runtime::coroutine_state::none;
            std::size_t refs = 1;
            runtime::queueable_task* children = nullptr;
            
            void add_ref();
            bool release();
        };

        template <typename R, typename Y>
        struct coroutine : std::coroutine_handle<runtime::promise<R, Y>> {
            using promise_type = runtime::promise<R, Y>;
    
            coroutine(const runtime::abstract::coroutine<R, Y>&);
            coroutine(const std::coroutine_handle<runtime::promise<R, Y>>&);
            ~coroutine();
    
            bool done();
            bool await_ready();
            void await_suspend(runtime::task);

            protected:
            runtime::control_block<R, Y>* control;
        };

        template <typename R, typename Y>
        struct promise {
            promise();
            ~promise();
    
            runtime::suspend_always initial_suspend() noexcept;
            runtime::suspend_never final_suspend() noexcept;
            void unhandled_exception();
            
            protected:
            runtime::control_block<R, Y>* control;
            
            friend struct runtime::task;
            template <typename, typename>
            friend struct runtime::abstract::coroutine;
        };
    
    }

    struct task : std::coroutine_handle<> {
        task(const task&);
        template <typename R, typename Y>
        task(const runtime::abstract::coroutine<R, Y>&);
        template <typename R, typename Y>
        task(const std::coroutine_handle<runtime::promise<R, Y>>&);
        ~task();

        bool done();

        private:
        runtime::abstract::control_block* control;
    };

    struct queueable_task : queueable, task { };

    template <typename R, typename Y>
    struct control_block : abstract::control_block {
        R rvalue;
        Y yvalue;
    };

    template <typename R>
    struct control_block<R, void> : abstract::control_block {
        R rvalue;
    };

    template <typename Y>
    struct control_block<void, Y> : abstract::control_block {
        Y yvalue;
    };

    template <>
    struct control_block<void, void> : abstract::control_block {

    };

    template <typename R, typename Y>
    struct promise : runtime::abstract::promise<R, Y> {
        coroutine<R, Y> get_return_object();
        
        void return_value(R value);
        void yield_value(Y value);
    };
    
    template <typename R>
    struct promise<R, void> : runtime::abstract::promise<R, void> {
        coroutine<R, void> get_return_object();

        void return_value(R value);
        void yield_value();
    };

    template <typename Y>
    struct promise<void, Y> : runtime::abstract::promise<void, Y> {
        coroutine<void, Y> get_return_object();

        void return_void();
        void yield_value(Y value);
    };

    template<>
    struct promise<void, void> : runtime::abstract::promise<void, void> {
        coroutine<void, void> get_return_object();
        void return_void();
        void yield_value();
    };

    template <typename R, typename Y>
    struct coroutine : runtime::abstract::coroutine<R, Y> {
        R await_resume();
    };

    template <typename R>
    struct coroutine<R, void> : runtime::abstract::coroutine<R, void> {
        R await_resume();
    };

    template <typename Y>
    struct coroutine<void, Y> : runtime::abstract::coroutine<void, Y> {
        void await_resume();
    };

    template<>
    struct coroutine<void, void> : runtime::abstract::coroutine<void, void> {
        void await_resume();
    };

    namespace scheduler {
        
        void queue_tasks(runtime::queueable_task*);

        __attribute__((export_name("tick")))
        std::size_t tick(std::size_t);

    }

}