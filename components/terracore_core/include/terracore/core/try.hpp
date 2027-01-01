#ifndef TERRACORE_CORE_TRY_HPP
#define TERRACORE_CORE_TRY_HPP

#include <expected>

#define TC_TRY(expression)                      \
    do                                          \
    {                                           \
        auto tc_try_result_ = (expression);     \
        if (!tc_try_result_)                    \
        {                                       \
            return std::unexpected(             \
                tc_try_result_.error()          \
            );                                  \
        }                                       \
    } while (false)

#endif // TERRACORE_CORE_TRY_HPP
