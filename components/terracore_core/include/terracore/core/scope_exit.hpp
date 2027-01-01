#ifndef TERRACORE_CORE_SCOPE_EXIT_HPP
#define TERRACORE_CORE_SCOPE_EXIT_HPP

#include <type_traits>
#include <utility>

namespace terracore::core {

template<typename F>
class [[nodiscard]] ScopeExit final
{
    static_assert(std::is_nothrow_invocable_v<F&>);
    static_assert(std::is_nothrow_move_constructible_v<F>);

public:

    template<typename Fn>
        requires std::is_nothrow_constructible_v<F, Fn&&>
    explicit ScopeExit(Fn&& function) noexcept
        : function_(std::forward<Fn>(function))
    {
    }

    ScopeExit(const ScopeExit&) = delete;
    ScopeExit& operator=(const ScopeExit&) = delete;

    ScopeExit(ScopeExit&& other) noexcept
        : function_(std::move(other.function_))
        , active_(std::exchange(other.active_, false))
    {
    }

    ScopeExit& operator=(ScopeExit&&) = delete;

    ~ScopeExit() noexcept
    {
        if (active_)
        {
            function_();
        }
    }

    void release() noexcept
    {
        active_ = false;
    }

private:

    [[no_unique_address]] F function_;
    bool active_{true};
};

template<typename F>
    requires std::is_nothrow_constructible_v<
        std::decay_t<F>, F&&
    >
[[nodiscard]]
auto scope_exit(F&& function) noexcept
{
    return ScopeExit<std::decay_t<F>>(
        std::forward<F>(function)
    );
}

} // namespace terracore::core

#endif // TERRACORE_CORE_SCOPE_EXIT_HPP
