#pragma once

#include <exception>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

inline void fail_test(const std::string& message, const char* file, int line) {
    std::ostringstream out;
    out << file << ':' << line << ": " << message;
    throw std::runtime_error(out.str());
}

#define EXPECT_TRUE(condition)                                                                    \
    do {                                                                                          \
        if (!(condition)) {                                                                        \
            fail_test("expected true: " #condition, __FILE__, __LINE__);                          \
        }                                                                                         \
    } while (false)

#define EXPECT_FALSE(condition)                                                                   \
    do {                                                                                          \
        if (condition) {                                                                           \
            fail_test("expected false: " #condition, __FILE__, __LINE__);                         \
        }                                                                                         \
    } while (false)

#define EXPECT_EQ(lhs, rhs)                                                                       \
    do {                                                                                          \
        const auto lhs_value = (lhs);                                                              \
        const auto rhs_value = (rhs);                                                              \
        if (!(lhs_value == rhs_value)) {                                                           \
            std::ostringstream expect_out;                                                         \
            expect_out << "expected equality: " #lhs " == " #rhs << " (" << lhs_value             \
                       << " vs " << rhs_value << ')';                                             \
            fail_test(expect_out.str(), __FILE__, __LINE__);                                      \
        }                                                                                         \
    } while (false)

template <typename Fn>
void expect_throws(Fn&& fn, const char* file, int line) {
    try {
        fn();
    } catch (const std::exception&) {
        return;
    }
    fail_test("expected exception", file, line);
}

#define EXPECT_THROWS(fn) expect_throws([&]() { fn; }, __FILE__, __LINE__)

void run_parser_tests();
void run_transition_tests();
